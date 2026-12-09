#pragma once
#include <aoc/core.hpp>
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc2023/inputs/day21.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day21 {

inline constexpr auto steps = std::to_array<Point<isize>>(
    {{.x = 0, .y = -1}, {.x = 1, .y = 0}, {.x = 0, .y = 1}, {.x = -1, .y = 0}}
);

// Steps from S to each garden plot
[[nodiscard]] constexpr auto distances(const Grid& grid) -> std::vector<i32> {
    return bfs_distances(
        grid.cells.size(),
        [&](const usize node) {
            const auto from = grid.point_of(static_cast<isize>(node));
            return steps
                 | std::views::transform([&](const Point<isize> step) { return from + step; })
                 | std::views::filter([&](const Point<isize> to) {
                       return grid.contains(to) and grid.at(to) != '#';
                   })
                 | std::views::transform([&](const Point<isize> to) {
                       return static_cast<usize>((to.y * grid.width) + to.x);
                   })
                 | std::ranges::to<std::vector>();
        },
        grid.cells.find('S')
    );
}

// Plots reachable in exactly `count` steps (on the finite map)
[[nodiscard]] constexpr auto reachable(
    const std::string_view input,
    const i32              count
) -> Result {
    return std::ranges::count_if(distances(parse_grid(input)), [&](const i32 distance) {
        return distance != unreached and distance <= count and distance % 2 == count % 2;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return reachable(input, 64);
}

// The real input is a square with S at its centre and clear middle row, column
// and border: the reachable area is a diamond of n map copies in each direction,
// made of whole maps of both parities with the outer corners cut or added
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto grid      = parse_grid(input);
    const auto distances = day21::distances(grid);
    const auto half      = grid.width / 2;
    const auto n         = (26'501'365 - half) / grid.width;
    const auto count     = [&](const i32 parity, const bool corners_only) {
        return static_cast<Result>(std::ranges::count_if(distances, [&](const i32 distance) {
            return distance != unreached
               and distance % 2 == parity
               and (not corners_only or distance > half);
        }));
    };
    return ((n + 1) * (n + 1) * count(1, false))
         + (n * n * count(0, false))
         - ((n + 1) * count(1, true))
         + (n * count(0, true));
}

namespace tests {
inline constexpr auto input              = R"(...........
.....###.#.
.###.##..#.
..#.#...#..
....#.#....
.##..S####.
.##..#...#.
.......##..
.##.#.####.
.##..##.##.
...........
)";
inline constexpr auto expected_result_p1 = Result{16};

inline constexpr auto puzzle_expected_p1 = Result{3816};
inline constexpr auto puzzle_expected_p2 = Result{634549784009844};
} // namespace tests

} // namespace aoc::y2023::day21
