#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2017/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day02 {

// Sum over the rows of the spreadsheet of `row_value(row)`
[[nodiscard]] constexpr auto checksum(
    const std::string_view input,
    auto                   row_value
) -> Result {
    return sum(lines(input) | std::views::transform([&](const std::string_view line) {
                   return row_value(integers<Result>(line));
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return checksum(input, [](const std::vector<Result>& row) {
        const auto [low, high] = std::ranges::minmax(row);
        return high - low;
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return checksum(input, [](const std::vector<Result>& row) {
        auto quotients = std::views::cartesian_product(row, row)
                       | std::views::filter([](const auto pair) {
                             const auto [lhs, rhs] = pair;
                             return lhs > rhs and lhs % rhs == 0;
                         })
                       | std::views::transform([](const auto pair) {
                             const auto [lhs, rhs] = pair;
                             return lhs / rhs;
                         });
        return *std::ranges::begin(quotients);
    });
}

namespace tests {
inline constexpr auto input_p1           = "5 1 9 5\n7 5 3\n2 4 6 8\n";
inline constexpr auto expected_result_p1 = Result{18};
inline constexpr auto input_p2           = "5 9 2 8\n9 4 7 3\n3 8 6 5\n";
inline constexpr auto expected_result_p2 = Result{9};

inline constexpr auto puzzle_expected_p1 = Result{47623};
inline constexpr auto puzzle_expected_p2 = Result{312};
} // namespace tests

} // namespace aoc::y2017::day02
