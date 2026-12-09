#pragma once
#include <aoc/core.hpp>
#include <aoc/point.hpp>
#include <aoc2017/inputs/day11.hpp>

#include <algorithm>
#include <string_view>

namespace aoc::y2017::day11 {

// Axial hex coordinates: x along "se", y along "s"
[[nodiscard]] constexpr auto step(const std::string_view direction) -> Point<Result> {
    if (direction == "n") { return {.x = 0, .y = -1}; }
    if (direction == "s") { return {.x = 0, .y = 1}; }
    if (direction == "ne") { return {.x = 1, .y = -1}; }
    if (direction == "sw") { return {.x = -1, .y = 1}; }
    if (direction == "se") { return {.x = 1, .y = 0}; }
    return {.x = -1, .y = 0};
}

[[nodiscard]] constexpr auto distance(const Point<Result> position) -> Result {
    const auto z = position.x + position.y;
    return (std::max(position.x, -position.x) + std::max(position.y, -position.y) + std::max(z, -z))
         / 2;
}

struct Walk {
    Point<Result> position;
    Result        furthest;
};

[[nodiscard]] constexpr auto walk(const std::string_view input) -> Walk {
    return std::ranges::fold_left(
        split(strip(input), ','),
        Walk{},
        [](const Walk state, const std::string_view direction) {
            const auto position = state.position + step(direction);
            return Walk{
                .position = position,
                .furthest = std::max(state.furthest, distance(position)),
            };
        }
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return distance(walk(input).position);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return walk(input).furthest;
}

namespace tests {
inline constexpr auto input_p1           = "se,sw,se,sw,sw\n";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto input_p2           = "ne,ne,sw,sw\n";
inline constexpr auto expected_result_p2 = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{805};
inline constexpr auto puzzle_expected_p2 = Result{1535};
} // namespace tests

} // namespace aoc::y2017::day11
