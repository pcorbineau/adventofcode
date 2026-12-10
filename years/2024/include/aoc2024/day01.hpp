#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day01.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2024::day01 {

using Lists = std::pair<std::vector<Result>, std::vector<Result>>;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Lists {
    const auto pairs = lines(input)
                     | std::views::transform([](const std::string_view line) {
                           const auto values = split(line, ' ')
                                             | to_integer<Result>
                                             | std::ranges::to<std::vector>();
                           return std::pair{values.front(), values.back()};
                       })
                     | std::ranges::to<std::vector>();
    return {
        pairs | std::views::keys | std::ranges::to<std::vector>(),
        pairs | std::views::values | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto [left, right] = parse_input(input);
    std::ranges::sort(left);
    std::ranges::sort(right);
    return sum(
        std::views::zip_transform(
            [](const Result a, const Result b) { return a > b ? a - b : b - a; },
            left,
            right
        )
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto [left, right] = parse_input(input);
    return sum(left | std::views::transform([&](const Result value) {
                   return value * std::ranges::count(right, value);
               }));
}

namespace tests {
inline constexpr auto input              = R"(3   4
4   3
2   5
1   3
3   9
3   3
)";
inline constexpr auto expected_result_p1 = Result{11};
inline constexpr auto expected_result_p2 = Result{31};

inline constexpr auto puzzle_expected_p1 = Result{1151792};
inline constexpr auto puzzle_expected_p2 = Result{21790168};
} // namespace tests

} // namespace aoc::y2024::day01
