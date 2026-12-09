#pragma once
#include <aoc/core.hpp>
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc/manhattan.hpp>
#include <aoc/orthogonal.hpp>
#include <aoc2024/inputs/day20.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2024::day20 {

// Cheats of at most `duration` picoseconds saving at least `saving`
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto cheats(
    const std::string_view input,
    const isize            duration,
    const i32              saving
) -> Result {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    const auto grid      = parse_grid(input);
    const auto distances = bfs_distances(
        grid.cells.size(),
        [&](const usize index) {
            const auto point = grid.point_of(static_cast<isize>(index));
            return orthogonal
                 | std::views::transform([=](const Point<isize> step) { return point + step; })
                 | std::views::filter([&](const Point<isize> next) { return grid.at(next) != '#'; })
                 | std::views::transform([&](const Point<isize> next) {
                       return cell_index(grid, next);
                   });
        },
        grid.cells.find('S')
    );
    const auto offsets = std::views::cartesian_product(
                             std::views::iota(-duration, duration + 1),
                             std::views::iota(-duration, duration + 1)
                         )
                       | std::views::transform([](const auto& pair) {
                             return Point<isize>{.x = std::get<0>(pair), .y = std::get<1>(pair)};
                         })
                       | std::views::filter([&](const Point<isize> offset) {
                             return manhattan(offset) >= 2 and manhattan(offset) <= duration;
                         })
                       | std::ranges::to<std::vector>();
    const auto track = grid.points()
                     | std::views::filter([&](const Point<isize> from) {
                           return distances.at(cell_index(grid, from)) != unreached;
                       })
                     | std::ranges::to<std::vector>();
    return sum(track | std::views::transform([&](const Point<isize> from) {
                   const auto start = distances.at(cell_index(grid, from));
                   return std::ranges::count_if(offsets, [&](const Point<isize> offset) {
                       const auto to = from + offset;
                       return grid.contains(to)
                          and distances.at(cell_index(grid, to)) - start - manhattan(offset)
                                  >= saving;
                   });
               }));
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const i32              saving = 100
) -> Result {
    return cheats(input, 2, saving);
}

[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const i32              saving = 100
) -> Result {
    return cheats(input, 20, saving);
}

namespace tests {
inline constexpr auto input              = R"(###############
#...#...#.....#
#.#.#.#.#.###.#
#S#...#.#.#...#
#######.#.#.###
#######.#.#...#
#######.#.###.#
###..E#...#...#
###.#######.###
#...###...#...#
#.#####.#.###.#
#.#...#.#.#...#
#.#.#.#.#.#.###
#...#...#...###
###############
)";
inline constexpr auto saving_p1          = i32{20};
inline constexpr auto saving_p2          = i32{50};
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = Result{285};

inline constexpr auto puzzle_expected_p1 = Result{1422};
inline constexpr auto puzzle_expected_p2 = Result{1009299};
} // namespace tests

} // namespace aoc::y2024::day20
