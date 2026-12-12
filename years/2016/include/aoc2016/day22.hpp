#pragma once
#include <aoc/graph.hpp>
#include <aoc/grid.hpp>
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2016/inputs/day22.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2016::day22 {

struct Node {
    Point<isize> position;
    i64          size;
    i64          used;

    [[nodiscard]] constexpr auto available() const -> i64 { return size - used; }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Node> {
    return lines(input)
         | std::views::filter([](const std::string_view line) { return line.starts_with("/dev"); })
         | std::views::transform([](const std::string_view line) {
               // "/dev/grid/node-x0-y0   10T    8T     2T   80%"
               constexpr auto x_marker = std::string_view{"-x"};
               constexpr auto y_marker = std::string_view{"-y"};
               const auto     words    = split(line, ' ') | std::ranges::to<std::vector>();
               return Node{
                   .position
                   = {.x = parse_integer<isize>(words.at(0).substr(words.at(0).find(x_marker) + x_marker.size())),
                      .y = parse_integer<isize>(words.at(0).substr(words.at(0).find(y_marker) + y_marker.size())),},
                   .size = parse_integer<i64>(words.at(1)),
                   .used = parse_integer<i64>(words.at(2)),
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto nodes = parse_input(input);
    // Counted by hand: the difference type of cartesian_product is 128-bit on MSVC
    auto       count = i64{};
    for (const auto& [from, to] : std::views::cartesian_product(nodes, nodes)) {
        if (from.used > 0 and from.position != to.position and from.used <= to.available()) {
            ++count;
        }
    }
    return count;
}

// Only the empty node can receive data and nodes too full for it are walls: walk the empty
// node next to the goal data, swap them, then each step left costs five moves
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto nodes = parse_input(input);
    const auto width = std::ranges::max(nodes | std::views::transform([](const Node& node) {
                                            return node.position.x;
                                        }))
                     + 1;
    const auto index
        = [&](const Point<isize> point) { return static_cast<usize>((point.y * width) + point.x); };
    auto grid = std::vector<Node>(nodes.size());
    std::ranges::for_each(nodes, [&](const Node& node) { grid.at(index(node.position)) = node; });
    const auto empty     = *std::ranges::find(nodes, 0, &Node::used);
    const auto neighbors = [&](const usize node) {
        const auto from = grid.at(node).position;
        return orthogonal
             | std::views::transform([&](const Point<isize> offset) { return from + offset; })
             | std::views::filter([&](const Point<isize> to) {
                   return to.x >= 0
                      and to.y >= 0
                      and to.x < width
                      and index(to) < grid.size()
                      and grid.at(index(to)).used <= empty.size;
               })
             | std::views::transform(index)
             | std::ranges::to<std::vector>();
    };
    const auto steps = bfs_distances(grid.size(), neighbors, index(empty.position));
    return steps.at(index({.x = width - 2, .y = 0})) + 1 + (5 * (width - 2));
}

namespace tests {
inline constexpr auto input              = R"(root@ebhq-gridcenter# df -h
Filesystem            Size  Used  Avail  Use%
/dev/grid/node-x0-y0   10T    8T     2T   80%
/dev/grid/node-x0-y1   11T    6T     5T   54%
/dev/grid/node-x0-y2   32T   28T     4T   87%
/dev/grid/node-x1-y0    9T    7T     2T   77%
/dev/grid/node-x1-y1    8T    0T     8T    0%
/dev/grid/node-x1-y2   11T    7T     4T   63%
/dev/grid/node-x2-y0   10T    6T     4T   60%
/dev/grid/node-x2-y1    9T    8T     1T   88%
/dev/grid/node-x2-y2    9T    7T     2T   77%
)";
inline constexpr auto expected_result_p1 = Result{7};
inline constexpr auto expected_result_p2 = Result{7};

inline constexpr auto puzzle_expected_p1 = Result{941};
inline constexpr auto puzzle_expected_p2 = Result{249};
} // namespace tests

} // namespace aoc::y2016::day22
