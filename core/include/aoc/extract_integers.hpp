#pragma once

#include <aoc/types.hpp>

#include <concepts>
#include <string_view>
#include <vector>

namespace aoc {

// Every integer of `str`, in order, ignoring any other character ("x=-3, y=4" -> {-3, 4})
template <std::signed_integral T>
[[nodiscard]] constexpr auto extract_integers(const std::string_view str) -> std::vector<T> {
    auto       values   = std::vector<T>{};
    const auto is_digit = [](const char chr) { return chr >= '0' and chr <= '9'; };
    for (usize index = 0; index < str.size(); ++index) {
        if (not is_digit(str.at(index))) { continue; }
        const auto negative = index > 0 and str.at(index - 1) == '-';
        auto       value    = T{0};
        for (; index < str.size() and is_digit(str.at(index)); ++index) {
            value = (value * 10) + (str.at(index) - '0');
        }
        values.push_back(negative ? -value : value);
    }
    return values;
}

} // namespace aoc
