#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc2023/inputs/day14.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2023::day14 {

constexpr auto tilt_north(Grid& grid) -> void {
    std::ranges::for_each(std::views::iota(isize{0}, grid.width), [&](const isize x) {
        auto free = isize{0};
        std::ranges::for_each(std::views::iota(isize{0}, grid.height), [&](const isize y) {
            const auto cell = grid.at({.x = x, .y = y});
            if (cell == '#') { free = y + 1; }
            if (cell != 'O') { return; }
            grid.at({.x = x, .y = y})    = '.';
            grid.at({.x = x, .y = free}) = 'O';
            ++free;
        });
    });
}

[[nodiscard]] constexpr auto rotated_clockwise(const Grid& grid) -> Grid {
    return {
        .width  = grid.height,
        .height = grid.width,
        .cells  = std::views::iota(isize{0}, grid.width * grid.height)
               | std::views::transform([&](const isize index) {
                     return grid.at(
                         {.x = index / grid.height, .y = grid.height - 1 - (index % grid.height)}
                     );
                 })
               | std::ranges::to<std::string>(),
    };
}

// Tilts north, west, south then east
[[nodiscard]] constexpr auto spin_cycle(Grid grid) -> Grid {
    std::ranges::for_each(std::views::iota(0, 4), [&](const int) {
        tilt_north(grid);
        grid = rotated_clockwise(grid);
    });
    return grid;
}

[[nodiscard]] constexpr auto north_load(const Grid& grid) -> Result {
    return sum(
        grid.points()
        | std::views::filter([&](const Point<isize> p) { return grid.at(p) == 'O'; })
        | std::views::transform([&](const Point<isize> p) { return grid.height - p.y; })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto grid = parse_grid(input);
    tilt_north(grid);
    return north_load(grid);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto cycles  = isize{1'000'000'000};
    auto           history = std::vector{parse_grid(input)};
    auto           seen    = history.end();
    repeat_until([&] {
        auto next = spin_cycle(history.back());
        seen      = std::ranges::find(history, next.cells, &Grid::cells);
        if (seen == history.end()) {
            history.push_back(std::move(next));
            return false;
        }
        return true;
    });
    const auto start  = std::ranges::distance(history.begin(), seen);
    const auto period = std::ssize(history) - start;
    return north_load(history.at(static_cast<usize>(start + ((cycles - start) % period))));
}

namespace tests {
inline constexpr auto input              = R"(O....#....
O.OO#....#
.....##...
OO.#O....O
.O.....O#.
O.#..O.#.#
..O..#O..O
.......O..
#....###..
#OO..#....
)";
inline constexpr auto expected_result_p1 = Result{136};
inline constexpr auto expected_result_p2 = Result{64};

inline constexpr auto puzzle_expected_p1 = Result{106517};
inline constexpr auto puzzle_expected_p2 = Result{79723};
} // namespace tests

} // namespace aoc::y2023::day14
