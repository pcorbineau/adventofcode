#pragma once
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc2023/inputs/day23.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2023::day23 {

inline constexpr auto moves = std::to_array<std::pair<Point<isize>, char>>({
    {{.x = 0, .y = -1}, '^'},
    {{.x = 1, .y = 0}, '>'},
    {{.x = 0, .y = 1}, 'v'},
    {{.x = -1, .y = 0}, '<'},
});

struct Edge {
    usize  to;
    Result length;
};

// Junctions (start, end and forks) linked by the corridors between them
struct Graph {
    std::vector<std::vector<Edge>> edges;
    usize                          start;
    usize                          end;
};

[[nodiscard]] constexpr auto open(
    const Grid&        grid,
    const Point<isize> point
) -> bool {
    return grid.contains(point) and grid.at(point) != '#';
}

[[nodiscard]] constexpr auto parse_graph(
    const std::string_view input,
    const bool             slippery
) -> Graph {
    const auto grid      = parse_grid(input);
    auto       junctions = grid.points()
                   | std::views::filter([&](const Point<isize> point) {
                         return open(grid, point)
                            and (point.y == 0
                                 or point.y == grid.height - 1
                                 or std::ranges::count_if(moves, [&](const auto& move) {
                                        return open(grid, point + move.first);
                                    }) >= 3);
                     })
                   | std::ranges::to<std::vector>();
    std::ranges::sort(junctions);

    // Junction reached by following the corridor from `from` towards `first`
    const auto follow = [&](const Point<isize> from, const auto& first) -> std::optional<Edge> {
        auto previous = from;
        auto current  = from + first.first;
        auto length   = Result{1};
        auto valid    = open(grid, current)
                 and (not slippery or grid.at(current) == '.' or grid.at(current) == first.second);
        repeat_until([&] {
            if (not valid or std::ranges::binary_search(junctions, current)) { return true; }
            const auto next = std::ranges::find_if(moves, [&](const auto& move) {
                const auto to = current + move.first;
                return to != previous and open(grid, to);
            });
            if (next == moves.end()) {
                valid = false;
                return true;
            }
            valid
                = (not slippery
                   or grid.at(current + next->first) == '.'
                   or grid.at(current + next->first) == next->second);
            previous = std::exchange(current, current + next->first);
            ++length;
            return false;
        });
        if (not valid) { return std::nullopt; }
        return Edge{.to = index_of(junctions, current), .length = length};
    };

    return {
        .edges
        = junctions
        | std::views::transform([&](const Point<isize> junction) {
              return moves
                   | std::views::transform([&](const auto& move) { return follow(junction, move); })
                   | std::views::filter([](const auto& edge) { return edge.has_value(); })
                   | std::views::transform([](const auto& edge) { return *edge; })
                   | std::ranges::to<std::vector>();
          })
        | std::ranges::to<std::vector>(),
        .start = index_of(junctions, Point<isize>{.x = 1, .y = 0}),
        .end   = index_of(junctions, Point<isize>{.x = grid.width - 2, .y = grid.height - 1}),
    };
}

// Junctions with less than 4 corridors lie on the border of the maze: going
// back along the border towards the start would trap the hike
[[nodiscard]] constexpr auto without_backtracking(Graph graph) -> Graph {
    const auto hops = bfs_distances(
        graph.edges.size(),
        [&](const usize node) {
            return graph.edges.at(node)
                 | std::views::transform(&Edge::to)
                 | std::ranges::to<std::vector>();
        },
        graph.start
    );
    const auto border = [&](const usize node) { return graph.edges.at(node).size() < 4; };
    auto       edges  = graph.edges;
    std::ranges::for_each(std::views::iota(usize{0}, edges.size()), [&](const usize from) {
        std::erase_if(edges.at(from), [&](const Edge& edge) {
            return border(from) and border(edge.to) and hops.at(edge.to) < hops.at(from);
        });
    });
    graph.edges = std::move(edges);
    return graph;
}

inline constexpr auto dead_end = Result{-1};

// Longest path without revisiting a junction. Once at the only junction
// leading to the end, going anywhere else would cut the end off.
[[nodiscard]] constexpr auto longest_hike(
    const std::string_view input,
    const bool             slippery
) -> Result {
    const auto graph     = without_backtracking(parse_graph(input, slippery));
    const auto exit_node = *std::ranges::find_if(
        std::views::iota(usize{0}, graph.edges.size()),
        [&](const usize node) {
            return std::ranges::contains(graph.edges.at(node), graph.end, &Edge::to);
        }
    );
    const auto exit_length
        = std::ranges::find(graph.edges.at(exit_node), graph.end, &Edge::to)->length;
    // NOLINTBEGIN(misc-no-recursion, bugprone-easily-swappable-parameters)
    const auto search = [&](this const auto& self, const usize node, const u64 visited) -> Result {
        if (node == exit_node) { return exit_length; }
        return std::ranges::fold_left(
            graph.edges.at(node),
            dead_end,
            [&](const Result best, const Edge& edge) {
                const auto bit = u64{1} << edge.to;
                if ((visited & bit) != 0) { return best; }
                const auto rest = self(edge.to, visited | bit);
                return rest == dead_end ? best : std::max(best, edge.length + rest);
            }
        );
    };
    // NOLINTEND(misc-no-recursion, bugprone-easily-swappable-parameters)
    return search(graph.start, u64{1} << graph.start);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return longest_hike(input, true);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return longest_hike(input, false);
}

namespace tests {
inline constexpr auto input              = R"(#.#####################
#.......#########...###
#######.#########.#.###
###.....#.>.>.###.#.###
###v#####.#v#.###.#.###
###.>...#.#.#.....#...#
###v###.#.#.#########.#
###...#.#.#.......#...#
#####.#.#.#######.#.###
#.....#.#.#.......#...#
#.#####.#.#.#########v#
#.#...#...#...###...>.#
#.#.#v#######v###.###v#
#...#.>.#...>.>.#.###.#
#####v#.#.###v#.#.###.#
#.....#...#...#.#.#...#
#.#########.###.#.#.###
#...###...#...#...#.###
###.###.#.###v#####v###
#...#...#.#.>.>.#.>.###
#.###.###.#.###.#.#v###
#.....###...###...#...#
#####################.#
)";
inline constexpr auto expected_result_p1 = Result{94};
inline constexpr auto expected_result_p2 = Result{154};

inline constexpr auto puzzle_expected_p1 = Result{2438};
inline constexpr auto puzzle_expected_p2 = Result{6658};
} // namespace tests

} // namespace aoc::y2023::day23
