#pragma once
#include <aoc/core.hpp>
#include <aoc2020/inputs/day01.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day01 {

inline constexpr Result target = 2020;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Result> {
    auto entries = lines(input) | to_integer<Result> | std::ranges::to<std::vector>();
    std::ranges::sort(entries);
    return entries;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto entries = parse_input(input);
    const auto first   = *std::ranges::find_if(entries, [&](const Result entry) {
        return std::ranges::binary_search(entries, target - entry);
    });
    return first * (target - first);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto entries = parse_input(input);
    auto       pairs   = std::views::cartesian_product(entries, entries)
                     | std::views::filter([&](const auto& pair) {
                           const auto [a, b] = pair;
                           return a < b and std::ranges::binary_search(entries, target - a - b);
                       });
    const auto [a, b] = pairs.front();
    return a * b * (target - a - b);
}

namespace tests {
inline constexpr auto input              = R"(1721
979
366
299
675
1456
)";
inline constexpr auto expected_result_p1 = Result{514579};
inline constexpr auto expected_result_p2 = Result{241861950};

inline constexpr auto puzzle_expected_p1 = Result{0};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2020::day01
