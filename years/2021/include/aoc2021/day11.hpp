#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc2021/inputs/day11.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day11 {

// Advances one step, returns the number of flashes
[[nodiscard]] constexpr auto step(Grid& grid) -> Result {
    constexpr auto charged = static_cast<char>('9' + 1);
    std::ranges::for_each(grid.cells, [](char& energy) { ++energy; });
    // Each octopus enters the stack once, when its energy first exceeds 9
    auto flashing
        = grid.points()
        | std::views::filter([&](const Point<isize> point) { return grid.at(point) == charged; })
        | std::ranges::to<std::vector>();
    repeat_until([&] {
        if (flashing.empty()) { return true; }
        const auto point = flashing.back();
        flashing.pop_back();
        std::ranges::for_each(neighbours, [&](const Point<isize> offset) {
            const auto next = point + offset;
            if (grid.contains(next) and ++grid.at(next) == charged) { flashing.push_back(next); }
        });
        return false;
    });
    return std::ranges::count_if(grid.cells, [](char& energy) {
        const auto flashed = energy >= charged;
        if (flashed) { energy = '0'; }
        return flashed;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto grid = parse_grid(input);
    return sum(std::views::iota(0, 100) | std::views::transform([&](const i32) {
                   return step(grid);
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto grid  = parse_grid(input);
    auto steps = Result{0};
    repeat_until([&] {
        ++steps;
        return step(grid) == std::ssize(grid.cells);
    });
    return steps;
}

namespace tests {
inline constexpr auto input              = R"(5483143223
2745854711
5264556173
6141336146
6357385478
4167524645
2176841721
6882881134
4846848554
5283751526
)";
inline constexpr auto expected_result_p1 = Result{1656};
inline constexpr auto expected_result_p2 = Result{195};

inline constexpr auto puzzle_expected_p1 = Result{1697};
inline constexpr auto puzzle_expected_p2 = Result{344};
} // namespace tests

} // namespace aoc::y2021::day11
