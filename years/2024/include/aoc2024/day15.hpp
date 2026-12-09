#pragma once
#include <aoc/core.hpp>
#include <aoc/grid.hpp>
#include <aoc/orthogonal.hpp>
#include <aoc2024/inputs/day15.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2024::day15 {

inline constexpr auto wall  = '#';
inline constexpr auto empty = '.';
inline constexpr auto robot = '@';

[[nodiscard]] constexpr auto direction(const char move) -> Point<isize> {
    return orthogonal.at(index_of(std::string_view{"^>v<"}, move));
}

// Cells pushed by the robot, in push order; empty when blocked
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto pushed(
    const Grid&        grid,
    const Point<isize> start,
    const Point<isize> step
) -> std::vector<Point<isize>> {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    auto       cells   = std::vector{start};
    auto       head    = usize{0};
    auto       blocked = false;
    const auto queue   = [&](const Point<isize> point) {
        if (not std::ranges::contains(cells, point)) { cells.push_back(point); }
    };
    repeat_until([&] {
        if (head == cells.size() or blocked) { return true; }
        const auto next = cells.at(head++) + step;
        switch (grid.at(next)) {
        case wall: blocked = true; break;
        case 'O':  queue(next); break;
        case '[':
            queue(next);
            queue(next + orthogonal.at(1));
            break;
        case ']':
            queue(next);
            queue(next + orthogonal.at(3));
            break;
        default: break;
        }
        return false;
    });
    return blocked ? std::vector<Point<isize>>{} : cells;
}

[[nodiscard]] constexpr auto gps_sum(const std::string_view input) -> Result {
    const auto blank = input.find("\n\n");
    auto       grid  = parse_grid(input.substr(0, blank));
    auto       point = grid.point_of(static_cast<isize>(grid.cells.find(robot)));
    std::ranges::for_each(
        input.substr(blank) | std::views::filter([](const char c) { return c != '\n'; }),
        [&](const char move) {
            const auto step  = direction(move);
            const auto cells = pushed(grid, point, step);
            if (cells.empty()) { return; }
            std::ranges::for_each(cells | std::views::reverse, [&](const Point<isize> cell) {
                grid.at(cell + step) = grid.at(cell);
                grid.at(cell)        = empty;
            });
            point = point + step;
        }
    );
    return sum(
        grid.points()
        | std::views::filter([&](const Point<isize> p) {
              return grid.at(p) == 'O' or grid.at(p) == '[';
          })
        | std::views::transform([](const Point<isize> p) { return (100 * p.y) + p.x; })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return gps_sum(input);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto blank = input.find("\n\n");
    return gps_sum(
        (input.substr(0, blank)
         | std::views::transform([](const char c) -> std::string_view {
               switch (c) {
               case wall:  return "##";
               case 'O':   return "[]";
               case robot: return "@.";
               case '\n':  return "\n";
               default:    return "..";
               }
           })
         | std::views::join
         | std::ranges::to<std::string>())
        + std::string{input.substr(blank)}
    );
}

namespace tests {
inline constexpr auto input              = R"(##########
#..O..O.O#
#......O.#
#.OO..O.O#
#..O@..O.#
#O#..O...#
#O..O..O.#
#.OO.O.OO#
#....O...#
##########

<vv>^<v^>v>^vv^v>v<>v^v<v<^vv<<<^><<><>>v<vvv<>^v^>^<<<><<v<<<v^vv^v>^
vvv<<^>^v^^><<>>><>^<<><^vv^^<>vvv<>><^^v>^>vv<>v<<<<v<^v>^<^^>>>^<v<v
><>vv>v^v^<>><>>>><^^>vv>v<^^^>>v^v^<^^>v^^>v^<^v>v<>>v^v^<v>v^^<^^vv<
<<v<^>>^^^^>>>v^<>vvv^><v<<<>^^^vv^<vvv>^>v<^^^^v<>^>vvvv><>>v^<<^^^^^
^><^><>>><>^^<<^^v>>><^<v>^<vv>>v>>>^v><>^v><<<<v>>v<v<v>vvv>^<><<>^><
^>><>^v<><^vvv<^^<><v<<<<<><^v<<<><<<^^<v<^^^><^>>^<v^><<<^>>^v<v^v<v^
>^>>^v>vv>^<<^v<>><<><<v<<v><>v<^vv<<<>^^v^>^^>>><<^v>>v^v><^^>>^<>vv^
<><^^>^^^<><vvvvv^v<v<<>^v<v>v<<^><<><<><<<^^<<<^<<>><<><^^^>^^<>^>v<>
^^>vv<^v^v<vv>^<><v<^v>^^^>>>^^vvv^>vvv<>>>^<^>>>>>^<<^v>^vvv<>^<><<v>
v^^>>><<^^<>>^v^<v^vv<>v^<<>^<^v^v><^<<<><<^<v><v<>vv>>v><v^<vv<>v^<<^
)";
inline constexpr auto expected_result_p1 = Result{10092};
inline constexpr auto expected_result_p2 = Result{9021};

inline constexpr auto puzzle_expected_p1 = Result{1412971};
inline constexpr auto puzzle_expected_p2 = Result{1429299};
} // namespace tests

} // namespace aoc::y2024::day15
