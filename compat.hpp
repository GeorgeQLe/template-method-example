/**
 * C++20 Compatibility Header
 * ==========================
 *
 * Provides std::format compatibility for compilers that don't fully support it.
 * GCC 13+ and Clang 14+ have full std::format support.
 * For older compilers, we fall back to a simple variadic template approach.
 *
 * In production, consider using the {fmt} library: https://github.com/fmtlib/fmt
 */

#ifndef COMPAT_HPP
#define COMPAT_HPP

#include <string>
#include <sstream>

// Check for std::format availability
#if __has_include(<format>) && (__cplusplus >= 202002L) && \
    (defined(__cpp_lib_format) && __cpp_lib_format >= 201907L)
    #include <format>
    #define HAS_STD_FORMAT 1
#else
    #define HAS_STD_FORMAT 0
#endif

namespace compat {

#if HAS_STD_FORMAT

// Use std::format directly when available
using std::format;

#else

/**
 * Simple format replacement for compilers without std::format.
 * Supports basic {} placeholders (no format specs).
 *
 * Example: format("Hello, {}!", "world") -> "Hello, world!"
 */
template<typename... Args>
std::string format(const std::string& fmt_str, Args&&... args) {
    std::ostringstream oss;

    // Convert all args to strings and store in array
    std::string arg_strs[] = { (std::ostringstream() << args).str()... , "" };

    size_t arg_idx = 0;
    size_t i = 0;

    while (i < fmt_str.size()) {
        if (fmt_str[i] == '{' && i + 1 < fmt_str.size() && fmt_str[i + 1] == '}') {
            if (arg_idx < sizeof...(args)) {
                oss << arg_strs[arg_idx++];
            }
            i += 2;
        } else {
            oss << fmt_str[i++];
        }
    }

    return oss.str();
}

// Single argument version
inline std::string format(const std::string& fmt_str) {
    return fmt_str;
}

#endif // HAS_STD_FORMAT

} // namespace compat

#endif // COMPAT_HPP
