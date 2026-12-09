#pragma once
#include <aoc/core.hpp>
#include <aoc/point.hpp>
#include <aoc2023/inputs/day18.hpp>

#include <algorithm>
#include <charconv>
#include <memory>
#include <ranges>
#include <string_view>

namespace aoc::y2023::day18 {

struct Dig {
    char   direction; // R, D, L or U
    Result length;
};

[[nodiscard]] constexpr auto plain_plan(const std::string_view line) -> Dig {
    return {.direction = line.front(), .length = parse_integer<Result>(line.substr(2))};
}

[[nodiscard]] constexpr auto hex_plan(const std::string_view line) -> Dig {
    const auto hex    = line.substr(line.find('#') + 1, 6);
    auto       length = Result{};
    std::from_chars(
        std::to_address(hex.begin()),
        std::to_address(std::next(hex.begin(), 5)),
        length,
        16
    );
    return {
        .direction = std::string_view{"RDLU"}.at(static_cast<usize>(hex.back() - '0')),
        .length    = length,
    };
}

// Shoelace formula for the area, then Pick's theorem for the interior points
[[nodiscard]] constexpr auto lagoon(
    const std::string_view input,
    auto                   plan
) -> Result {
    auto corner     = Point<Result>{.x = 0, .y = 0};
    auto twice_area = Result{0};
    auto boundary   = Result{0};
    std::ranges::for_each(lines(input) | std::views::transform(plan), [&](const Dig dig) {
        const auto next = [&] -> Point<Result> {
            switch (dig.direction) {
            case 'R': return {.x = corner.x + dig.length, .y = corner.y};
            case 'L': return {.x = corner.x - dig.length, .y = corner.y};
            case 'D': return {.x = corner.x, .y = corner.y + dig.length};
            default:  return {.x = corner.x, .y = corner.y - dig.length};
            }
        }();
        twice_area += (corner.x * next.y) - (next.x * corner.y);
        boundary   += dig.length;
        corner      = next;
    });
    const auto area = (twice_area < 0 ? -twice_area : twice_area) / 2;
    return area + (boundary / 2) + 1;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return lagoon(input, plain_plan);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return lagoon(input, hex_plan);
}

namespace tests {
inline constexpr auto input              = R"(R 6 (#70c710)
D 5 (#0dc571)
L 2 (#5713f0)
D 2 (#d2c081)
R 2 (#59c680)
D 2 (#411b91)
L 5 (#8ceee2)
U 2 (#caa173)
L 1 (#1b58a2)
U 2 (#caa171)
R 2 (#7807d2)
U 3 (#a77fa3)
L 2 (#015232)
U 2 (#7a21e3)
)";
inline constexpr auto expected_result_p1 = Result{62};
inline constexpr auto expected_result_p2 = Result{952408144115};

inline constexpr auto puzzle_expected_p1 = Result{95356};
inline constexpr auto puzzle_expected_p2 = Result{92291468914147};
} // namespace tests

} // namespace aoc::y2023::day18
