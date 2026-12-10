#pragma once
#include <aoc/core.hpp>
#include <aoc/dijkstra.hpp>
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc/orthogonal.hpp>
#include <aoc/paragraphs.hpp>
#include <aoc/u64_map.hpp>
#include <aoc2026/inputs/day10.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <functional>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2026::day10 {

struct Region {
    Grid               grid;
    std::vector<usize> robots;
    std::vector<i64>   to_shelter; // per cell
};

// Cell reached from `index` by `step`, staying put against a wall
[[nodiscard]] constexpr auto move(
    const Grid&        grid,
    const usize        index,
    const Point<isize> step
) -> usize {
    const auto next = grid.point_of(static_cast<isize>(index)) + step;
    return grid.contains(next) and grid.at(next) != '#' ? cell_index(grid, next) : index;
}

[[nodiscard]] constexpr auto parse_region(const std::string_view input) -> Region {
    auto       grid  = parse_grid(input);
    const auto cells = std::views::iota(usize{0}, grid.cells.size());
    const auto of    = [&](const char tile) {
        return cells
             | std::views::filter([&](const usize index) { return grid.cells.at(index) == tile; })
             | std::ranges::to<std::vector>();
    };
    const auto edges = [&grid](const usize index, const auto& push) {
        std::ranges::for_each(orthogonal, [&](const Point<isize> step) {
            push(move(grid, index, step), 1);
        });
    };
    auto to_shelter = dijkstra_costs(grid.cells.size(), edges, of('S'));
    auto robots     = of('@');
    return {
        .grid       = std::move(grid),
        .robots     = std::move(robots),
        .to_shelter = std::move(to_shelter),
    };
}

// Sum over each robot of its fewest moves to a shelter
[[nodiscard]] constexpr auto compute_region(const std::string_view input) -> Result {
    const auto region = parse_region(input);
    return sum(region.robots | std::views::transform([&](const usize robot) {
                   return region.to_shelter.at(robot);
               }));
}

// Cells a robot can reach, renumbered compactly so that all robots fit in a `u64`
struct Maze {
    std::vector<std::array<u32, orthogonal.size()>> moves; // per local cell
    std::vector<i64>                                to_shelter;
    u32                                             start;
};

[[nodiscard]] constexpr auto maze_of(
    const Region& region,
    const usize   robot
) -> Maze {
    const auto& grid      = region.grid;
    const auto  neighbors = [&grid](const usize index) {
        return orthogonal
             | std::views::transform([&](const Point<isize> step) {
                   return move(grid, index, step);
               })
             | std::ranges::to<std::vector>();
    };
    const auto distances = bfs_distances(grid.cells.size(), neighbors, robot);
    const auto cells
        = std::views::iota(usize{0}, grid.cells.size())
        | std::views::filter([&](const usize index) { return distances.at(index) != unreached; })
        | std::ranges::to<std::vector>();
    auto local = std::vector<u32>(grid.cells.size());
    std::ranges::for_each(std::views::enumerate(cells), [&](const auto& entry) {
        const auto [id, cell] = entry;
        local.at(cell)        = static_cast<u32>(id);
    });
    return {
        .moves = cells
               | std::views::transform([&](const usize cell) {
                     auto next = std::array<u32, orthogonal.size()>{};
                     std::ranges::transform(orthogonal, next.begin(), [&](const Point<isize> step) {
                         return local.at(move(grid, cell, step));
                     });
                     return next;
                 })
               | std::ranges::to<std::vector>(),
        .to_shelter
        = cells
        | std::views::transform([&](const usize cell) { return region.to_shelter.at(cell); })
        | std::ranges::to<std::vector>(),
        .start = local.at(robot),
    };
}

