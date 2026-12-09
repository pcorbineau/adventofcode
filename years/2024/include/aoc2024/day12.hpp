#pragma once
#include <aoc/core.hpp>
#include <aoc/disjoint_sets.hpp>
#include <aoc/grid.hpp>
#include <aoc/orthogonal.hpp>
#include <aoc2024/inputs/day12.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day12 {

[[nodiscard]] constexpr auto same_plant(
    const Grid&        grid,
    const Point<isize> point,
    const Point<isize> other
) -> bool {
    return grid.contains(other) and grid.at(other) == grid.at(point);
}

[[nodiscard]] constexpr auto fences(
    const Grid&        grid,
    const Point<isize> point
) -> Result {
    return static_cast<Result>(std::ranges::count_if(orthogonal, [&](const Point<isize> step) {
        return not same_plant(grid, point, point + step);
    }));
}

// Corners of the region at `point`: as many as its sides
[[nodiscard]] constexpr auto corners(
    const Grid&        grid,
    const Point<isize> point
) -> Result {
    return static_cast<Result>(
        std::ranges::count_if(std::views::iota(usize{0}, orthogonal.size()), [&](const usize dir) {
            const auto first  = orthogonal.at(dir);
            const auto second = orthogonal.at((dir + 1) % orthogonal.size());
            const auto a      = same_plant(grid, point, point + first);
            const auto b      = same_plant(grid, point, point + second);
            return (not a and not b)
                or (a and b and not same_plant(grid, point, point + first + second));
        })
    );
}

// Sum over regions of area * the sum of `cost` over its cells
template <typename F>
[[nodiscard]] constexpr auto price(
    const std::string_view input,
    F                      cost
) -> Result {
    const auto grid    = parse_grid(input);
    auto       regions = DisjointSets{grid.cells.size()};
    std::ranges::for_each(grid.points(), [&](const Point<isize> point) {
        std::ranges::for_each(
            orthogonal | std::views::drop(1) | std::views::take(2),
            [&](const Point<isize> step) {
                if (same_plant(grid, point, point + step)) {
                    regions.unite(cell_index(grid, point), cell_index(grid, point + step));
                }
            }
        );
    });
    auto costs = std::vector<Result>(grid.cells.size());
    std::ranges::for_each(grid.points(), [&](const Point<isize> point) {
        costs.at(regions.find(cell_index(grid, point))) += cost(grid, point);
    });
    return sum(
        std::views::iota(usize{0}, grid.cells.size())
        | std::views::transform([&](const usize index) {
              return regions.find(index) == index
                       ? static_cast<Result>(regions.size_of(index)) * costs.at(index)
                       : 0;
          })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return price(input, fences);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return price(input, corners);
}

namespace tests {
inline constexpr auto input              = R"(RRRRIICCFF
RRRRIICCCF
VVRRRCCFFF
VVRCCCJFFF
VVVVCJJCFE
VVIVCCJJEE
VVIIICJJEE
MIIIIIJJEE
MIIISIJEEE
MMMISSJEEE
)";
inline constexpr auto expected_result_p1 = Result{1930};
inline constexpr auto expected_result_p2 = Result{1206};

inline constexpr auto puzzle_expected_p1 = Result{1421958};
inline constexpr auto puzzle_expected_p2 = Result{885394};
} // namespace tests

} // namespace aoc::y2024::day12
