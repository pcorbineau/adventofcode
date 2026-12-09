#pragma once

#include <aoc/core.hpp>

#include <concepts>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc {

// Every (possibly negative) integer appearing in `text`, in order
template <std::integral T>
[[nodiscard]] constexpr auto integers(const std::string_view text) -> std::vector<T> {
    const auto is_number = [](const char c) { return c == '-' or (c >= '0' and c <= '9'); };
    return text
         | std::views::chunk_by([&](const char lhs, const char rhs) {
               return is_number(lhs) == is_number(rhs);
           })
         | to_string_view
         | std::views::filter([&](const std::string_view chunk) {
               return is_number(chunk.front()) and chunk != "-";
           })
         | to_integer<T>
         | std::ranges::to<std::vector>();
}

} // namespace aoc