// Fewest shared instructions putting every robot in a shelter at once (A*)
[[nodiscard]] constexpr auto compute_region_together(const std::string_view input) -> Result {
    const auto region = parse_region(input);
    const auto mazes
        = region.robots
        | std::views::transform([&](const usize robot) { return maze_of(region, robot); })
        | std::ranges::to<std::vector>();
    const auto bits = static_cast<u64>(
        std::bit_width(std::ranges::max(mazes | std::views::transform([](const Maze& maze) {
                                            return maze.moves.size();
                                        })))
    );
    const auto mask      = (u64{1} << bits) - 1;
    const auto shift     = [bits](const usize robot) { return bits * robot; };
    const auto robot_ids = std::views::iota(usize{0}, mazes.size());

    // Admissible and consistent: every robot needs at least its own distance
    const auto heuristic = [&](const u64 state) {
        return std::ranges::max(
            robot_ids | std::views::transform([&](const usize robot) {
                return mazes.at(robot).to_shelter.at((state >> shift(robot)) & mask);
            })
        );
    };
    const auto step = [&](const u64 state, const usize direction) {
        return std::ranges::fold_left(robot_ids, u64{0}, [&](const u64 acc, const usize robot) {
            const auto cell = (state >> shift(robot)) & mask;
            return acc | (u64{mazes.at(robot).moves.at(cell).at(direction)} << shift(robot));
        });
    };

    const auto start
        = std::ranges::fold_left(robot_ids, u64{0}, [&](const u64 acc, const usize robot) {
              return acc | (u64{mazes.at(robot).start} << shift(robot));
          });
    using Entry = std::tuple<i64, i64, u64>; // estimate, cost, state
    auto best   = U64Map<i64>{};
    auto heap   = std::vector<Entry>{{heuristic(start), 0, start}};
    best.set(start, 0);
    auto answer = Result{0};
    repeat_until([&] {
        std::ranges::pop_heap(heap, std::greater{});
        const auto [estimate, cost, state] = heap.back();
        heap.pop_back();
        if (cost > best.find(state).value()) { return false; }
        if (estimate == cost) {
            answer = cost;
            return true;
        }
        std::ranges::for_each(
            std::views::iota(usize{0}, orthogonal.size()),
            [&](const usize direction) {
                const auto next = step(state, direction);
                if (best.find(next).value_or(cost + 2) > cost + 1) {
                    best.set(next, cost + 1);
                    heap.emplace_back(cost + 1 + heuristic(next), cost + 1, next);
                    std::ranges::push_heap(heap, std::greater{});
                }
            }
        );
        return false;
    });
    return answer;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return product(paragraphs(input) | std::views::transform(compute_region));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return product(paragraphs(input) | std::views::transform(compute_region_together));
}

namespace tests {
inline constexpr auto input    = R"(###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################

#########################
#@..#.#@....#@..#.#@....#
#.###.#.#####.#.#.#####.#
#.....#.#...#.#.#.#.#...#
#####.#.#.###.###.#.#.###
#....S#....S#....S#....S#
#########################

#########################
#@..#...#@....#.#@......#
#.#.#.#.#.#####.#.#.#####
#.#...#.#.#.....#.#.....#
#.#######.#.###.#.#####.#
#...#...#.#...#.#.#...#.#
#.#.#.###.###.#.#.###.#.#
#.#....S#.....#S#...#..S#
#########################
)";
inline constexpr auto region_1 = R"(###################
#@#...#@....#@....#
#.#.#.#.###.#.#####
#...#.#.#.#.#.#...#
#.#####.#.#.#.#.#.#
#....S#...#S#...#S#
###################
)";

inline constexpr auto region_2 = R"(#########################
#@..#.#@....#@..#.#@....#
#.###.#.#####.#.#.#####.#
#.....#.#...#.#.#.#.#...#
#####.#.#.###.###.#.#.###
#....S#....S#....S#....S#
#########################
)";

inline constexpr auto region_3 = R"(#########################
#@..#...#@....#.#@......#
#.#.#.#.#.#####.#.#.#####
#.#...#.#.#.....#.#.....#
#.#######.#.###.#.#####.#
#...#...#.#...#.#.#...#.#
#.#.#.###.###.#.#.###.#.#
#.#....S#.....#S#...#..S#
#########################
)";

inline constexpr auto expected_region_p1_1 = Result{28};
inline constexpr auto expected_region_p1_2 = Result{36};
inline constexpr auto expected_region_p1_3 = Result{48};
inline constexpr auto expected_result_p1
    = expected_region_p1_1 * expected_region_p1_2 * expected_region_p1_3;
inline constexpr auto expected_region_p2_1 = Result{21};
inline constexpr auto expected_region_p2_2 = Result{16};
inline constexpr auto expected_region_p2_3 = Result{34};
inline constexpr auto expected_result_p2
    = expected_region_p2_1 * expected_region_p2_2 * expected_region_p2_3;

inline constexpr auto puzzle_expected_p1 = Result{36443889664};
inline constexpr auto puzzle_expected_p2 = Result{735664800};
} // namespace tests

} // namespace aoc::y2026::day10
