#pragma once
#include <aoc/core.hpp>
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc/orthogonal.hpp>
#include <aoc2024/inputs/day10.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day10 {

// Cells one step higher than `index`
[[nodiscard]] constexpr auto uphill(
    const Grid& grid,
    const usize index
) {
    const auto point = grid.point_of(static_cast<isize>(index));
    return orthogonal
         | std::views::transform([=](const Point<isize> step) { return point + step; })
         | std::views::filter([&grid, point](const Point<isize> next) {
               return grid.contains(next) and grid.at(next) == grid.at(point) + 1;
           })
         | std::views::transform([&grid](const Point<isize> next) {
               return cell_index(grid, next);
           });
}

[[nodiscard]] constexpr auto trailheads(const Grid& grid) {
    return std::views::iota(usize{0}, grid.cells.size())
         | std::views::filter([&grid](const usize index) { return grid.cells.at(index) == '0'; });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto grid = parse_grid(input);
    return sum(trailheads(grid) | std::views::transform([&](const usize head) {
                   const auto distances = bfs_distances(
                       grid.cells.size(),
                       [&](const usize index) { return uphill(grid, index); },
                       head
                   );
                   return std::ranges::count(distances, 9);
               }));
}

// Trails to a 9 from each cell, highest cells first
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto grid = parse_grid(input);
    auto order = std::views::iota(usize{0}, grid.cells.size()) | std::ranges::to<std::vector>();
    std::ranges::sort(order, std::greater{}, [&](const usize index) {
        return grid.cells.at(index);
    });
    auto trails = std::vector<Result>(grid.cells.size());
    std::ranges::for_each(order, [&](const usize index) {
        trails.at(index)
            = grid.cells.at(index) == '9'
                ? 1
                : sum(uphill(grid, index)
                      | std::views::transform([&](const usize next) { return trails.at(next); }));
    });
    return sum(trailheads(grid) | std::views::transform([&](const usize head) {
                   return trails.at(head);
               }));
}

namespace tests {
inline constexpr auto input              = R"(89010123
78121874
87430965
96549874
45678903
32019012
01329801
10456732
)";
inline constexpr auto expected_result_p1 = Result{36};
inline constexpr auto expected_result_p2 = Result{81};

inline constexpr auto puzzle_expected_p1 = Result{582};
inline constexpr auto puzzle_expected_p2 = Result{1302};
} // namespace tests

} // namespace aoc::y2024::day10
