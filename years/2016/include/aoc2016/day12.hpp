#pragma once
#include <aoc/types.hpp>
#include <aoc2016/assembunny.hpp>
#include <aoc2016/inputs/day12.hpp>

#include <string_view>
#include <tuple>

namespace aoc::y2016::day12 {

[[nodiscard]] constexpr auto register_a(
    const std::string_view input,
    const i64              c
) -> Result {
    auto machine = assembunny::Machine{
        .program   = assembunny::parse_program(input),
        .registers = {0, 0, c, 0},
    };
    std::ignore = machine.run();
    return machine.registers.at(0);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return register_a(input, 0);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return register_a(input, 1);
}

namespace tests {
inline constexpr auto input              = R"(cpy 41 a
inc a
inc a
dec a
jnz a 2
dec a
)";
inline constexpr auto expected_result_p1 = Result{42};
inline constexpr auto expected_result_p2 = Result{42};

inline constexpr auto puzzle_expected_p1 = Result{318077};
inline constexpr auto puzzle_expected_p2 = Result{9227731};
} // namespace tests

} // namespace aoc::y2016::day12
