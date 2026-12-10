#pragma once
#include <aoc/grid.hpp>
#include <aoc/types.hpp>
#include <aoc2015/inputs/day18.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2015::day18 {

inline constexpr usize animation_steps = 100;

// Lights after `steps`, on a grid padded with a border of off lights
[[nodiscard]] constexpr auto animate(
    const std::string_view input,
    const usize            steps,
    const bool             stuck_corners
) -> Result {
    const auto grid   = parse_grid(input);
    const auto side   = static_cast<usize>(grid.width) + 2;
    auto       lights = std::vector<u8>(side * side);
    const auto index  = [&](const Point<isize> point) {
        return (static_cast<usize>(point.y + 1) * side) + static_cast<usize>(point.x + 1);
    };
    std::ranges::for_each(grid.points(), [&](const Point<isize> point) {
        lights.at(index(point)) = grid.at(point) == '#' ? 1 : 0;
    });
    const auto last    = grid.width - 1;
    const auto corners = std::array{
        index({.x = 0, .y = 0}),
        index({.x = last, .y = 0}),
        index({.x = 0, .y = last}),
        index({.x = last, .y = last}),
    };
    const auto light_corners = [&] {
        if (stuck_corners) {
            std::ranges::for_each(corners, [&](const usize corner) { lights.at(corner) = 1; });
        }
    };
    const auto cells
        = grid.points() | std::views::transform(index) | std::ranges::to<std::vector>();

    light_corners();
    std::ranges::for_each(std::views::iota(usize{0}, steps), [&](usize) {
        auto next = lights;
        std::ranges::for_each(cells, [&](const usize i) {
            const auto around = lights.at(i - side - 1)
                              + lights.at(i - side)
                              + lights.at(i - side + 1)
                              + lights.at(i - 1)
                              + lights.at(i + 1)
                              + lights.at(i + side - 1)
                              + lights.at(i + side)
                              + lights.at(i + side + 1);
            next.at(i) = around == 3 or (around == 2 and lights.at(i) == 1) ? 1 : 0;
        });
        lights = std::move(next);
        light_corners();
    });
    return std::ranges::count(lights, 1);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return animate(input, animation_steps, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return animate(input, animation_steps, true);
}

namespace tests {
inline constexpr auto input              = R"(.#.#.#
...##.
#....#
..#...
#.#..#
####..
)";
inline constexpr auto expected_result_p1 = Result{4};  // after 4 steps
inline constexpr auto expected_result_p2 = Result{17}; // after 5 steps

inline constexpr auto puzzle_expected_p1 = Result{1061};
inline constexpr auto puzzle_expected_p2 = Result{1006};
} // namespace tests

} // namespace aoc::y2015::day18
