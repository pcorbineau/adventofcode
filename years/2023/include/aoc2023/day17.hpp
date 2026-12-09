#pragma once
#include <aoc/core.hpp>
#include <aoc/dijkstra.hpp>
#include <aoc/grid.hpp>
#include <aoc2023/inputs/day17.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2023::day17 {

// Node = cell * 2 + axis of the next move (0 horizontal, 1 vertical), plus a
// source node leading to both axes of the start
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto least_heat_loss(
    const std::string_view input,
    const isize            min_moves,
    const isize            max_moves
) -> Result {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    const auto grid   = parse_grid(input);
    const auto cells  = static_cast<usize>(grid.width * grid.height);
    const auto source = 2 * cells;
    const auto edges  = [&](const usize node, const auto& relax) {
        if (node == source) {
            relax(0, 0);
            relax(1, 0);
            return;
        }
        const auto from = grid.point_of(static_cast<isize>(node / 2));
        const auto axis = node % 2;
        std::ranges::for_each(std::array{isize{-1}, isize{1}}, [&](const isize sign) {
            auto loss = Result{0};
            std::ranges::for_each(
                std::views::iota(isize{1}, max_moves + 1),
                [&](const isize moves) {
                    const auto to = axis == 0
                                       ? Point<isize>{.x = from.x + (sign * moves), .y = from.y}
                                       : Point<isize>{.x = from.x, .y = from.y + (sign * moves)};
                    if (not grid.contains(to)) { return; }
                    loss += grid.at(to) - '0';
                    if (moves < min_moves) { return; }
                    relax(static_cast<usize>(((to.y * grid.width) + to.x) * 2) + 1 - axis, loss);
                }
            );
        });
    };
    const auto costs = dijkstra(source + 1, edges, source);
    const auto end   = 2 * (cells - 1);
    return std::min(costs.at(end), costs.at(end + 1));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return least_heat_loss(input, 1, 3);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return least_heat_loss(input, 4, 10);
}

namespace tests {
inline constexpr auto input                  = R"(2413432311323
3215453535623
3255245654254
3446585845452
4546657867536
1438598798454
4457876987766
3637877979653
4654967986887
4564679986453
1224686865563
2546548887735
4322674655533
)";
inline constexpr auto input_p2               = R"(111111111111
999999999991
999999999991
999999999991
999999999991
)";
inline constexpr auto expected_result_p1     = Result{102};
inline constexpr auto expected_result_p2     = Result{94};
inline constexpr auto expected_result_p2_bis = Result{71};

inline constexpr auto puzzle_expected_p1 = Result{970};
inline constexpr auto puzzle_expected_p2 = Result{1149};
} // namespace tests

} // namespace aoc::y2023::day17
