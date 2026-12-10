#pragma once
#include <aoc/grid.hpp>
#include <aoc/ranges.hpp>
#include <aoc2020/inputs/day03.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2020::day03 {

[[nodiscard]] constexpr auto trees_on_slope(
    const Grid&        map,
    const Point<isize> slope
) -> Result {
    return static_cast<Result>(std::ranges::count_if(
        std::views::iota(isize{0}, (map.height + slope.y - 1) / slope.y),
        [&](const isize step) {
            return map.at({.x = (step * slope.x) % map.width, .y = step * slope.y}) == '#';
        }
    ));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return trees_on_slope(parse_grid(input), {.x = 3, .y = 1});
}

// clang-format off
inline constexpr auto slopes = std::to_array<Point<isize>>({
    {.x = 1, .y = 1}, {.x = 3, .y = 1}, {.x = 5, .y = 1}, {.x = 7, .y = 1}, {.x = 1, .y = 2},
});
// clang-format on

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto map = parse_grid(input);
    return product(slopes | std::views::transform([&](const Point<isize> slope) {
                       return trees_on_slope(map, slope);
                   }));
}

namespace tests {
inline constexpr auto input              = R"(..##.......
#...#...#..
.#....#..#.
..#.#...#.#
.#...##..#.
..#.##.....
.#.#.#....#
.#........#
#.##...#...
#...##....#
.#..#...#.#
)";
inline constexpr auto expected_result_p1 = Result{7};
inline constexpr auto expected_result_p2 = Result{336};

inline constexpr auto puzzle_expected_p1 = Result{234};
inline constexpr auto puzzle_expected_p2 = Result{5813773056};
} // namespace tests

} // namespace aoc::y2020::day03
