#pragma once
#include <aoc/core.hpp>
#include <aoc/point.hpp>
#include <aoc2016/inputs/day01.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2016::day01 {

// Every block visited, starting at the origin facing north
[[nodiscard]] constexpr auto walk(const std::string_view input) -> std::vector<Point<i64>> {
    auto visited = std::vector<Point<i64>>{{.x = 0, .y = 0}};
    auto heading = Point<i64>{.x = 0, .y = -1};
    std::ranges::for_each(split(input, ','), [&](const std::string_view field) {
        const auto step = strip(field);
        heading         = step.front() == 'R' ? quarter_turn(heading)
                                              : quarter_turn(quarter_turn(quarter_turn(heading)));
        std::ranges::for_each(std::views::iota(i64{0}, parse_integer<i64>(step.substr(1))), [&](i64) {
            visited.push_back(visited.back() + heading);
        });
    });
    return visited;
}

[[nodiscard]] constexpr auto distance(const Point<i64> point) -> Result {
    return std::max(point.x, -point.x) + std::max(point.y, -point.y);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return distance(walk(input).back());
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto visited        = walk(input);
    const auto [min_x, max_x] = std::ranges::minmax(visited | std::views::transform(&Point<i64>::x));
    const auto [min_y, max_y] = std::ranges::minmax(visited | std::views::transform(&Point<i64>::y));
    const auto width          = max_x - min_x + 1;
    auto       seen           = std::vector<u8>(static_cast<usize>(width * (max_y - min_y + 1)));
    const auto twice          = std::ranges::find_if(visited, [&](const Point<i64> point) {
        const auto index = static_cast<usize>(((point.y - min_y) * width) + point.x - min_x);
        return std::exchange(seen.at(index), 1) == 1;
    });
    return distance(*twice);
}

namespace tests {
inline constexpr auto input_p1           = "R5, L5, R5, R3";
inline constexpr auto input_p2           = "R8, R4, R4, R8";
inline constexpr auto expected_result_p1 = Result{12};
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{0};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2016::day01
