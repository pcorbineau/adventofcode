#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc2023/inputs/day16.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day16 {

using Direction = Point<isize>;

struct Beam {
    Point<isize> position;
    Direction    direction;
};

// Directions leaving a tile entered with `direction`
[[nodiscard]] constexpr auto outgoing(
    const char      tile,
    const Direction direction
) -> std::vector<Direction> {
    switch (tile) {
    case '/':  return {{.x = -direction.y, .y = -direction.x}};
    case '\\': return {{.x = direction.y, .y = direction.x}};
    case '|':
        if (direction.x != 0) { return {{.x = 0, .y = -1}, {.x = 0, .y = 1}}; }
        return {direction};
    case '-':
        if (direction.y != 0) { return {{.x = -1, .y = 0}, {.x = 1, .y = 0}}; }
        return {direction};
    default: return {direction};
    }
}

[[nodiscard]] constexpr auto direction_index(const Direction direction) noexcept -> usize {
    if (direction.x != 0) { return direction.x > 0 ? 0 : 1; }
    return direction.y > 0 ? 2 : 3;
}

[[nodiscard]] constexpr auto energized(
    const Grid& grid,
    const Beam& start
) -> Result {
    const auto cells = static_cast<usize>(grid.width * grid.height);
    auto       seen  = std::vector<u8>(cells, 0);
    auto       beams = std::vector{start};
    repeat_until([&] {
        const auto beam = beams.back();
        beams.pop_back();
        if (grid.contains(beam.position)) {
            const auto cell = static_cast<usize>((beam.position.y * grid.width) + beam.position.x);
            const auto bit  = static_cast<u8>(1U << direction_index(beam.direction));
            if ((seen.at(cell) & bit) == 0) {
                seen.at(cell) |= bit;
                std::ranges::for_each(
                    outgoing(grid.at(beam.position), beam.direction),
                    [&](const Direction next) {
                        beams.push_back({.position = beam.position + next, .direction = next});
                    }
                );
            }
        }
        return beams.empty();
    });
    return std::ranges::count_if(seen, [](const u8 directions) { return directions != 0; });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return energized(
        parse_grid(input),
        {.position = {.x = 0, .y = 0}, .direction = {.x = 1, .y = 0}}
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto grid = parse_grid(input);
    const auto rows = std::views::iota(isize{0}, grid.height);
    const auto cols = std::views::iota(isize{0}, grid.width);
    const auto best = [&](auto starts) {
        return std::ranges::max(starts | std::views::transform([&](const Beam& beam) {
                                    return energized(grid, beam);
                                }));
    };
    return std::max({
        best(rows | std::views::transform([](const isize y) {
                 return Beam{.position = {.x = 0, .y = y}, .direction = {.x = 1, .y = 0}};
             })),
        best(rows | std::views::transform([&](const isize y) {
                 return Beam{
                     .position  = {.x = grid.width - 1, .y = y},
                     .direction = {.x = -1, .y = 0},
                 };
             })),
        best(cols | std::views::transform([](const isize x) {
                 return Beam{.position = {.x = x, .y = 0}, .direction = {.x = 0, .y = 1}};
             })),
        best(cols | std::views::transform([&](const isize x) {
                 return Beam{
                     .position  = {.x = x, .y = grid.height - 1},
                     .direction = {.x = 0, .y = -1},
                 };
             })),
    });
}

namespace tests {
inline constexpr auto input              = R"(.|...\....
|.-.\.....
.....|-...
........|.
..........
.........\
..../.\\..
.-.-/..|..
.|....-|.\
..//.|....
)";
inline constexpr auto expected_result_p1 = Result{46};
inline constexpr auto expected_result_p2 = Result{51};

inline constexpr auto puzzle_expected_p1 = Result{7046};
inline constexpr auto puzzle_expected_p2 = Result{7313};
} // namespace tests

} // namespace aoc::y2023::day16
