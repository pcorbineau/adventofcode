#pragma once

#include <aoc2026/types.hpp>

#include <charconv>
#include <ranges>

namespace aoc2026 {
using Result = i64;

constexpr auto split_lines = std::views::split('\n');

constexpr auto remove_empty_lines
    = std::views::filter([](auto &&rng) { return !std::ranges::empty(rng); });

template <typename T>
constexpr auto to_integer = std::views::transform([](auto &&rng) {
    T value{};
    std::from_chars(rng.data(), rng.data() + rng.size(), value);
    return value;
});

constexpr auto strip(std::string_view str) -> std::string_view {
    constexpr auto pattern = " \t\n\r\f\v";
    const auto     first   = str.find_first_not_of(pattern);
    if (first == std::string_view::npos)
        return "";
    const auto last = str.find_last_not_of(pattern);
    return str.substr(first, last - first + 1);
}

} // namespace aoc2026
