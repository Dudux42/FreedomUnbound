// Shared HTTPS helper for the launcher's mod catalogue and updater on
// non-Windows systems (libcurl). Windows keeps its WinHTTP code unchanged.
// HTTPS only, redirects followed by hand (at most 5) so every hop is checked,
// with timeouts, a size limit, progress and cancellation.
#pragma once
#if !defined(_WIN32)
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

namespace portablekit::fu::http {

struct Options {
    std::string user_agent = "FreedomUnbound";
    std::string accept;                 // optional Accept header value
    std::uint64_t max_bytes = 0;        // 0: no limit
    int max_redirects = 5;
    long connect_timeout_seconds = 10;
    long stall_timeout_seconds = 15;    // give up when no data arrives for this long
    long total_timeout_seconds = 0;     // 0: no overall limit
    // Called with every URL before it is requested, the first one included.
    // Return false to refuse it (used for the mod catalogue host allowlist).
    std::function<bool(const std::string &url)> allow_url;
    // Message thrown/returned when allow_url refuses a redirect target.
    std::string refused_message = "The download redirected to an address that is not allowed.";
    std::function<void(std::uint64_t received)> progress;
    std::function<bool()> cancelled;
};

struct Result {
    bool ok = false;
    long status = 0;
    std::string error;
};

// Downloads into memory. body is cleared first.
Result get(const std::string &url, std::string &body, const Options &options);
// Downloads into target (truncated). On failure the partial file is removed.
Result get_file(const std::string &url, const std::filesystem::path &target, const Options &options);

// Opens an https:// URL or an existing local path with xdg-open, without a
// shell (fork + exec), detached from this process. False if it cannot start.
bool open_external(const std::string &target);

} // namespace portablekit::fu::http
#endif
