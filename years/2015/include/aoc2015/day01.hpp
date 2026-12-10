#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day01.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day01 {

[[nodiscard]] constexpr auto moves(const std::string_view input) {
    return strip(input)
         | std::views::transform([](const char paren) { return paren == '(' ? Result{1} : -1; });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(moves(input));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto floors = moves(input) | std::ranges::to<std::vector>();
    std::partial_sum(floors.begin(), floors.end(), floors.begin());
    return static_cast<Result>(index_of(floors, -1)) + 1;
}

namespace tests {
inline constexpr auto input              = "()())";
inline constexpr auto expected_result_p1 = Result{-1};
inline constexpr auto expected_result_p2 = Result{5};

inline constexpr auto puzzle_expected_p1 = Result{232};
inline constexpr auto puzzle_expected_p2 = Result{1783};
} // namespace tests

} // namespace aoc::y2015::day01
