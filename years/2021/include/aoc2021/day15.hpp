#pragma once
#include <aoc/core.hpp>
#include <aoc/grid.hpp>
#include <aoc/shortest_path.hpp>
#include <aoc2021/inputs/day15.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2021::day15 {

// clang-format off
inline constexpr auto orthogonal = std::to_array<Point<isize>>({
    {.x = 0, .y = -1}, {.x = -1, .y = 0}, {.x = 1, .y = 0}, {.x = 0, .y = 1},
});
// clang-format on

// The cave is the map repeated `tiles` times each way, risks increasing by tile distance
[[nodiscard]] constexpr auto lowest_risk(
    const std::string_view input,
    const isize            tiles
) -> Result {
    const auto grid   = parse_grid(input);
    const auto width  = grid.width * tiles;
    const auto height = grid.height * tiles;
    const auto risk   = [&](const Point<isize> point) {
        const auto base = grid.at({.x = point.x % grid.width, .y = point.y % grid.height}) - '1';
        return static_cast<usize>(
            ((base + (point.x / grid.width) + (point.y / grid.height)) % 9) + 1
        );
    };
    const auto edges = [&](const usize node, const auto& relax) {
        const auto point = Point<isize>{
            .x = static_cast<isize>(node) % width,
            .y = static_cast<isize>(node) / width,
        };
        std::ranges::for_each(orthogonal, [&](const Point<isize> offset) {
            const auto next = point + offset;
            if (next.x >= 0 and next.y >= 0 and next.x < width and next.y < height) {
                relax(static_cast<usize>((next.y * width) + next.x), risk(next));
            }
        });
    };
    return bucket_shortest_distance(
        static_cast<usize>(width * height),
        edges,
        Endpoints{.source = 0, .target = static_cast<usize>((width * height) - 1)},
        9
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return lowest_risk(input, 1);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return lowest_risk(input, 5);
}

namespace tests {
inline constexpr auto input              = R"(1163751742
1381373672
2136511328
3694931569
7463417111
1319128137
1359912421
3125421639
1293138521
2311944581
)";
inline constexpr auto expected_result_p1 = Result{40};
inline constexpr auto expected_result_p2 = Result{315};

inline constexpr auto puzzle_expected_p1 = Result{361};
inline constexpr auto puzzle_expected_p2 = Result{2838};
} // namespace tests

} // namespace aoc::y2021::day15
