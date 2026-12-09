#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <concepts>
#include <string>

namespace aoc {

// Decimal text of `value` (std::to_string is not constexpr)
template <std::integral T>
[[nodiscard]] constexpr auto number_text(const T value) -> std::string {
    auto text = std::string{};
    auto rest = value < 0 ? -static_cast<i64>(value) : static_cast<i64>(value);
    if (rest == 0) { text.push_back('0'); }
    while (rest != 0) {
        text.push_back(static_cast<char>('0' + (rest % 10)));
        rest /= 10;
    }
    if (value < 0) { text.push_back('-'); }
    std::ranges::reverse(text);
    return text;
}

} // namespace aoc
