#include "http_client.hpp"

#if !defined(_WIN32)
#include <curl/curl.h>

#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <mutex>

namespace portablekit::fu::http {
namespace {

std::string lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

void ensure_global_init() {
    static std::once_flag once;
    std::call_once(once, [] { curl_global_init(CURL_GLOBAL_DEFAULT); });
}

// Splits "https://host[:port]/path". False for anything that is not HTTPS or
// carries user information.
bool split_https(const std::string &url, std::string &authority, std::string &path) {
    if (url.size() > 8192 || lower(url.substr(0, 8)) != "https://") return false;
    if (url.find_first_of("\r\n\t ") != std::string::npos) return false;
    for (unsigned char c : url) if (c < 0x20 || c == 0x7f) return false;
    const size_t start = 8;
    size_t end = url.find_first_of("/?#", start);
    authority = url.substr(start, end == std::string::npos ? std::string::npos : end - start);
    path = end == std::string::npos ? "/" : url.substr(end);
    if (authority.empty() || authority.find('@') != std::string::npos) return false;
    const size_t colon = authority.rfind(':');
    if (colon != std::string::npos && authority.substr(colon + 1) != "443") return false;
    return true;
}

std::string origin_of(const std::string &url) {
    std::string authority, path;
    if (!split_https(url, authority, path)) return {};
    return "https://" + authority;
}

std::string directory_of(const std::string &path) {
    const size_t query = path.find_first_of("?#");
    const std::string clean = path.substr(0, query);
    const size_t slash = clean.rfind('/');
    return slash == std::string::npos ? "/" : clean.substr(0, slash + 1);
}

// Removes "." and ".." segments from an absolute path.
std::string normalize_path(const std::string &path) {
    const size_t query = path.find_first_of("?#");
    const std::string clean = path.substr(0, query), tail = query == std::string::npos ? "" : path.substr(query);
    std::vector<std::string> parts;
    size_t start = 0;
    while (start <= clean.size()) {
        const size_t slash = clean.find('/', start);
        const std::string part = clean.substr(start, slash == std::string::npos ? std::string::npos : slash - start);
        if (part == "..") { if (!parts.empty()) parts.pop_back(); }
        else if (part != "." && !(part.empty() && start == 0)) parts.push_back(part);
        if (slash == std::string::npos) break;
        start = slash + 1;
    }
    std::string out;
    for (const auto &p : parts) out += "/" + p;
    if (out.empty()) out = "/";
    if (clean.size() > 1 && clean.back() == '/' && out.back() != '/') out += '/';
    return out + tail;
}

// Resolves a Location value against the URL it came from. Empty if unusable.
std::string resolve(const std::string &base, std::string location) {
    while (!location.empty() && (location.front() == ' ' || location.front() == '\t')) location.erase(0, 1);
    while (!location.empty() && (location.back() == ' ' || location.back() == '\t' || location.back() == '\r')) location.pop_back();
    if (location.empty()) return {};
    if (location.rfind("//", 0) == 0) return "https:" + location;
    if (location.find("://") != std::string::npos || lower(location.substr(0, 5)) == "http:") return location;
    const std::string origin = origin_of(base);
    if (origin.empty()) return {};
    std::string authority, base_path;
    split_https(base, authority, base_path);
    if (location[0] == '/') return origin + normalize_path(location);
    if (location[0] == '?' || location[0] == '#') return origin + base_path.substr(0, base_path.find_first_of("?#")) + location;
    return origin + normalize_path(directory_of(base_path) + location);
}

struct Transfer {
    const Options *options{};
    std::string *memory{};
    std::FILE *file{};
    std::uint64_t received{};
    std::string location;
    std::string failure;
    std::chrono::steady_clock::time_point deadline{};
    bool has_deadline{};
};

size_t write_cb(char *data, size_t size, size_t count, void *user) {
    auto *t = static_cast<Transfer *>(user);
    const size_t bytes = size * count;
    if (t->options->max_bytes && bytes > t->options->max_bytes - std::min(t->received, t->options->max_bytes)) {
        t->failure = "The download exceeds its published size.";
        return 0;
    }
    if (t->memory) t->memory->append(data, bytes);
    if (t->file && std::fwrite(data, 1, bytes, t->file) != bytes) {
        t->failure = "Cannot save the download. Check free space.";
        return 0;
    }
    t->received += bytes;
    return bytes;
}

size_t header_cb(char *data, size_t size, size_t count, void *user) {
    auto *t = static_cast<Transfer *>(user);
    const size_t bytes = size * count;
    std::string line(data, bytes);
    if (line.rfind("HTTP/", 0) == 0) t->location.clear();  // a new response starts
    else if (lower(line.substr(0, 9)) == "location:") t->location = line.substr(9);
    return bytes;
}

int progress_cb(void *user, curl_off_t, curl_off_t, curl_off_t, curl_off_t) {
    auto *t = static_cast<Transfer *>(user);
    if (t->options->cancelled && t->options->cancelled()) { t->failure = "Download cancelled."; return 1; }
    if (t->has_deadline && std::chrono::steady_clock::now() > t->deadline) { t->failure = "The download timed out."; return 1; }
    if (t->options->progress) t->options->progress(t->received);
    return 0;
}

Result perform(std::string url, Transfer &t) {
    Result result;
    ensure_global_init();
    CURL *curl = curl_easy_init();
    if (!curl) { result.error = "Cannot start the download connection."; return result; }
    struct curl_slist *headers = nullptr;
    if (!t.options->accept.empty()) headers = curl_slist_append(headers, ("Accept: " + t.options->accept).c_str());
    const int max_redirects = std::clamp(t.options->max_redirects, 0, 5);
    if (t.options->total_timeout_seconds > 0) {
        t.has_deadline = true;
        t.deadline = std::chrono::steady_clock::now() + std::chrono::seconds(t.options->total_timeout_seconds);
    }
    for (int hop = 0; hop <= max_redirects; ++hop) {
        if (t.options->cancelled && t.options->cancelled()) { result.error = "Download cancelled."; break; }
        std::string authority, path;
        if (!split_https(url, authority, path)) { result.error = "Only HTTPS downloads are supported."; break; }
        if (t.options->allow_url && !t.options->allow_url(url)) {
            result.error = hop == 0 ? "Only approved HTTPS download addresses are supported." : t.options->refused_message;
            break;
        }
        t.received = 0; t.location.clear(); t.failure.clear();
        if (t.memory) t.memory->clear();
        if (t.file) { std::rewind(t.file); }
        curl_easy_reset(curl);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "https");
        curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS_STR, "https");
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 0L);
        curl_easy_setopt(curl, CURLOPT_USERAGENT, t.options->user_agent.c_str());
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, t.options->connect_timeout_seconds);
        curl_easy_setopt(curl, CURLOPT_LOW_SPEED_LIMIT, 1L);
        curl_easy_setopt(curl, CURLOPT_LOW_SPEED_TIME, t.options->stall_timeout_seconds);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &t);
        curl_easy_setopt(curl, CURLOPT_HEADERFUNCTION, header_cb);
        curl_easy_setopt(curl, CURLOPT_HEADERDATA, &t);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_XFERINFOFUNCTION, progress_cb);
        curl_easy_setopt(curl, CURLOPT_XFERINFODATA, &t);
        if (headers) curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        const CURLcode code = curl_easy_perform(curl);
        long status = 0;
        curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
        result.status = status;
        if (code != CURLE_OK) {
            if (!t.failure.empty()) result.error = t.failure;
            else if (code == CURLE_OPERATION_TIMEDOUT) result.error = "The download timed out.";
            else result.error = "The server could not be reached. Check your connection and try again.";
            break;
        }
        if (status >= 300 && status < 400 && status != 304) {
            url = resolve(url, t.location);
            if (url.empty()) { result.error = "The server returned an invalid redirect."; break; }
            if (t.file) { std::fflush(t.file); if (ftruncate(fileno(t.file), 0) != 0) std::rewind(t.file); }
            continue;
        }
        if (status != 200) { result.error = "HTTP " + std::to_string(status); break; }
        // Drop anything a redirect response left past the final body.
        if (t.file && std::fflush(t.file) == 0) (void)ftruncate(fileno(t.file), static_cast<off_t>(t.received));
        result.ok = true;
        break;
    }
    if (!result.ok && result.error.empty()) result.error = "The server returned too many redirects.";
    if (headers) curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return result;
}

} // namespace

