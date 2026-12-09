#pragma once
#include <aoc/core.hpp>
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc2016/inputs/day24.hpp>

#include <algorithm>
#include <array>
#include <limits>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2016::day24 {

inline constexpr auto wall = '#';

// Steps between every pair of numbered locations, in number order
[[nodiscard]] constexpr auto distances(const Grid& grid) -> std::vector<std::vector<i32>> {
    const auto neighbors = [&](const usize node) {
        const auto from = grid.point_of(static_cast<isize>(node));
        return std::to_array<Point<isize>>(
                   {{.x = 1, .y = 0}, {.x = -1, .y = 0}, {.x = 0, .y = 1}, {.x = 0, .y = -1}}
               )
             | std::views::transform([&](const Point<isize> offset) { return from + offset; })
             | std::views::filter([&](const Point<isize> to) {
                   return grid.contains(to) and grid.at(to) != wall;
               })
             | std::views::transform([&](const Point<isize> to) {
                   return static_cast<usize>((to.y * grid.width) + to.x);
               })
             | std::ranges::to<std::vector>();
    };
    auto locations = std::views::iota(usize{0}, grid.cells.size())
                   | std::views::filter([&](const usize cell) {
                         return grid.cells.at(cell) >= '0' and grid.cells.at(cell) <= '9';
                     })
                   | std::ranges::to<std::vector>();
    std::ranges::sort(locations, {}, [&](const usize cell) { return grid.cells.at(cell); });
    return locations
         | std::views::transform([&](const usize from) {
               const auto steps = bfs_distances(grid.cells.size(), neighbors, from);
               return locations
                    | std::views::transform([&](const usize to) { return steps.at(to); })
                    | std::ranges::to<std::vector>();
           })
         | std::ranges::to<std::vector>();
}

// Shortest route from 0 visiting every location, then back to 0 when `round_trip`
[[nodiscard]] constexpr auto shortest_route(
    const std::string_view input,
    const bool             round_trip
) -> Result {
    const auto steps = distances(parse_grid(input));
    auto       order = std::views::iota(usize{1}, steps.size()) | std::ranges::to<std::vector>();
    auto       best  = Result{std::numeric_limits<i32>::max()};
    repeat_until([&] {
        auto route = std::vector<usize>{0};
        route.append_range(order);
        if (round_trip) { route.push_back(0); }
        best = std::min(
            best,
            sum(route | std::views::pairwise_transform([&](const usize from, const usize to) {
                    return steps.at(from).at(to);
                }))
        );
        return not std::ranges::next_permutation(order).found;
    });
    return best;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return shortest_route(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return shortest_route(input, true);
}

namespace tests {
inline constexpr auto input              = R"(###########
#0.1.....2#
#.#######.#
#4.......3#
###########
)";
inline constexpr auto expected_result_p1 = Result{14};
inline constexpr auto expected_result_p2 = Result{20};

inline constexpr auto puzzle_expected_p1 = Result{470};
inline constexpr auto puzzle_expected_p2 = Result{720};
} // namespace tests

} // namespace aoc::y2016::day24
