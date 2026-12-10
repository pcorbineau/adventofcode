#pragma once
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day22.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2017::day22 {

enum class Node : u8 { clean, weakened, infected, flagged };

// Square cluster, growing when the carrier walks out of it
struct Cluster {
    isize             side;
    std::vector<Node> nodes;

    [[nodiscard]] constexpr auto contains(const Point<isize> point) const -> bool {
        return point.x >= 0 and point.y >= 0 and point.x < side and point.y < side;
    }

    [[nodiscard]] constexpr auto at(const Point<isize> point) -> Node& {
        return nodes.at(static_cast<usize>((point.y * side) + point.x));
    }

    // Doubles the side, keeping the old cluster centred; returns the shift
    constexpr auto grow() -> Point<isize> {
        const auto shift = side / 2;
        auto       grown = Cluster{.side = side * 2, .nodes = std::vector<Node>(nodes.size() * 4)};
        std::ranges::for_each(std::views::iota(isize{0}, side * side), [&](const isize index) {
            grown.at({.x = (index % side) + shift, .y = (index / side) + shift})
                = nodes.at(static_cast<usize>(index));
        });
        *this = std::move(grown);
        return {.x = shift, .y = shift};
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Cluster {
    const auto rows = lines(input) | std::ranges::to<std::vector>();
    return {
        .side  = std::ssize(rows),
        .nodes = rows
               | std::views::join
               | std::views::transform([](const char c) {
                     return c == '#' ? Node::infected : Node::clean;
                 })
               | std::ranges::to<std::vector>(),
    };
}

// Infections caused in `bursts`, `evolve(node)` giving the next state of a node
[[nodiscard]] constexpr auto infections(
    const std::string_view input,
    const usize            bursts,
    auto                   evolve
) -> Result {
    auto cluster   = parse_input(input);
    auto carrier   = Point<isize>{.x = cluster.side / 2, .y = cluster.side / 2};
    auto direction = Point<isize>{.x = 0, .y = -1};
    return static_cast<Result>(count_true(bursts, [&] {
        auto& node = cluster.at(carrier);
        switch (node) {
        case Node::clean:    direction = Point<isize>{} - quarter_turn(direction); break;
        case Node::weakened: break;
        case Node::infected: direction = quarter_turn(direction); break;
        case Node::flagged:  direction = Point<isize>{} - direction; break;
        }
        node                = evolve(node);
        const auto infected = node == Node::infected;
        carrier             = carrier + direction;
        if (not cluster.contains(carrier)) { carrier = carrier + cluster.grow(); }
        return infected;
    }));
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            bursts = 10'000
) -> Result {
    return infections(input, bursts, [](const Node node) {
        return node == Node::clean ? Node::infected : Node::clean;
    });
}

[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const usize            bursts = 10'000'000
) -> Result {
    return infections(input, bursts, [](const Node node) {
        return static_cast<Node>((std::to_underlying(node) + 1) % 4);
    });
}

namespace tests {
inline constexpr auto input              = "..#\n#..\n...\n";
inline constexpr auto bursts_p1          = usize{70};
inline constexpr auto expected_result_p1 = Result{41};
inline constexpr auto bursts_p2          = usize{100};
inline constexpr auto expected_result_p2 = Result{26};

inline constexpr auto puzzle_expected_p1 = Result{5348};
inline constexpr auto puzzle_expected_p2 = Result{2512225};
} // namespace tests

} // namespace aoc::y2017::day22
