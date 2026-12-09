#pragma once

#include <aoc/types.hpp>

#include <string_view>
#include <vector>

namespace aoc {

// Fields of `str` separated by `delimiter` outside of any `open`/`close` pair
// ("1,[2,3],4" -> {"1", "[2,3]", "4"})
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto split_top_level(
    const std::string_view str,
    const char             delimiter,
    const char             open,
    const char             close
) -> std::vector<std::string_view> {
    auto  fields = std::vector<std::string_view>{};
    usize depth  = 0;
    usize start  = 0;
    for (usize index = 0; index < str.size(); ++index) {
        if (str.at(index) == open) { ++depth; }
        if (str.at(index) == close) { --depth; }
        if (str.at(index) == delimiter and depth == 0) {
            fields.push_back(str.substr(start, index - start));
            start = index + 1;
        }
    }
    if (start < str.size()) { fields.push_back(str.substr(start)); }
    return fields;
}
// NOLINTEND(bugprone-easily-swappable-parameters)

} // namespace aoc
