#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc2023/inputs/day10.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day10 {

using Direction = Point<isize>;

inline constexpr auto north = Direction{.x = 0, .y = -1};
inline constexpr auto south = Direction{.x = 0, .y = 1};
inline constexpr auto east  = Direction{.x = 1, .y = 0};
inline constexpr auto west  = Direction{.x = -1, .y = 0};

[[nodiscard]] constexpr auto connections(const char pipe) -> std::array<
    Direction,
    2> {
    switch (pipe) {
    case '|': return {north, south};
    case '-': return {east, west};
    case 'L': return {north, east};
    case 'J': return {north, west};
    case '7': return {south, west};
    case 'F': return {south, east};
    default:  return {};
    }
}

[[nodiscard]] constexpr auto opposite(const Direction direction) noexcept -> Direction {
    return {.x = -direction.x, .y = -direction.y};
}

// Tiles of the loop, starting at S
[[nodiscard]] constexpr auto find_loop(const Grid& grid) -> std::vector<Point<isize>> {
    const auto start      = grid.point_of(static_cast<isize>(grid.cells.find('S')));
    const auto directions = std::array{north, south, east, west};
    auto       heading    = *std::ranges::find_if(directions, [&](const Direction direction) {
        const auto next = start + direction;
        return grid.contains(next)
           and std::ranges::contains(connections(grid.at(next)), opposite(direction));
    });
    auto       loop       = std::vector{start};
    repeat_until([&] {
        const auto tile = loop.back() + heading;
        if (tile == start) { return true; }
        loop.push_back(tile);
        const auto [first, second] = connections(grid.at(tile));
        heading                    = first == opposite(heading) ? second : first;
        return false;
    });
    return loop;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ssize(find_loop(parse_grid(input))) / 2;
}

// Shoelace formula for the area, then Pick's theorem for the interior points
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto loop = find_loop(parse_grid(input));
    loop.push_back(loop.front());
    const auto twice_area = sum(
        loop | std::views::pairwise_transform([](const Point<isize> lhs, const Point<isize> rhs) {
            return (lhs.x * rhs.y) - (rhs.x * lhs.y);
        })
    );
    const auto boundary = std::ssize(loop) - 1;
    return (((twice_area < 0 ? -twice_area : twice_area) - boundary) / 2) + 1;
}

namespace tests {
inline constexpr auto input                      = R"(-L|F7
7S-7|
L|7||
-L-J|
L|-JF
)";
inline constexpr auto input_complex              = R"(7-F7-
.FJ|7
SJLL7
|F--J
LJ.LJ
)";
inline constexpr auto input_p2                   = R"(...........
.S-------7.
.|F-----7|.
.||.....||.
.||.....||.
.|L-7.F-J|.
.|..|.|..|.
.L--J.L--J.
...........
)";
inline constexpr auto input_p2_larger            = R"(.F----7F7F7F7F-7....
.|F--7||||||||FJ....
.||.FJ||||||||L7....
FJL7L7LJLJ||LJ.L-7..
L--J.L7...LJS7F-7L7.
....F-J..F7FJ|L7L7L7
....L7.F7||L7|.L7L7|
.....|FJLJ|FJ|F7|.LJ
....FJL-7.||.||||...
....L---J.LJ.LJLJ...
)";
inline constexpr auto expected_result_p1         = Result{4};
inline constexpr auto expected_result_p1_complex = Result{8};
inline constexpr auto expected_result_p2         = Result{4};
inline constexpr auto expected_result_p2_larger  = Result{8};

inline constexpr auto puzzle_expected_p1 = Result{6942};
inline constexpr auto puzzle_expected_p2 = Result{297};
} // namespace tests

} // namespace aoc::y2023::day10
