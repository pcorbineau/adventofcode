#pragma once
#include <aoc/grid.hpp>
#include <aoc/ranges.hpp>
#include <aoc2023/inputs/day11.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day11 {

// Sum of the pairwise distances between `coordinates` once each empty line is `factor` wide
[[nodiscard]] constexpr auto axis_distances(
    std::vector<Result> coordinates,
    const Result        factor
) -> Result {
    std::ranges::sort(coordinates);
    auto occupied            = coordinates;
    const auto [first, last] = std::ranges::unique(occupied);
    occupied.erase(first, last);
    const auto count = std::ssize(coordinates);
    return sum(coordinates | std::views::enumerate | std::views::transform([&](const auto& entry) {
                   const auto [index, coordinate] = entry;
                   const auto empty_before        = coordinate
                                           - std::ranges::distance(
                                                 occupied.begin(),
                                                 std::ranges::lower_bound(occupied, coordinate)
                                           );
                   const auto expanded = coordinate + ((factor - 1) * empty_before);
                   return expanded * ((2 * index) - count + 1);
               }));
}

[[nodiscard]] constexpr auto distances(
    const std::string_view input,
    const Result           factor
) -> Result {
    const auto grid = parse_grid(input);
    const auto galaxies
        = grid.points()
        | std::views::filter([&](const Point<isize> p) { return grid.at(p) == '#'; })
        | std::ranges::to<std::vector>();
    const auto axis = [&](auto projection) {
        return axis_distances(
            galaxies | std::views::transform(projection) | std::ranges::to<std::vector<Result>>(),
            factor
        );
    };
    return axis([](const Point<isize> p) { return Result{p.x}; })
         + axis([](const Point<isize> p) { return Result{p.y}; });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return distances(input, 2);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return distances(input, 1'000'000);
}

namespace tests {
inline constexpr auto input              = R"(...#......
.......#..
#.........
..........
......#...
.#........
.........#
..........
.......#..
#...#.....
)";
inline constexpr auto expected_result_p1 = Result{374};
inline constexpr auto expected_10        = Result{1030};
inline constexpr auto expected_100       = Result{8410};

inline constexpr auto puzzle_expected_p1 = Result{9509330};
inline constexpr auto puzzle_expected_p2 = Result{635832237682};
} // namespace tests

} // namespace aoc::y2023::day11
