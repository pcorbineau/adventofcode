#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day06.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2021::day06 {

// Fish count per timer value
using Population = std::array<Result, 9>;

[[nodiscard]] constexpr auto simulate(
    const std::string_view input,
    const i32              days
) -> Result {
    auto population = Population{};
    std::ranges::for_each(split(strip(input), ',') | to_integer<usize>, [&](const usize timer) {
        ++population.at(timer);
    });
    std::ranges::for_each(std::views::iota(0, days), [&](const i32) {
        std::ranges::rotate(population, std::next(population.begin()));
        population.at(6) += population.at(8);
    });
    return sum(population);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return simulate(input, 80);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return simulate(input, 256);
}

namespace tests {
inline constexpr auto input              = "3,4,3,1,2\n";
inline constexpr auto expected_result_p1 = Result{5934};
inline constexpr auto expected_result_p2 = Result{26984457539};

inline constexpr auto puzzle_expected_p1 = Result{386536};
inline constexpr auto puzzle_expected_p2 = Result{1732821262171};
} // namespace tests

} // namespace aoc::y2021::day06
