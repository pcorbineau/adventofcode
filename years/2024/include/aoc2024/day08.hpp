#pragma once
#include <aoc/core.hpp>
#include <aoc/grid.hpp>
#include <aoc2024/inputs/day08.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day08 {

// Calls `mark` on every antinode of each ordered pair of same-frequency antennas
template <typename F>
constexpr auto for_each_pair(
    const Grid& grid,
    F           mark
) -> void {
    const auto antennas
        = grid.points()
        | std::views::filter([&](const Point<isize> p) { return grid.at(p) != '.'; })
        | std::ranges::to<std::vector>();
    std::ranges::for_each(std::views::cartesian_product(antennas, antennas), [&](const auto& pair) {
        const auto [a, b] = pair;
        if (a != b and grid.at(a) == grid.at(b)) { mark(a, b); }
    });
}

[[nodiscard]] constexpr auto count_marked(const std::vector<bool>& marked) -> Result {
    return static_cast<Result>(std::ranges::count(marked, true));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto grid   = parse_grid(input);
    auto       marked = std::vector<bool>(grid.cells.size());
    for_each_pair(grid, [&](const Point<isize> a, const Point<isize> b) {
        const auto node = b + (b - a);
        if (grid.contains(node)) {
            marked.at(static_cast<usize>((node.y * grid.width) + node.x)) = true;
        }
    });
    return count_marked(marked);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto grid   = parse_grid(input);
    auto       marked = std::vector<bool>(grid.cells.size());
    for_each_pair(grid, [&](const Point<isize> a, const Point<isize> b) {
        const auto delta   = b - a;
        const auto divisor = std::gcd(delta.x, delta.y);
        const auto step    = Point<isize>{.x = delta.x / divisor, .y = delta.y / divisor};
        auto       node    = b;
        repeat_until([&] {
            if (not grid.contains(node)) { return true; }
            marked.at(static_cast<usize>((node.y * grid.width) + node.x)) = true;
            node                                                          = node + step;
            return false;
        });
    });
    return count_marked(marked);
}

namespace tests {
inline constexpr auto input              = R"(............
........0...
.....0......
.......0....
....0.......
......A.....
............
............
........A...
.........A..
............
............
)";
inline constexpr auto expected_result_p1 = Result{14};
inline constexpr auto expected_result_p2 = Result{34};

inline constexpr auto puzzle_expected_p1 = Result{413};
inline constexpr auto puzzle_expected_p2 = Result{1417};
} // namespace tests

} // namespace aoc::y2024::day08
