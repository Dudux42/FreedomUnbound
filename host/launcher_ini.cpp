#include "launcher_ini.hpp"

#include "install/user_data.hpp"

#include <fstream>
#include <map>
#include <mutex>
#include <vector>

namespace portablekit::fu::launcher_ini {

std::filesystem::path path() { return install::user_data_directory() / "launcher.ini"; }

namespace {
// Parsed file kept in memory; reloaded only when its write time changes.
struct Cache {
    std::mutex lock;
    std::map<std::string, std::string> values;
    std::filesystem::file_time_type time{};
    bool loaded = false;
};
Cache &cache() { static Cache c; return c; }  // created on first use: safe before main()
void refresh(Cache &c) {  // caller holds c.lock
    std::error_code ec;
    const auto t = std::filesystem::last_write_time(path(), ec);
    if (c.loaded && !ec && t == c.time) return;
    c.values.clear();
    c.loaded = true;
    c.time = ec ? std::filesystem::file_time_type{} : t;
    std::ifstream file(path());
    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (const auto eq = line.find('='); eq != std::string::npos) c.values[line.substr(0, eq)] = line.substr(eq + 1);  // last one wins
    }
}
} // namespace

std::optional<std::string> get(const std::string &key) {
    auto &c = cache();
    std::lock_guard l(c.lock);
    refresh(c);
    if (const auto it = c.values.find(key); it != c.values.end()) return it->second;
    return std::nullopt;
}

bool set(const std::string &key, const std::string &value) {
    auto &c = cache();
    std::lock_guard l(c.lock);
    std::vector<std::string> lines;
    const std::string prefix = key + "=";
    {
        std::ifstream in(path());
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (line.rfind(prefix, 0) != 0) lines.push_back(line);
        }
    }
    lines.push_back(prefix + value);
    std::ofstream out(path(), std::ios::trunc);
    for (const auto &line : lines) out << line << '\n';
    out.flush();
    const bool ok = static_cast<bool>(out);
    out.close();
    c.loaded = false;  // next get() reloads what was written
    return ok;
}

} // namespace portablekit::fu::launcher_ini
