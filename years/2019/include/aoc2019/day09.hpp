#pragma once
#include <aoc/types.hpp>
#include <aoc2019/inputs/day09.hpp>
#include <aoc2019/intcode.hpp>

#include <string_view>

namespace aoc::y2019::day09 {

// BOOST keycode, in test mode
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return run_program(input, {1}).back();
}

// Distress signal coordinates, in sensor boost mode
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return run_program(input, {2}).back();
}

namespace tests {
// Outputs a copy of itself
inline constexpr auto input = "109,1,204,-1,1001,100,1,100,1008,100,16,101,1006,101,0,99";
inline constexpr auto expected_result_p1 = Result{99};
inline constexpr auto expected_result_p2 = Result{99};

inline constexpr auto puzzle_expected_p1 = Result{4234906522};
inline constexpr auto puzzle_expected_p2 = Result{60962};
} // namespace tests

} // namespace aoc::y2019::day09
