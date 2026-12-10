#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day10.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day10 {

// Sorted joltages, with the outlet (0) but not the device
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<usize> {
    auto joltages = lines(input) | to_integer<usize> | std::ranges::to<std::vector>();
    joltages.push_back(0);
    std::ranges::sort(joltages);
    return joltages;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto joltages = parse_input(input);
    const auto differences
        = joltages
        | std::views::pairwise_transform([](const usize a, const usize b) { return b - a; })
        | std::ranges::to<std::vector>();
    // The device is always 3 above the highest adapter
    return std::ranges::count(differences, 1) * (std::ranges::count(differences, 3) + 1);
}

// Number of ways to reach each joltage
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto joltages = parse_input(input);
    auto       ways     = std::vector<Result>(joltages.back() + 1, 0);
    ways.front()        = 1;
    std::ranges::for_each(joltages | std::views::drop(1), [&](const usize joltage) {
        ways.at(joltage) = sum(
            std::views::iota(joltage - std::min(joltage, usize{3}), joltage)
            | std::views::transform([&](const usize from) { return ways.at(from); })
        );
    });
    return ways.back();
}

namespace tests {
inline constexpr auto input              = R"(16
10
15
5
1
11
7
19
6
12
4
)";
inline constexpr auto expected_result_p1 = Result{35};
inline constexpr auto expected_result_p2 = Result{8};

inline constexpr auto puzzle_expected_p1 = Result{2048};
inline constexpr auto puzzle_expected_p2 = Result{1322306994176};
} // namespace tests

} // namespace aoc::y2020::day10
