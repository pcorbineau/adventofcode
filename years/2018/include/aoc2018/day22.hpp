#pragma once
#include <aoc/graph.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day22.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2018::day22 {

// Region types (rocky, wet, narrow) of a rectangle of the cave, row-major
struct Cave {
    usize           width;
    usize           height;
    usize           target; // index of the target region
    std::vector<u8> types;
};

// The rectangle spans `margin` regions beyond the target
[[nodiscard]] constexpr auto parse_input(
    const std::string_view input,
    const usize            margin
) -> Cave {
    const auto values = integers<usize>(input);
    const auto depth  = values.at(0);
    const auto [x, y] = std::tuple{values.at(1), values.at(2)};
    auto cave         = Cave{
                .width  = x + margin + 1,
                .height = y + margin + 1,
                .target = (y * (x + margin + 1)) + x,
                .types  = {},
    };
    auto erosion = std::vector<usize>(cave.width * cave.height);
    std::ranges::for_each(std::views::iota(usize{0}, erosion.size()), [&](const usize index) {
        const auto column         = index % cave.width;
        const auto row            = index / cave.width;
        const auto geologic_index = [&] -> usize {
            if (index == 0 or index == cave.target) { return 0; }
            // Puzzle constants, the MINSTD multipliers (as in 2017 day 15)
            if (row == 0) { return column * 16807; }
            if (column == 0) { return row * 48271; }
            return erosion.at(index - 1) * erosion.at(index - cave.width);
        }();
        erosion.at(index) = (geologic_index + depth) % 20183;
    });
    cave.types = erosion
               | std::views::transform([](const usize level) { return static_cast<u8>(level % 3); })
               | std::ranges::to<std::vector>();
    return cave;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto cave = parse_input(input, 0);
    return sum(cave.types | std::views::transform([](const u8 type) { return Result{type}; }));
}

// Fewest minutes to reach the target with the torch. Node = region * 3 + tool, tool 0 being
// neither, 1 the torch and 2 the climbing gear: a tool fits every region type but its own.
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    // Detour room past the target, found by trial
    const auto cave  = parse_input(input, 60);
    const auto edges = [&](const usize node, const auto& add) {
        const auto region = node / 3;
        const auto tool   = node % 3;
        const auto other  = 3 - tool - cave.types.at(region); // the other tool fitting the region
        add((region * 3) + other, 7);
        const auto column = region % cave.width;
        const auto moves  = std::array{
            column > 0 ? region - 1 : region,
            column + 1 < cave.width ? region + 1 : region,
            region >= cave.width ? region - cave.width : region,
            region + cave.width < cave.types.size() ? region + cave.width : region,
        };
        std::ranges::for_each(moves, [&](const usize next) {
            if (next != region and cave.types.at(next) != tool) { add((next * 3) + tool, 1); }
        });
    };
    const auto target = (cave.target * 3) + 1;
    return dijkstra_costs(cave.types.size() * 3, edges, {1}).at(target);
}

namespace tests {
inline constexpr auto input              = "depth: 510\ntarget: 10,10\n";
inline constexpr auto expected_result_p1 = Result{114};
inline constexpr auto expected_result_p2 = Result{45};

inline constexpr auto puzzle_expected_p1 = Result{5400};
inline constexpr auto puzzle_expected_p2 = Result{1048};
} // namespace tests

} // namespace aoc::y2018::day22
