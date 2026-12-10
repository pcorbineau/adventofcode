#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc/u64_map.hpp>
#include <aoc2019/inputs/day24.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019::day24 {

using Bugs = u32; // bit 5 * row + column

inline constexpr auto side   = 5;
inline constexpr auto cells  = 25;
inline constexpr auto center = 12;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Bugs {
    const auto grid = lines(input) | std::views::join | std::ranges::to<std::vector>();
    return std::ranges::fold_left(
        std::views::iota(0, cells),
        Bugs{0},
        [&](const Bugs bugs, const int cell) {
            return grid.at(static_cast<usize>(cell)) == '#'
                     ? bugs | (Bugs{1} << static_cast<unsigned>(cell))
                     : bugs;
        }
    );
}

[[nodiscard]] constexpr auto
bit(const int row,
    const int column) noexcept -> Bugs {
    return Bugs{1} << static_cast<unsigned>((row * side) + column);
}

// Neighbours of each cell: on its level, on the level around and on the level inside
struct Neighbours {
    std::array<Bugs, cells> same;
    std::array<Bugs, cells> outer;
    std::array<Bugs, cells> inner;
};

[[nodiscard]] constexpr auto neighbours() -> Neighbours {
    constexpr auto moves = std::to_array<std::pair<int, int>>({{-1, 0}, {1, 0}, {0, -1}, {0, 1}});
    auto           table = Neighbours{};
    std::ranges::for_each(std::views::iota(0, cells), [&](const int cell) {
        const auto row    = cell / side;
        const auto column = cell % side;
        std::ranges::for_each(moves, [&](const std::pair<int, int> move) {
            const auto [dr, dc] = move;
            const auto next_row = row + dr;
            const auto next_col = column + dc;
            const auto index    = static_cast<usize>(cell);
            if (next_row < 0 or next_row >= side or next_col < 0 or next_col >= side) {
                table.outer.at(index) |= bit(2 + dr, 2 + dc);
            } else if ((next_row * side) + next_col == center) {
                // Also a plain neighbour: never alive in recursive mode
                table.same.at(index) |= bit(next_row, next_col);
                std::ranges::for_each(std::views::iota(0, side), [&](const int edge) {
                    table.inner.at(index) |= dr != 0 ? bit(dr > 0 ? 0 : side - 1, edge)
                                                     : bit(edge, dc > 0 ? 0 : side - 1);
                });
            } else {
                table.same.at(index) |= bit(next_row, next_col);
            }
        });
    });
    return table;
}

// Bugs of a level after a minute, from its neighbour levels
[[nodiscard]] constexpr auto evolve(
    const Neighbours& table,
    const Bugs        bugs,
    const Bugs        outer,
    const Bugs        inner,
    const bool        recursive
) -> Bugs {
    return std::ranges::fold_left(
        std::views::iota(0, cells),
        Bugs{0},
        [&](const Bugs next, const int cell) {
            const auto index = static_cast<usize>(cell);
            if (recursive and cell == center) { return next; }
            const auto count = std::popcount(bugs & table.same.at(index))
                             + std::popcount(outer & table.outer.at(index))
                             + std::popcount(inner & table.inner.at(index));
            const auto alive = (bugs & (Bugs{1} << static_cast<unsigned>(cell))) != 0;
            return count == 1 or (not alive and count == 2)
                     ? next | (Bugs{1} << static_cast<unsigned>(cell))
                     : next;
        }
    );
}

// Biodiversity of the first layout appearing twice
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto table = neighbours();
    auto       seen  = U64Map<bool>{};
    auto       bugs  = parse_input(input);
    repeat_until([&] {
        if (seen.find(bugs)) { return true; }
        seen.set(bugs, true);
        bugs = evolve(table, bugs, 0, 0, false);
        return false;
    });
    return bugs;
}

// Bugs on every level after `minutes`, level 0 starting with the input
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const int              minutes = 200
) -> Result {
    const auto table = neighbours();
    const auto levels
        = static_cast<usize>(minutes) + 3; // grows by one level each way every two minutes
    auto grid           = std::vector<Bugs>(levels);
    grid.at(levels / 2) = parse_input(input);
    std::ranges::for_each(std::views::iota(0, minutes), [&](const int) {
        grid = std::views::iota(usize{0}, levels)
             | std::views::transform([&](const usize level) {
                   if (level == 0 or level + 1 == levels) { return Bugs{0}; }
                   return evolve(
                       table,
                       grid.at(level),
                       grid.at(level - 1),
                       grid.at(level + 1),
                       true
                   );
               })
             | std::ranges::to<std::vector>();
    });
    return sum(grid | std::views::transform([](const Bugs bugs) { return std::popcount(bugs); }));
}

namespace tests {
inline constexpr auto input              = R"(....#
#..#.
#..##
..#..
#....
)";
inline constexpr auto minutes            = 10;
inline constexpr auto expected_result_p1 = Result{2129920};
inline constexpr auto expected_result_p2 = Result{99};

inline constexpr auto puzzle_expected_p1 = Result{12129040};
inline constexpr auto puzzle_expected_p2 = Result{2109};
} // namespace tests

} // namespace aoc::y2019::day24
