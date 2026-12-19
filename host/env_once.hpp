#pragma once
// Environment variables read once per process. For trace/debug switches checked
// in hot paths (per frame / per draw call); the value is copied, so later
// putenv/setenv calls cannot invalidate it.
#include <cstddef>
#include <cstdlib>
#include <optional>
#include <string>
namespace portablekit::fu {
template <std::size_t N> struct EnvName {
    char s[N]{};
    constexpr EnvName(const char (&v)[N]) { for (std::size_t i = 0; i < N; ++i) s[i] = v[i]; }
};
template <EnvName Name> const char *env_once() {
    static const std::optional<std::string> value = []() -> std::optional<std::string> {
        if (const char *p = std::getenv(Name.s)) return std::string(p);
        return std::nullopt;
    }();
    return value ? value->c_str() : nullptr;
}
} // namespace portablekit::fu
