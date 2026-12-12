#pragma once
#include <aoc/types.hpp>
#include <aoc2019/inputs/day02.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2019::day02 {

// Value left at address 0
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto
run(const std::vector<i64>& program,
    const Result            noun,
    const Result            verb) -> Result {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    auto computer  = Intcode{program};
    computer.at(1) = noun;
    computer.at(2) = verb;
    computer.run();
    return computer.at(0);
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const Result           noun = 12,
    const Result           verb = 2
) -> Result {
    return run(parse_program(input), noun, verb);
}

// 100 * noun + verb producing `target`, both below min(100, program size)
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const Result           target = 19690720
) -> Result {
    const auto program = parse_program(input);
    const auto bound   = std::min<Result>(Result{100}, std::ssize(program));
    const auto inputs  = std::views::cartesian_product(
        std::views::iota(Result{0}, bound),
        std::views::iota(Result{0}, bound)
    );
    const auto [noun, verb] = *std::ranges::find_if(inputs, [&](const auto& pair) {
        return run(program, std::get<0>(pair), std::get<1>(pair)) == target;
    });
    return (100 * noun) + verb;
}

namespace tests {
inline constexpr auto input              = "1,9,10,3,2,3,11,0,99,30,40,50";
inline constexpr auto noun               = Result{9};
inline constexpr auto verb               = Result{10};
inline constexpr auto target             = Result{3500};
inline constexpr auto expected_result_p1 = Result{3500};
inline constexpr auto expected_result_p2 = Result{910};

inline constexpr auto puzzle_expected_p1 = Result{4023471};
inline constexpr auto puzzle_expected_p2 = Result{8051};
} // namespace tests

} // namespace aoc::y2019::day02