Result get(const std::string &url, std::string &body, const Options &options) {
    body.clear();
    Transfer t;
    t.options = &options;
    t.memory = &body;
    Result r = perform(url, t);
    if (!r.ok) body.clear();
    return r;
}

Result get_file(const std::string &url, const std::filesystem::path &target, const Options &options) {
    Transfer t;
    t.options = &options;
    t.file = std::fopen(target.c_str(), "wb");
    Result r;
    if (!t.file) { r.error = "Cannot write the download. Check free space and permissions."; return r; }
    r = perform(url, t);
    if (std::fclose(t.file) != 0 && r.ok) { r.ok = false; r.error = "Cannot finish saving the download."; }
    if (!r.ok) { std::error_code ec; std::filesystem::remove(target, ec); }
    return r;
}

bool open_external(const std::string &target) {
    if (target.empty() || target.size() > 8192) return false;
    for (unsigned char c : target) if (c < 0x20 || c == 0x7f) return false;
    const bool web = lower(target.substr(0, 8)) == "https://";
    std::error_code ec;
    if (!web && !std::filesystem::exists(target, ec)) return false;
    // A local path that starts with '-' must not look like an option.
    const std::string argument = !web && target[0] != '/' ? "./" + target : target;
    const pid_t child = fork();
    if (child < 0) return false;
    if (child == 0) {
        // Grandchild is re-parented to init, so nothing is left as a zombie.
        const pid_t grandchild = fork();
        if (grandchild < 0) _exit(127);
        if (grandchild > 0) _exit(0);
        setsid();
        const int null_fd = open("/dev/null", O_RDWR);
        if (null_fd >= 0) { dup2(null_fd, STDIN_FILENO); dup2(null_fd, STDOUT_FILENO); dup2(null_fd, STDERR_FILENO); if (null_fd > 2) close(null_fd); }
        execlp("xdg-open", "xdg-open", argument.c_str(), static_cast<char *>(nullptr));
        _exit(127);
    }
    int status = 0;
    while (waitpid(child, &status, 0) < 0) {}
    return true;
}

} // namespace portablekit::fu::http
#endif
