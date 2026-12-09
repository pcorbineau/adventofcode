#pragma once
#include <aoc/core.hpp>
#include <aoc/paragraphs.hpp>
#include <aoc2022/inputs/day01.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day01 {

// Calories carried by each elf, most first
[[nodiscard]] constexpr auto sorted_calories(const std::string_view input) -> std::vector<Result> {
    auto calories = paragraphs(input)
                  | std::views::transform([](const std::string_view elf) {
                        return sum(lines(elf) | to_integer<Result>);
                    })
                  | std::ranges::to<std::vector>();
    std::ranges::sort(calories, std::ranges::greater{});
    return calories;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sorted_calories(input).front();
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(sorted_calories(input) | std::views::take(3));
}

namespace tests {
inline constexpr auto input              = R"(1000
2000
3000

4000

5000
6000

7000
8000
9000

10000
)";
inline constexpr auto expected_result_p1 = Result{24000};
inline constexpr auto expected_result_p2 = Result{45000};

inline constexpr auto puzzle_expected_p1 = Result{71934};
inline constexpr auto puzzle_expected_p2 = Result{211447};
} // namespace tests

} // namespace aoc::y2022::day01
