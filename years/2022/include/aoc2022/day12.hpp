#pragma once
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc/ranges.hpp>
#include <aoc2022/inputs/day12.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace aoc::y2022::day12 {

inline constexpr auto steps = std::to_array<Point<isize>>({
    {.x = 1, .y = 0},
    {.x = -1, .y = 0},
    {.x = 0, .y = 1},
    {.x = 0, .y = -1},
});

[[nodiscard]] constexpr auto elevation(const char square) noexcept -> char {
    switch (square) {
    case 'S': return 'a';
    case 'E': return 'z';
    default:  return square;
    }
}

struct Hill {
    Grid             grid;
    std::vector<i32> steps_to_end; // per cell, walking backward from E
};

[[nodiscard]] constexpr auto explore(const std::string_view input) -> Hill {
    auto       grid      = parse_grid(input);
    const auto neighbors = [&grid](const usize index) {
        const auto point = grid.point_of(static_cast<isize>(index));
        const auto from  = elevation(grid.at(point));
        return steps
             | std::views::transform([point](const Point<isize> step) { return point + step; })
             | std::views::filter([&](const Point<isize> next) {
                   return grid.contains(next) and from - elevation(grid.at(next)) <= 1;
               })
             | std::views::transform([&grid](const Point<isize> next) {
                   return (next.y * grid.width) + next.x;
               })
             | std::ranges::to<std::vector>();
    };
    const auto end      = index_of(grid.cells, 'E');
    auto       distance = bfs_distances(grid.cells.size(), neighbors, end);
    return {.grid = std::move(grid), .steps_to_end = std::move(distance)};
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto hill = explore(input);
    return hill.steps_to_end.at(index_of(hill.grid.cells, 'S'));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto hill = explore(input);
    return std::ranges::min(
        std::views::zip(hill.grid.cells, hill.steps_to_end)
        | std::views::filter([](const auto& cell) {
              return elevation(std::get<0>(cell)) == 'a' and std::get<1>(cell) != unreached;
          })
        | std::views::values
    );
}

namespace tests {
inline constexpr auto input              = R"(Sabqponm
abcryxxl
accszExk
acctuvwj
abdefghi
)";
inline constexpr auto expected_result_p1 = Result{31};
inline constexpr auto expected_result_p2 = Result{29};

inline constexpr auto puzzle_expected_p1 = Result{481};
inline constexpr auto puzzle_expected_p2 = Result{480};
} // namespace tests

} // namespace aoc::y2022::day12
