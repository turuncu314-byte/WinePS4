#pragma once
#include <format>
#include <utility>

namespace fmt {
template <typename... Args>
inline auto format(std::format_string<Args...> fmt_str, Args&&... args) {
    return std::format(fmt_str, std::forward<Args>(args)...);
}
} // namespace fmt
