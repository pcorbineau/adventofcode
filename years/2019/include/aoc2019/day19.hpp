#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc2019/inputs/day19.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2019::day19 {

// Whether the drone program reports a pull at (x, y)
[[nodiscard]] constexpr auto drone(const std::string_view input) {
    return [program = parse_program(input)](const Result x, const Result y) {
        auto computer = Intcode{program};
        computer.push(x);
        computer.push(y);
        computer.run();
        return computer.output() == 1;
    };
}

// Beam drawn as a map, '#' where pulled
[[nodiscard]] constexpr auto scan(const Grid& grid) {
    return [&grid](const Result x, const Result y) {
        return grid.contains({.x = x, .y = y}) and grid.at({.x = x, .y = y}) == '#';
    };
}

template <typename Beam>
[[nodiscard]] constexpr auto affected(
    const Beam&  beam,
    const Result size
) -> Result {
    return sum(std::views::iota(Result{0}, size) | std::views::transform([&](const Result y) {
                   return static_cast<Result>(std::ranges::count_if(
                       std::views::iota(Result{0}, size),
                       [&](const Result x) { return beam(x, y); }
                   ));
               }));
}

// 10000 * x + y of the closest square of `size` fully in the beam
template <typename Beam>
[[nodiscard]] constexpr auto closest_square(
    const Beam&  beam,
    const Result size
) -> Result {
    // Follows the left edge of the beam as the square's bottom-left corner
    auto x = Result{0};
    auto y = size - 1;
    repeat_until([&] {
        ++y;
        const auto columns = std::views::iota(x, x + (10 * y));
        const auto left
            = std::ranges::find_if(columns, [&](const Result column) { return beam(column, y); });
        if (left == columns.end()) { return false; }
        x = *left;
        return beam(x + size - 1, y - size + 1);
    });
    return (10'000 * x) + y - size + 1;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return affected(drone(input), 50);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return closest_square(drone(input), 100);
}

namespace tests {
inline constexpr auto map                = R"(#.........
.#........
..##......
...###....
....###...
.....####.
......####
......####
.......###
........##
)";
inline constexpr auto size_p1            = Result{10};
inline constexpr auto size_p2            = Result{3};
inline constexpr auto expected_result_p1 = Result{27};
inline constexpr auto expected_result_p2 = Result{60005};

inline constexpr auto puzzle_expected_p1 = Result{129};
inline constexpr auto puzzle_expected_p2 = Result{14040699};
} // namespace tests

} // namespace aoc::y2019::day19
