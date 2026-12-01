#pragma once

#include <charconv>
#include <ranges>

#include <aoc2026/types.hpp>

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

} // namespace aoc2026
