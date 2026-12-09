#pragma once
#include <aoc/core.hpp>
#include <aoc2016/assembunny.hpp>
#include <aoc2016/inputs/day25.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <tuple>

namespace aoc::y2016::day25 {

// The program first sets d = a + offset, then emits the bits of d (lowest first) forever:
// the clock signal 0, 1, 0, 1... needs d = 0b10...10
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto machine      = assembunny::Machine{.program = assembunny::parse_program(input)};
    std::ignore       = machine.run();
    const auto offset = machine.registers.at(3);
    const auto clocks = std::views::iota(0) | std::views::transform([](const int pairs) {
                            return std::ranges::fold_left(
                                std::views::iota(0, pairs),
                                i64{0},
                                [](const i64 bits, int) { return (bits * 4) + 2; }
                            );
                        });
    return *std::ranges::find_if(clocks, [&](const i64 bits) { return bits > offset; }) - offset;
}

// Day 25 has no second puzzle: its star is given for the 49 others
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto puzzle_expected_p1 = Result{192};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2016::day25
