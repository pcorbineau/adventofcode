#pragma once

#include <aoc2026/types.hpp>

#include <algorithm>
#include <charconv>
#include <functional>
#include <iterator>
#include <memory>
#include <ranges>
#include <string_view>
#include <utility>

namespace aoc2026 {
using Result = i64;

constexpr auto split_lines = std::views::split('\n');

constexpr auto remove_empty_lines
    = std::views::filter([](const auto& rng) { return !std::ranges::empty(rng); });

template <typename T>
constexpr auto to_integer = std::views::transform([](const auto& rng) {
    T value{};
    std::from_chars(
        std::to_address(std::ranges::begin(rng)),
        std::to_address(std::ranges::end(rng)),
        value
    );
    return value;
});

constexpr auto strip(std::string_view str) -> std::string_view {
    constexpr auto pattern = " \t\n\r\f\v";
    const auto     first   = str.find_first_not_of(pattern);
    if (first == std::string_view::npos) { return ""; }
    const auto last = str.find_last_not_of(pattern);
    return str.substr(first, last - first + 1);
}

template <
    std::ranges::forward_range R,
    typename T>
constexpr auto index_of(
    const R& rng,
    const T& value
) -> usize {
    const auto it = std::ranges::find(rng, value);
    return static_cast<usize>(std::ranges::distance(std::ranges::begin(rng), it));
}

template <typename T = Result>
constexpr auto sum(std::ranges::input_range auto&& rng) -> T {
    return std::ranges::fold_left(std::forward<decltype(rng)>(rng), T{0}, std::plus{});
}

} // namespace aoc2026
