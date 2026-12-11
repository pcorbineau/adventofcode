#pragma once
#include <aoc/cellular_automaton.hpp>
#include <aoc/grid.hpp>
#include <aoc/ranges.hpp>
#include <aoc2020/inputs/day17.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day17 {

inline constexpr isize cycles = 6;

[[nodiscard]] constexpr auto power(
    const isize base,
    const isize exponent
) -> isize {
    return product<isize>(std::views::repeat(base, exponent));
}

// Active cubes after the boot cycles in `dimensions` dimensions, each cell being
// indexed by its coordinates in base `side`
[[nodiscard]] constexpr auto boot(
    const std::string_view input,
    const isize            dimensions
) -> Result {
    const auto grid   = parse_grid(input);
    const auto margin = cycles + 1;
    const auto side   = std::max(grid.width, grid.height) + (2 * margin);
    // The margin in every dimension
    const auto origin = sum<isize>(
        std::views::iota(isize{0}, dimensions)
        | std::views::transform([&](const isize d) { return margin * power(side, d); })
    );
    const auto offsets = std::views::iota(isize{0}, power(3, dimensions))
                       | std::views::filter([&](const isize code) {
                             return code != (power(3, dimensions) - 1) / 2;
                         })
                       | std::views::transform([&](const isize code) {
                             return sum<isize>(
                                 std::views::iota(isize{0}, dimensions)
                                 | std::views::transform([&](const isize d) {
                                       return (((code / power(3, d)) % 3) - 1) * power(side, d);
                                   })
                             );
                         })
                       | std::ranges::to<std::vector>();
    const auto active
        = grid.points()
        | std::views::filter([&](const Point<isize> point) { return grid.at(point) == '#'; })
        | std::views::transform([&](const Point<isize> point) {
              return static_cast<usize>(origin + point.x + (point.y * side));
          })
        | std::ranges::to<std::vector>();
    const auto cells = static_cast<usize>(power(side, dimensions));
    return std::ssize(
        std::ranges::fold_left(
            std::views::iota(isize{0}, cycles),
            active,
            [&](const std::vector<usize>& alive, isize) {
                return life_step(
                    alive,
                    offsets,
                    cells,
                    [](const bool on, const u8 neighbour_count) {
                        return neighbour_count == 3 or (on and neighbour_count == 2);
                    }
                );
            }
        )
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return boot(input, 3);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return boot(input, 4);
}

namespace tests {
inline constexpr auto input              = R"(.#.
..#
###
)";
inline constexpr auto expected_result_p1 = Result{112};
inline constexpr auto expected_result_p2 = Result{848};

inline constexpr auto puzzle_expected_p1 = Result{295};
inline constexpr auto puzzle_expected_p2 = Result{1972};
} // namespace tests

} // namespace aoc::y2020::day17
