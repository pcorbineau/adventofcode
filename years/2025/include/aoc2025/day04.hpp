#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc2025/inputs/day04.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2025::day04 {

inline constexpr char roll  = '@';
inline constexpr char empty = '.';

[[nodiscard]] constexpr auto is_accessible(
    const Grid&        grid,
    const Point<isize> point
) -> bool {
    return grid.at(point) == roll
       and std::ranges::count_if(neighbours, [&](const Point<isize> offset) {
               const auto next = point + offset;
               return grid.contains(next) and grid.at(next) == roll;
           }) < 4;
}

[[nodiscard]] constexpr auto accessible_rolls(const Grid& grid) -> std::vector<Point<isize>> {
    return grid.points()
         | std::views::filter([&](const Point<isize> point) { return is_accessible(grid, point); })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ssize(accessible_rolls(parse_grid(input)));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto   grid    = parse_grid(input);
    Result removed = 0;
    repeat_until([&] {
        const auto rolls = accessible_rolls(grid);
        std::ranges::for_each(rolls, [&](const Point<isize> point) { grid.at(point) = empty; });
        removed += std::ssize(rolls);
        return rolls.empty();
    });
    return removed;
}

namespace tests {
inline constexpr auto input              = R"(..@@.@@@@.
@@@.@@@.@.
@@@@@.@.@@
@.@@@@..@.
@@.@@@@.@@
.@@@@@@@.@
.@.@.@.@@@
@.@@@.@@@@
.@@@@@@@@.
@.@.@@@.@.
)";
inline constexpr auto expected_result_p1 = Result{13};
inline constexpr auto expected_result_p2 = Result{43};

inline constexpr auto puzzle_expected_p1 = Result{1437};
inline constexpr auto puzzle_expected_p2 = Result{8765};
} // namespace tests

} // namespace aoc::y2025::day04
