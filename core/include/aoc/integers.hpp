#pragma once

#include <aoc/core.hpp>

#include <concepts>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc {

// Every (possibly negative) integer found in `text`, ignoring other characters
template <std::integral T>
[[nodiscard]] constexpr auto integers(const std::string_view text) -> std::vector<T> {
    const auto is_numeric = [](const char c) { return (c >= '0' and c <= '9') or c == '-'; };
    return text
         | std::views::chunk_by([&](const char a, const char b) {
               return is_numeric(a) == is_numeric(b) and b != '-';
           })
         | to_string_view
         | std::views::filter([](const std::string_view token) {
               const auto digits = token.starts_with('-') ? token.substr(1) : token;
               return not digits.empty() and digits.front() >= '0' and digits.front() <= '9';
           })
         | to_integer<T>
         | std::ranges::to<std::vector>();
}

} // namespace aoc
