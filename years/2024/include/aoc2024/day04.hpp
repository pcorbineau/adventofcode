#pragma once
#include <aoc/grid.hpp>
#include <aoc/ranges.hpp>
#include <aoc2024/inputs/day04.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2024::day04 {

[[nodiscard]] constexpr auto char_at(
    const Grid&        grid,
    const Point<isize> point
) -> char {
    return grid.contains(point) ? grid.at(point) : '.';
}

// `word` read from `start` towards `direction`
[[nodiscard]] constexpr auto matches(
    const Grid&            grid,
    const Point<isize>     start,
    const Point<isize>     direction,
    const std::string_view word
) -> bool {
    return std::ranges::all_of(std::views::enumerate(word), [&](const auto& entry) {
        const auto [index, letter] = entry;
        return char_at(
                   grid,
                   {.x = start.x + (direction.x * index), .y = start.y + (direction.y * index)}
               )
            == letter;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto grid = parse_grid(input);
    return sum(grid.points() | std::views::transform([&](const Point<isize> point) {
                   return std::ranges::count_if(neighbours, [&](const Point<isize> direction) {
                       return matches(grid, point, direction, "XMAS");
                   });
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto grid   = parse_grid(input);
    const auto is_mas = [&](const Point<isize> first, const Point<isize> second) {
        const auto a = char_at(grid, first);
        const auto b = char_at(grid, second);
        return (a == 'M' and b == 'S') or (a == 'S' and b == 'M');
    };
    return static_cast<Result>(std::ranges::count_if(grid.points(), [&](const Point<isize> p) {
        return grid.at(p) == 'A'
           and is_mas({.x = p.x - 1, .y = p.y - 1}, {.x = p.x + 1, .y = p.y + 1})
           and is_mas({.x = p.x + 1, .y = p.y - 1}, {.x = p.x - 1, .y = p.y + 1});
    }));
}

namespace tests {
inline constexpr auto input              = R"(MMMSXXMASM
MSAMXMSMSA
AMXSXMAAMM
MSAMASMSMX
XMASAMXAMM
XXAMMXXAMA
SMSMSASXSS
SAXAMASAAA
MAMMMXMMMM
MXMXAXMASX
)";
inline constexpr auto expected_result_p1 = Result{18};
inline constexpr auto expected_result_p2 = Result{9};

inline constexpr auto puzzle_expected_p1 = Result{2569};
inline constexpr auto puzzle_expected_p2 = Result{1998};
} // namespace tests

} // namespace aoc::y2024::day04
