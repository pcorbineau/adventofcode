#pragma once
#include <aoc/core.hpp>
#include <aoc/disjoint_sets.hpp>
#include <aoc/grid.hpp>
#include <aoc/orthogonal.hpp>
#include <aoc2021/inputs/day09.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day09 {

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto grid = parse_grid(input);
    return sum(
        grid.points()
        | std::views::filter([&](const Point<isize> point) {
              return std::ranges::all_of(orthogonal, [&](const Point<isize> offset) {
                  const auto next = point + offset;
                  return not grid.contains(next) or grid.at(next) > grid.at(point);
              });
          })
        | std::views::transform([&](const Point<isize> point) {
              return Result{grid.at(point) - '0' + 1};
          })
    );
}

// Basins are the connected components of non-9 cells
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto grid    = parse_grid(input);
    const auto cell_of = [&](const Point<isize> point) { return cell_index(grid, point); };
    const auto in_basin
        = [&](const Point<isize> point) { return grid.contains(point) and grid.at(point) != '9'; };
    auto basins = DisjointSets{grid.cells.size()};
    std::ranges::for_each(
        grid.points() | std::views::filter(in_basin),
        [&](const Point<isize> point) {
            std::ranges::for_each(
                std::array{orthogonal.at(1), orthogonal.at(2)},
                [&](const Point<isize> offset) {
                    if (in_basin(point + offset)) {
                        basins.unite(cell_of(point), cell_of(point + offset));
                    }
                }
            );
        }
    );
    auto sizes = grid.points()
               | std::views::filter(in_basin)
               | std::views::filter([&](const Point<isize> point) {
                     return basins.find(cell_of(point)) == cell_of(point);
                 })
               | std::views::transform([&](const Point<isize> point) {
                     return static_cast<Result>(basins.size_of(cell_of(point)));
                 })
               | std::ranges::to<std::vector>();
    std::ranges::sort(sizes, std::greater{});
    return product(sizes | std::views::take(3));
}

namespace tests {
inline constexpr auto input              = R"(2199943210
3987894921
9856789892
8767896789
9899965678
)";
inline constexpr auto expected_result_p1 = Result{15};
inline constexpr auto expected_result_p2 = Result{1134};

inline constexpr auto puzzle_expected_p1 = Result{545};
inline constexpr auto puzzle_expected_p2 = Result{950600};
} // namespace tests

} // namespace aoc::y2021::day09
