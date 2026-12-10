#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2025/inputs/day03.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2025::day03 {

struct Joltage {
    usize  next; // index of the first battery still available
    Result value;
};

// Largest number made of `count` batteries of `bank`, kept in order
[[nodiscard]] constexpr auto max_joltage(
    const std::string_view bank,
    const usize            count
) -> Result {
    return std::ranges::fold_left(
               std::views::iota(usize{0}, count) | std::views::reverse,
               Joltage{.next = 0, .value = 0},
               [&](const Joltage joltage, const usize remaining) {
                   // Leave enough batteries for the `remaining` next digits
                   const auto candidates
                       = bank.substr(joltage.next, bank.size() - joltage.next - remaining);
                   const auto best = std::ranges::max(candidates);
                   return Joltage{
                       .next  = joltage.next + index_of(candidates, best) + 1,
                       .value = (joltage.value * 10) + (best - '0'),
                   };
               }
    ).value;
}

[[nodiscard]] constexpr auto total_joltage(
    const std::string_view input,
    const usize            count
) -> Result {
    return sum(lines(input) | std::views::transform([&](const std::string_view bank) {
                   return max_joltage(bank, count);
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return total_joltage(input, 2);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return total_joltage(input, 12);
}

namespace tests {
inline constexpr auto input              = R"(987654321111111
811111111111119
234234234234278
818181911112111
)";
inline constexpr auto expected_result_p1 = Result{357};
inline constexpr auto expected_result_p2 = Result{3121910778619};

inline constexpr auto puzzle_expected_p1 = Result{17095};
inline constexpr auto puzzle_expected_p2 = Result{168794698570517};
} // namespace tests

} // namespace aoc::y2025::day03
