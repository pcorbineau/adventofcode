#pragma once
#include <aoc/core.hpp>
#include <aoc/dijkstra.hpp>
#include <aoc/grid.hpp>
#include <aoc/orthogonal.hpp>
#include <aoc2024/inputs/day16.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2024::day16 {

inline constexpr auto turn_cost = i64{1000};
inline constexpr auto east      = usize{1};

// Node: cell * 4 + direction
struct Maze {
    Grid  grid;
    usize start{};
    usize end{};
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Maze {
    auto       grid  = parse_grid(input);
    const auto start = grid.cells.find('S');
    const auto end   = grid.cells.find('E');
    return {.grid = std::move(grid), .start = start, .end = end};
}

// Moving forward goes `sign` steps along the direction (-1: reversed graph)
[[nodiscard]] constexpr auto costs(
    const Maze&               maze,
    const std::vector<usize>& sources,
    const isize               sign
) -> std::vector<i64> {
    const auto& grid = maze.grid;
    const auto  dirs = orthogonal.size();
    return dijkstra_costs(
        grid.cells.size() * dirs,
        [&](const usize node, const auto& push) {
            const auto cell = node / dirs;
            const auto dir  = node % dirs;
            const auto step = orthogonal.at(dir);
            const auto next = grid.point_of(static_cast<isize>(cell))
                            + Point<isize>{.x = step.x * sign, .y = step.y * sign};
            if (grid.at(next) != '#') { push((cell_index(grid, next) * dirs) + dir, 1); }
            push((cell * dirs) + ((dir + 1) % dirs), turn_cost);
            push((cell * dirs) + ((dir + dirs - 1) % dirs), turn_cost);
        },
        sources
    );
}

[[nodiscard]] constexpr auto ends(const Maze& maze) -> std::vector<usize> {
    return std::views::iota(usize{0}, orthogonal.size())
         | std::views::transform([&](const usize dir) {
               return (maze.end * orthogonal.size()) + dir;
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto maze = parse_input(input);
    return costs(maze, ends(maze), -1).at((maze.start * orthogonal.size()) + east);
}

// Tiles where start cost + cost to end is the best score
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto maze = parse_input(input);
    const auto dirs = orthogonal.size();
    const auto from = costs(maze, {(maze.start * dirs) + east}, 1);
    const auto to   = costs(maze, ends(maze), -1);
    const auto best = to.at((maze.start * dirs) + east);
    return static_cast<Result>(std::ranges::count_if(
        std::views::iota(usize{0}, maze.grid.cells.size()),
        [&](const usize cell) {
            return std::ranges::any_of(std::views::iota(usize{0}, dirs), [&](const usize dir) {
                const auto node = (cell * dirs) + dir;
                return from.at(node) != unreachable_cost
                   and to.at(node) != unreachable_cost
                   and from.at(node) + to.at(node) == best;
            });
        }
    ));
}

namespace tests {
inline constexpr auto input_1              = R"(###############
#.......#....E#
#.#.###.#.###.#
#.....#.#...#.#
#.###.#####.#.#
#.#.#.......#.#
#.#.#####.###.#
#...........#.#
###.#.#####.#.#
#...#.....#.#.#
#.#.#.###.#.#.#
#.....#...#.#.#
#.###.#.#.#.#.#
#S..#.....#...#
###############
)";
inline constexpr auto input_2              = R"(#################
#...#...#...#..E#
#.#.#.#.#.#.#.#.#
#.#.#.#...#...#.#
#.#.#.#.###.#.#.#
#...#.#.#.....#.#
#.#.#.#.#.#####.#
#.#...#.#.#.....#
#.#.#####.#.###.#
#.#.#.......#...#
#.#.###.#####.###
#.#.#...#.....#.#
#.#.#.#####.###.#
#.#.#.........#.#
#.#.#.#########.#
#S#.............#
#################
)";
inline constexpr auto expected_result_p1_1 = Result{7036};
inline constexpr auto expected_result_p1_2 = Result{11048};
inline constexpr auto expected_result_p2_1 = Result{45};
inline constexpr auto expected_result_p2_2 = Result{64};

inline constexpr auto puzzle_expected_p1 = Result{99460};
inline constexpr auto puzzle_expected_p2 = Result{500};
} // namespace tests

} // namespace aoc::y2024::day16
