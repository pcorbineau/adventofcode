#pragma once
#include <aoc/types.hpp>
#include <aoc2016/assembunny.hpp>
#include <aoc2016/inputs/day23.hpp>

#include <string_view>
#include <tuple>

namespace aoc::y2016::day23 {

[[nodiscard]] constexpr auto register_a(
    const std::string_view input,
    const i64              eggs
) -> Result {
    auto machine = assembunny::Machine{
        .program   = assembunny::parse_program(input),
        .registers = {eggs, 0, 0, 0},
    };
    std::ignore = machine.run();
    return machine.registers.at(0);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return register_a(input, 7);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return register_a(input, 12);
}

namespace tests {
inline constexpr auto input              = R"(cpy 2 a
tgl a
tgl a
tgl a
cpy 1 a
dec a
dec a
)";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{3};

inline constexpr auto puzzle_expected_p1 = Result{12000};
inline constexpr auto puzzle_expected_p2 = Result{479008560};
} // namespace tests

} // namespace aoc::y2016::day23
