#pragma once
#include <aoc/grid.hpp>
#include <aoc/ranges.hpp>
#include <aoc2022/inputs/day08.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2022::day08 {

inline constexpr auto directions = std::to_array<Point<isize>>({
    {.x = 1, .y = 0},
    {.x = -1, .y = 0},
    {.x = 0, .y = 1},
    {.x = 0, .y = -1},
});

// Heights met walking from `tree` toward `direction`, nearest first
[[nodiscard]] constexpr auto line_of_sight(
    const Grid&        grid,
    const Point<isize> tree,
    const Point<isize> direction
) {
    return std::views::iota(isize{1}, grid.width + grid.height)
         | std::views::transform([=](const isize step) {
               return Point<isize>{
                   .x = tree.x + (step * direction.x),
                   .y = tree.y + (step * direction.y),
               };
           })
         | std::views::take_while([&grid](const Point<isize> point) {
               return grid.contains(point);
           })
         | std::views::transform([&grid](const Point<isize> point) { return grid.at(point); });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto grid = parse_grid(input);
    return static_cast<Result>(std::ranges::count_if(grid.points(), [&](const Point<isize> tree) {
        return std::ranges::any_of(directions, [&](const Point<isize> direction) {
            return std::ranges::all_of(
                line_of_sight(grid, tree, direction),
                [&](const char height) { return height < grid.at(tree); }
            );
        });
    }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto grid = parse_grid(input);
    return std::ranges::max(
        grid.points() | std::views::transform([&](const Point<isize> tree) {
            return product(
                directions | std::views::transform([&](const Point<isize> direction) {
                    auto       sight   = line_of_sight(grid, tree, direction);
                    const auto blocker = std::ranges::find_if(sight, [&](const char height) {
                        return height >= grid.at(tree);
                    });
                    return static_cast<Result>(std::ranges::distance(sight.begin(), blocker))
                         + (blocker == sight.end() ? 0 : 1);
                })
            );
        })
    );
}

namespace tests {
inline constexpr auto input              = R"(30373
25512
65332
33549
35390
)";
inline constexpr auto expected_result_p1 = Result{21};
inline constexpr auto expected_result_p2 = Result{8};

inline constexpr auto puzzle_expected_p1 = Result{1814};
inline constexpr auto puzzle_expected_p2 = Result{330786};
} // namespace tests

} // namespace aoc::y2022::day08
