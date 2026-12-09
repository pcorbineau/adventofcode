#pragma once
#include <aoc/core.hpp>
#include <aoc/graph.hpp>
#include <aoc/point.hpp>
#include <aoc2016/inputs/day13.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2016::day13 {

// Side of the explored square, comfortably larger than any reachable target
inline constexpr auto size = i64{64};

[[nodiscard]] constexpr auto is_open(
    const i64        favourite,
    const Point<i64> point
) -> bool {
    const auto [x, y] = point;
    const auto value  = (x * x) + (3 * x) + (2 * x * y) + y + (y * y) + favourite;
    return std::popcount(static_cast<u64>(value)) % 2 == 0;
}

[[nodiscard]] constexpr auto distances(const std::string_view input) -> std::vector<i32> {
    const auto favourite = parse_integer<i64>(strip(input));
    const auto neighbors = [&](const usize node) {
        const auto from
            = Point<i64>{.x = static_cast<i64>(node) % size, .y = static_cast<i64>(node) / size};
        return std::to_array<Point<i64>>(
                   {{.x = 1, .y = 0}, {.x = -1, .y = 0}, {.x = 0, .y = 1}, {.x = 0, .y = -1}}
               )
             | std::views::transform([&](const Point<i64> offset) { return from + offset; })
             | std::views::filter([&](const Point<i64> to) {
                   return to.x >= 0
                      and to.y >= 0
                      and to.x < size
                      and to.y < size
                      and is_open(favourite, to);
               })
             | std::views::transform([](const Point<i64> to) {
                   return static_cast<usize>((to.y * size) + to.x);
               })
             | std::ranges::to<std::vector>();
    };
    return bfs_distances(static_cast<usize>(size * size), neighbors, size + 1);
}

[[nodiscard]] constexpr auto steps_to(
    const std::string_view input,
    const Point<i64>       target
) -> Result {
    return distances(input).at(static_cast<usize>((target.y * size) + target.x));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return steps_to(input, {.x = 31, .y = 39});
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::count_if(distances(input), [](const i32 steps) {
        return steps != unreached and steps <= 50;
    });
}

namespace tests {
inline constexpr auto input              = "10";
inline constexpr auto target             = Point<i64>{.x = 7, .y = 4};
inline constexpr auto expected_result_p1 = Result{11};

inline constexpr auto puzzle_expected_p1 = Result{92};
inline constexpr auto puzzle_expected_p2 = Result{124};
} // namespace tests

} // namespace aoc::y2016::day13
