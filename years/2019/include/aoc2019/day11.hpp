#pragma once
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc2019/inputs/day11.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2019::day11 {

struct Panel {
    Point<Result> point;
    Result        color; // 1 for white

    constexpr auto operator<=>(const Panel&) const = default;
};

// Every panel painted by the robot, sorted, the robot starting on `start_color`
[[nodiscard]] constexpr auto paint(
    const std::string_view input,
    const Result           start_color
) -> std::vector<Panel> {
    auto       robot    = Intcode{parse_program(input)};
    auto       panels   = std::vector<Panel>{{.point = {.x = 0, .y = 0}, .color = start_color}};
    auto       position = Point<Result>{.x = 0, .y = 0};
    auto       facing   = Point<Result>{.x = 0, .y = -1};
    const auto find = [&] { return std::ranges::lower_bound(panels, position, {}, &Panel::point); };
    repeat_until([&] {
        const auto it = find();
        robot.push(it != panels.end() and it->point == position ? it->color : 0);
        if (robot.run() != Intcode::State::output) { return true; }
        const auto color = robot.output();
        if (const auto at = find(); at != panels.end() and at->point == position) {
            at->color = color;
        } else {
            panels.insert(at, {.point = position, .color = color});
        }
        robot.run();
        facing   = robot.output() == 1 ? quarter_turn(facing)
                                       : Point<Result>{.x = facing.y, .y = -facing.x};
        position = position + facing;
        return false;
    });
    return panels;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ssize(paint(input, 0));
}

// Registration identifier, one line per row, '#' for white
[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    const auto white = paint(input, 1)
                     | std::views::filter([](const Panel& panel) { return panel.color == 1; })
                     | std::views::transform(&Panel::point)
                     | std::ranges::to<std::vector>();
    const auto [min_x, max_x]
        = std::ranges::minmax(white | std::views::transform(&Point<Result>::x));
    const auto [min_y, max_y]
        = std::ranges::minmax(white | std::views::transform(&Point<Result>::y));
    return std::views::iota(min_y, max_y + 1)
         | std::views::transform([&](const Result y) {
               return std::views::iota(min_x, max_x + 1)
                    | std::views::transform([&, y](const Result x) {
                          return std::ranges::contains(white, Point<Result>{.x = x, .y = y}) ? '#'
                                                                                             : '.';
                      });
           })
         | std::views::join_with('\n')
         | std::ranges::to<std::string>();
}

namespace tests {
// Paints and turns as in the puzzle example, whatever the colors
inline constexpr auto input
    = "104,1,104,0,104,0,104,0,104,1,104,0,104,1,104,0,104,0,104,1,104,1,104,0,104,1,104,0,99";
inline constexpr auto expected_result_p1 = Result{6};
inline constexpr auto expected_result_p2 = "..#\n..#\n##.";

inline constexpr auto puzzle_expected_p1 = Result{1967};
inline constexpr auto puzzle_expected_p2 = R"(#..#.###..#..#.####..##..####.###..#..#
#.#..#..#.#..#.#....#..#....#.#..#.#.#.
##...###..#..#.###..#......#..###..##..
#.#..#..#.#..#.#....#.##..#...#..#.#.#.
#.#..#..#.#..#.#....#..#.#....#..#.#.#.
#..#.###...##..####..###.####.###..#..#)";
} // namespace tests

} // namespace aoc::y2019::day11
