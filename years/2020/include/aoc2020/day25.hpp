#pragma once
#include <aoc/core.hpp>
#include <aoc/modular.hpp>
#include <aoc2020/inputs/day25.hpp>

#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day25 {

inline constexpr u64 subject = 7;
inline constexpr u64 modulus = 20201227;

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto keys      = lines(input) | to_integer<u64> | std::ranges::to<std::vector>();
    const auto loop_size = discrete_log(subject, keys.at(0), modulus).value_or(0);
    return static_cast<Result>(pow_mod(keys.at(1), loop_size, modulus));
}

// Day 25 has no second puzzle (its star comes with the 49 others): fixed placeholder
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto input              = R"(5764801
17807724
)";
inline constexpr auto expected_result_p1 = Result{14897079};
inline constexpr auto expected_result_p2 = Result{0};

inline constexpr auto puzzle_expected_p1 = Result{9177528};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2020::day25
