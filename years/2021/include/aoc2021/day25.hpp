#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc2021/inputs/day25.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day25 {

// One herd: its symbol, where it steps to, and the cells its members occupy
struct Herd {
    char                      symbol;
    Point<isize>              step;
    std::vector<Point<isize>> members;
};

// Moves every member facing an empty cell, returns how many moved
[[nodiscard]] constexpr auto advance(
    Grid& grid,
    Herd& herd
) -> Result {
    const auto target = [&](const Point<isize> point) {
        const auto next = point + herd.step;
        return Point<isize>{.x = next.x % grid.width, .y = next.y % grid.height};
    };
    const auto moving = herd.members
                      | std::views::transform([&](const Point<isize> point) {
                            return grid.at(target(point)) == '.';
                        })
                      | std::ranges::to<std::vector>();
    std::ranges::for_each(
        std::views::iota(usize{0}, moving.size())
            | std::views::filter([&](const usize index) { return moving.at(index); }),
        [&](const usize index) {
            auto& point    = herd.members.at(index);
            grid.at(point) = '.';
            point          = target(point);
            grid.at(point) = herd.symbol;
        }
    );
    return std::ranges::count(moving, true);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto       grid    = parse_grid(input);
    const auto members = [&](const char symbol) {
        return grid.points()
             | std::views::filter([&](const Point<isize> point) {
                   return grid.at(point) == symbol;
               })
             | std::ranges::to<std::vector>();
    };
    auto east  = Herd{.symbol = '>', .step = {.x = 1, .y = 0}, .members = members('>')};
    auto south = Herd{.symbol = 'v', .step = {.x = 0, .y = 1}, .members = members('v')};
    auto steps = Result{0};
    repeat_until([&] {
        ++steps;
        const auto moved = advance(grid, east);
        return moved + advance(grid, south) == 0;
    });
    return steps;
}

// Day 25 has no second puzzle: the last star is given for the 49 others
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto input              = R"(v...>>.vv>
.vv>>.vv..
>>.>v>...v
>>v>>.>.v.
v>v.vv.v..
>.>>..v...
.vv..>.>v.
v.v..>>v.v
....v..v.>
)";
inline constexpr auto expected_result_p1 = Result{58};
inline constexpr auto expected_result_p2 = Result{0};

inline constexpr auto puzzle_expected_p1 = Result{360};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2021::day25
