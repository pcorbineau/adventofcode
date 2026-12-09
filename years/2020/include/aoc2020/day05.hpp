#pragma once
#include <aoc/core.hpp>
#include <aoc2020/inputs/day05.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day05 {

// The pass is the seat ID in binary: B and R are ones
[[nodiscard]] constexpr auto seat_id(const std::string_view pass) -> Result {
    return std::ranges::fold_left(pass, Result{0}, [](const Result id, const char c) {
        return (id * 2) + Result{c == 'B' or c == 'R'};
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::max(lines(input) | std::views::transform(seat_id));
}

// The only gap between two taken seats
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto ids = lines(input) | std::views::transform(seat_id) | std::ranges::to<std::vector>();
    std::ranges::sort(ids);
    return *std::ranges::adjacent_find(ids, [](const Result a, const Result b) {
        return b - a == 2;
    }) + 1;
}

namespace tests {
inline constexpr auto input              = R"(BFFFBBFRRR
FFFBBBFRRR
BBFFBBFRLL
)";
inline constexpr auto expected_result_p1 = Result{820};
// Seats 5, 6 and 8
inline constexpr auto input_p2           = R"(FFFFFFFRLR
FFFFFFFRRL
FFFFFFBLLL
)";
inline constexpr auto expected_result_p2 = Result{7};

inline constexpr auto puzzle_expected_p1 = Result{888};
inline constexpr auto puzzle_expected_p2 = Result{522};
} // namespace tests

} // namespace aoc::y2020::day05
