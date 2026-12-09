#pragma once
#include <aoc/core.hpp>
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc/point.hpp>
#include <aoc2019/inputs/day15.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2019::day15 {

using Vector = Point<isize>;

// North, south, west, east: movement commands 1 to 4
inline constexpr auto directions = std::to_array<Vector>(
    {{.x = 0, .y = -1}, {.x = 0, .y = 1}, {.x = -1, .y = 0}, {.x = 1, .y = 0}}
);

// Wide enough for the whole section: the droid starts at its center
inline constexpr auto extent = isize{101};

// Map of the section: '#' walls, '.' open, 'D' droid start, 'O' oxygen system, '?' unknown
[[nodiscard]] constexpr auto explore(const std::string_view input) -> Grid {
    struct Droid {
        Intcode computer;
        Vector  position;
    };

    auto grid = Grid{.width = extent, .height = extent, .cells = std::string(extent * extent, '?')};
    auto queue                      = std::vector{Droid{
                             .computer = Intcode{parse_program(input)},
                             .position = {.x = extent / 2, .y = extent / 2}
    }};
    grid.at(queue.front().position) = 'D';
    auto head                       = usize{0};
    repeat_until([&] {
        const auto droid = queue.at(head++);
        std::ranges::for_each(
            std::views::iota(usize{0}, directions.size()),
            [&](const usize command) {
                const auto next = droid.position + directions.at(command);
                if (grid.at(next) != '?') { return; }
                auto moved = droid;
                moved.computer.push(static_cast<i64>(command + 1));
                moved.computer.run();
                constexpr auto tiles = std::string_view{"#.O"};
                grid.at(next)        = tiles.at(static_cast<usize>(moved.computer.output()));
                if (grid.at(next) != '#') {
                    moved.position = next;
                    queue.push_back(std::move(moved));
                }
            }
        );
        return head == queue.size();
    });
    return grid;
}

// Steps from the `from` cell to every cell
[[nodiscard]] constexpr auto distances(
    const Grid& grid,
    const char  from
) -> std::vector<i32> {
    const auto neighbors = [&](const usize index) {
        const auto point = grid.point_of(static_cast<isize>(index));
        return directions
             | std::views::transform([=](const Vector direction) { return point + direction; })
             | std::views::filter([&](const Vector next) {
                   return grid.contains(next) and std::string_view{".DO"}.contains(grid.at(next));
               })
             | std::views::transform([&](const Vector next) {
                   return (next.y * grid.width) + next.x;
               });
    };
    return bfs_distances(grid.cells.size(), neighbors, grid.cells.find(from));
}

[[nodiscard]] constexpr auto oxygen_distance(const Grid& grid) -> Result {
    return distances(grid, 'D').at(grid.cells.find('O'));
}

// Minutes for the oxygen to fill the section
[[nodiscard]] constexpr auto fill_minutes(const Grid& grid) -> Result {
    return std::ranges::max(distances(grid, 'O'));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return oxygen_distance(explore(input));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return fill_minutes(explore(input));
}

namespace tests {
inline constexpr auto map                = R"( ##   
#D.## 
#.#..#
#.O.# 
 ###  
)";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{222};
inline constexpr auto puzzle_expected_p2 = Result{394};
} // namespace tests

} // namespace aoc::y2019::day15
