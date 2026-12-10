#pragma once
#include <aoc/text.hpp>
#include <aoc2016/inputs/day19.hpp>

#include <bit>
#include <string_view>

namespace aoc::y2016::day19 {

// Josephus problem with k = 2
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto elves = parse_integer<u64>(strip(input));
    return static_cast<Result>((2 * (elves - std::bit_floor(elves))) + 1);
}

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto largest_power_of_three(const i64 limit) -> i64 {
    return limit < 3 ? 1 : 3 * largest_power_of_three(limit / 3);
}
// NOLINTEND(misc-no-recursion)

// Stealing across the circle: past each power of three p the winner restarts at 1, climbs
// by one up to p, then by two
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto elves = parse_integer<i64>(strip(input));
    const auto power = largest_power_of_three(elves);
    if (elves == power) { return elves; }
    return elves - power <= power ? elves - power : (2 * elves) - (3 * power);
}

namespace tests {
inline constexpr auto input              = "5";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{1834903};
inline constexpr auto puzzle_expected_p2 = Result{1420280};
} // namespace tests

} // namespace aoc::y2016::day19
