#pragma once

#include <cstdint>
#include <format>
#include <string>
#include <string_view>

using Year = std::uint16_t;
using Day  = std::uint8_t;

using SolverFn = std::string (*)(std::string_view);

struct Solution {
    Year             year;
    Day              day;
    std::string_view input;
    SolverFn         part1;
    SolverFn         part2;
};

// AOC_SOLUTION(2025, 1, day01) registers aoc::y2025::day01::part1/part2 on its
// embedded input (a macro to splice the namespace names)
// NOLINTBEGIN(cppcoreguidelines-macro-usage)
#define AOC_SOLUTION(YEAR, DAY, NS)                                                                \
    Solution {                                                                                     \
        .year = (YEAR), .day = (DAY), .input = aoc::y##YEAR::inputs::NS,                           \
        .part1 = [](std::string_view input) -> std::string {                                       \
            return std::format("{}", aoc::y##YEAR::NS::part1(input));                              \
        },                                                                                         \
        .part2 = [](std::string_view input) -> std::string {                                       \
            return std::format("{}", aoc::y##YEAR::NS::part2(input));                              \
        },                                                                                         \
    }
// NOLINTEND(cppcoreguidelines-macro-usage)
