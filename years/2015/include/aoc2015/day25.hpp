#pragma once
#include <aoc/core.hpp>
#include <aoc2015/inputs/day25.hpp>

#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day25 {

inline constexpr Result first_code = 20151125;
inline constexpr Result multiplier = 252533;
inline constexpr Result modulus    = 33554393;

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto power_mod(
    const Result base,
    const Result exponent
) -> Result {
    if (exponent == 0) { return 1; }
    const auto half   = power_mod(base, exponent / 2);
    const auto square = (half * half) % modulus;
    return exponent % 2 == 0 ? square : (square * base) % modulus;
}
// NOLINTEND(misc-no-recursion)

// Codes fill the diagonals of the grid, from bottom-left to top-right
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto numbers = split(input, ' ')
                       | std::views::filter([](const std::string_view word) {
                             return word.front() >= '0' and word.front() <= '9';
                         })
                       | to_integer<Result>
                       | std::ranges::to<std::vector>();
    const auto row      = numbers.at(0);
    const auto column   = numbers.at(1);
    const auto diagonal = row + column - 1;
    const auto index    = ((diagonal - 1) * diagonal / 2) + column - 1;
    return (first_code * power_mod(multiplier, index)) % modulus;
}

// Day 25 has no second puzzle: it is awarded for completing every other day
[[nodiscard]] constexpr auto part2(std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto input              = "Enter the code at row 6, column 6.";
inline constexpr auto expected_result_p1 = Result{27995004};

inline constexpr auto puzzle_expected_p1 = Result{8997277};
} // namespace tests

} // namespace aoc::y2015::day25
