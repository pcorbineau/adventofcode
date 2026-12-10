#pragma once
#include <aoc/types.hpp>
#include <aoc2019/inputs/day21.hpp>
#include <aoc2019/intcode.hpp>

#include <string_view>

namespace aoc::y2019::day21 {

// Hull damage reported after running the springscript `script`
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto survey(
    const std::string_view input,
    const std::string_view script
) -> Result {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    auto droid = Intcode{parse_program(input)};
    droid.push_text(script);
    return droid.outputs().back();
}

// Jump when a hole is ahead (A, B or C) and the landing tile D is ground
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return survey(input, "NOT A J\nNOT B T\nOR T J\nNOT C T\nOR T J\nAND D J\nWALK\n");
}

// Same, unless both the next step (E) and the next jump (H) would fail
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return survey(
        input,
        "NOT A J\nNOT B T\nOR T J\nNOT C T\nOR T J\nAND D J\nNOT E T\nNOT T T\nOR H T\nAND T "
        "J\nRUN\n"
    );
}

namespace tests {
// Reports a hull damage of 42 whatever the script
inline constexpr auto input              = "104,42,99";
inline constexpr auto expected_result_p1 = Result{42};
inline constexpr auto expected_result_p2 = Result{42};

inline constexpr auto puzzle_expected_p1 = Result{19361850};
inline constexpr auto puzzle_expected_p2 = Result{1138943788};
} // namespace tests

} // namespace aoc::y2019::day21
