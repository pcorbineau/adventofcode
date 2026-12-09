#pragma once
#include <aoc/core.hpp>
#include <aoc/point.hpp>
#include <aoc2022/inputs/day09.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day09 {

[[nodiscard]] constexpr auto direction_of(const char letter) noexcept -> Point<isize> {
    switch (letter) {
    case 'U': return {.x = 0, .y = -1};
    case 'D': return {.x = 0, .y = 1};
    case 'L': return {.x = -1, .y = 0};
    default:  return {.x = 1, .y = 0};
    }
}

[[nodiscard]] constexpr auto sign(const isize value) noexcept -> isize {
    return static_cast<isize>(value > 0) - static_cast<isize>(value < 0);
}

[[nodiscard]] constexpr auto tail_positions(
    const std::string_view input,
    const usize            knots
) -> Result {
    auto       rope    = std::vector<Point<isize>>(knots, Point<isize>{.x = 0, .y = 0});
    auto       visited = std::vector<Point<isize>>{rope.back()};
    const auto follow  = [&](const usize knot) {
        const auto gap = rope.at(knot - 1) - rope.at(knot);
        if (gap.x * gap.x > 1 or gap.y * gap.y > 1) {
            rope.at(knot) = rope.at(knot) + Point<isize>{.x = sign(gap.x), .y = sign(gap.y)};
        }
    };
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        const auto direction = direction_of(line.front());
        std::ranges::for_each(
            std::views::iota(0, parse_integer<i32>(line.substr(2))),
            [&](const i32) {
                rope.front() = rope.front() + direction;
                std::ranges::for_each(std::views::iota(usize{1}, knots), follow);
                visited.push_back(rope.back());
            }
        );
    });
    std::ranges::sort(visited);
    return std::ranges::distance(visited.begin(), std::ranges::unique(visited).begin());
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return tail_positions(input, 2);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return tail_positions(input, 10);
}

namespace tests {
inline constexpr auto input              = R"(R 4
U 4
L 3
D 1
R 4
D 1
L 5
R 2
)";
inline constexpr auto expected_result_p1 = Result{13};
inline constexpr auto expected_result_p2 = Result{1};

inline constexpr auto puzzle_expected_p1 = Result{6030};
inline constexpr auto puzzle_expected_p2 = Result{2545};
} // namespace tests

} // namespace aoc::y2022::day09
