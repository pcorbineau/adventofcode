#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day09.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day09 {

// NOLINTBEGIN(misc-no-recursion)
// Next value of `sequence`, from its successive differences
[[nodiscard]] constexpr auto extrapolate(const std::vector<Result>& sequence) -> Result {
    if (std::ranges::all_of(sequence, [](const Result value) { return value == 0; })) { return 0; }
    return sequence.back()
         + extrapolate(
               sequence
               | std::views::pairwise_transform([](const Result lhs, const Result rhs) {
                     return rhs - lhs;
                 })
               | std::ranges::to<std::vector>()
         );
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto solve(
    const std::string_view input,
    const bool             backwards
) -> Result {
    return sum(lines(input) | std::views::transform([&](const std::string_view line) {
                   auto sequence
                       = split(line, ' ') | to_integer<Result> | std::ranges::to<std::vector>();
                   if (backwards) { std::ranges::reverse(sequence); }
                   return extrapolate(sequence);
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return solve(input, false);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return solve(input, true);
}

namespace tests {
inline constexpr auto input              = R"(0 3 6 9 12 15
1 3 6 10 15 21
10 13 16 21 30 45
)";
inline constexpr auto expected_result_p1 = Result{114};
inline constexpr auto expected_result_p2 = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{1955513104};
inline constexpr auto puzzle_expected_p2 = Result{1131};
} // namespace tests

} // namespace aoc::y2023::day09
