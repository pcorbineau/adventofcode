#pragma once
#include <aoc/types.hpp>
#include <aoc2019/inputs/day05.hpp>
#include <aoc2019/intcode.hpp>

#include <string_view>

namespace aoc::y2019::day05 {

// Diagnostic code: the last output
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return run_program(input, {1}).back();
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return run_program(input, {5}).back();
}

namespace tests {
// Echoes its input
inline constexpr auto input              = "3,0,4,0,99";
inline constexpr auto expected_result_p1 = Result{1};
inline constexpr auto expected_result_p2 = Result{5};

inline constexpr auto puzzle_expected_p1 = Result{9961446};
inline constexpr auto puzzle_expected_p2 = Result{742621};
} // namespace tests

} // namespace aoc::y2019::day05
