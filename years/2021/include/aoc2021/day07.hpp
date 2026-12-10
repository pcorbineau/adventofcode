#pragma once
#include <aoc/math.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day07.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day07 {

[[nodiscard]] constexpr auto positions(const std::string_view input) -> std::vector<Result> {
    return split(strip(input), ',') | to_integer<Result> | std::ranges::to<std::vector>();
}

template <typename Cost>
[[nodiscard]] constexpr auto fuel(
    const std::vector<Result>& crabs,
    const Result               target,
    const Cost&                cost
) -> Result {
    return sum(crabs | std::views::transform([&](const Result crab) {
                   return cost(absolute(crab - target));
               }));
}

// The median minimises the sum of distances
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto crabs = positions(input);
    std::ranges::nth_element(crabs, crabs.begin() + (std::ssize(crabs) / 2));
    return fuel(crabs, crabs.at(crabs.size() / 2), [](const Result distance) { return distance; });
}

// The optimum of the triangular cost lies within 1/2 of the mean
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto crabs = positions(input);
    const auto mean  = sum(crabs) / std::ssize(crabs);
    return std::ranges::min(
        std::views::iota(mean - 1, mean + 2) | std::views::transform([&](const Result target) {
            return fuel(crabs, target, [](const Result distance) {
                return distance * (distance + 1) / 2;
            });
        })
    );
}

namespace tests {
inline constexpr auto input              = "16,1,2,0,4,2,7,1,2,14\n";
inline constexpr auto expected_result_p1 = Result{37};
inline constexpr auto expected_result_p2 = Result{168};

inline constexpr auto puzzle_expected_p1 = Result{331067};
inline constexpr auto puzzle_expected_p2 = Result{92881128};
} // namespace tests

} // namespace aoc::y2021::day07
