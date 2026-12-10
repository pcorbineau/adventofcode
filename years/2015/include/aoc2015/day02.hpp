#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day02.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2015::day02 {

// Sorted dimensions of each present
[[nodiscard]] constexpr auto presents(const std::string_view input) {
    return lines(input) | std::views::transform([](const std::string_view line) {
               auto dims = std::array<Result, 3>{};
               std::ranges::copy(split(line, 'x') | to_integer<Result>, dims.begin());
               std::ranges::sort(dims);
               return dims;
           });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(presents(input) | std::views::transform([](const auto& dims) {
                   const auto [l, w, h] = dims;
                   return (2 * ((l * w) + (w * h) + (h * l))) + (l * w);
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(presents(input) | std::views::transform([](const auto& dims) {
                   const auto [l, w, h] = dims;
                   return (2 * (l + w)) + (l * w * h);
               }));
}

namespace tests {
inline constexpr auto input              = "2x3x4\n1x1x10\n";
inline constexpr auto expected_result_p1 = Result{101};
inline constexpr auto expected_result_p2 = Result{48};

inline constexpr auto puzzle_expected_p1 = Result{1588178};
inline constexpr auto puzzle_expected_p2 = Result{3783758};
} // namespace tests

} // namespace aoc::y2015::day02
