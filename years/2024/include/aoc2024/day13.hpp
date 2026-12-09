#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2024/inputs/day13.hpp>

#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day13 {

// Button A (ax, ay), button B (bx, by), prize (px, py)
using Machine = std::vector<Result>;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Machine> {
    const auto values = integers<Result>(input);
    return values
         | std::views::chunk(6)
         | std::views::transform([](const auto& chunk) {
               return chunk | std::ranges::to<std::vector>();
           })
         | std::ranges::to<std::vector>();
}

// Cramer's rule: the buttons are never collinear
[[nodiscard]] constexpr auto tokens(
    const Machine& machine,
    const Result   offset
) -> Result {
    const auto ax          = machine.at(0);
    const auto ay          = machine.at(1);
    const auto bx          = machine.at(2);
    const auto by          = machine.at(3);
    const auto px          = machine.at(4) + offset;
    const auto py          = machine.at(5) + offset;
    const auto determinant = (ax * by) - (ay * bx);
    const auto a           = (px * by) - (py * bx);
    const auto b           = (ax * py) - (ay * px);
    if (a % determinant != 0 or b % determinant != 0) { return 0; }
    return (3 * (a / determinant)) + (b / determinant);
}

[[nodiscard]] constexpr auto fewest_tokens(
    const std::string_view input,
    const Result           offset
) -> Result {
    return sum(parse_input(input) | std::views::transform([&](const Machine& machine) {
                   return tokens(machine, offset);
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return fewest_tokens(input, 0);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return fewest_tokens(input, 10'000'000'000'000);
}

namespace tests {
inline constexpr auto input              = R"(Button A: X+94, Y+34
Button B: X+22, Y+67
Prize: X=8400, Y=5400

Button A: X+26, Y+66
Button B: X+67, Y+21
Prize: X=12748, Y=12176

Button A: X+17, Y+86
Button B: X+84, Y+37
Prize: X=7870, Y=6450

Button A: X+69, Y+23
Button B: X+27, Y+71
Prize: X=18641, Y=10279
)";
inline constexpr auto expected_result_p1 = Result{480};
// Not given by the puzzle
inline constexpr auto expected_result_p2 = Result{875318608908};

inline constexpr auto puzzle_expected_p1 = Result{31761};
inline constexpr auto puzzle_expected_p2 = Result{90798500745591};
} // namespace tests

} // namespace aoc::y2024::day13
