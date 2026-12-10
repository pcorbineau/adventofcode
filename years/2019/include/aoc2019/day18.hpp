#pragma once
#include <aoc/grid.hpp>
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/u64_map.hpp>
#include <aoc2019/inputs/day18.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019::day18 {

using Vector = Point<isize>;
using Mask   = u32;

// Nodes are keys 'a' to 'z' (0 to 25) then the robots
inline constexpr auto first_robot = usize{26};
inline constexpr auto node_bits   = 5U;
inline constexpr auto mask_bits   = 26U;

inline constexpr auto directions = std::to_array<Vector>(
    {{.x = 0, .y = -1}, {.x = 1, .y = 0}, {.x = 0, .y = 1}, {.x = -1, .y = 0}}
);

// Path to a key
struct Edge {
    usize target;
    i32   distance;
    Mask  needed; // keys of the doors and keys on the way
};

[[nodiscard]] constexpr auto bit(const char letter) noexcept -> Mask {
    return Mask{1} << static_cast<unsigned>(letter - 'a');
}

[[nodiscard]] constexpr auto is_key(const char cell) noexcept -> bool {
    return cell >= 'a' and cell <= 'z';
}

[[nodiscard]] constexpr auto is_door(const char cell) noexcept -> bool {
    return cell >= 'A' and cell <= 'Z';
}

// Shortest paths from `start` to every reachable key
[[nodiscard]] constexpr auto edges_from(
    const Grid&  grid,
    const Vector start
) -> std::vector<Edge> {
    struct Visit {
        Vector point;
        i32    distance;
        Mask   needed;
    };

    auto seen  = std::vector<bool>(grid.cells.size());
    auto queue = std::vector{Visit{.point = start, .distance = 0, .needed = 0}};
    auto edges = std::vector<Edge>{};
    seen.at(static_cast<usize>((start.y * grid.width) + start.x)) = true;
    auto head                                                     = usize{0};
    repeat_until([&] {
        const auto visit  = queue.at(head++);
        const auto cell   = grid.at(visit.point);
        auto       needed = visit.needed;
        if (is_key(cell) and visit.distance > 0) {
            edges.push_back({
                .target   = static_cast<usize>(cell - 'a'),
                .distance = visit.distance,
                .needed   = needed,
            });
            needed |= bit(cell);
        }
        if (is_door(cell)) { needed |= bit(static_cast<char>(cell - 'A' + 'a')); }
        std::ranges::for_each(directions, [&](const Vector direction) {
            const auto next  = visit.point + direction;
            const auto index = static_cast<usize>((next.y * grid.width) + next.x);
            if (grid.at(next) == '#' or seen.at(index)) { return; }
            seen.at(index) = true;
            queue.push_back({.point = next, .distance = visit.distance + 1, .needed = needed});
        });
        return head == queue.size();
    });
    return edges;
}

// Fewest steps for the robots ('@') to collect every key
[[nodiscard]] constexpr auto collect(const Grid& grid) -> Result {
    const auto all_keys = std::ranges::fold_left(
        grid.cells | std::views::filter(is_key) | std::views::transform(bit),
        Mask{0},
        std::bit_or{}
    );
    const auto robots
        = grid.points()
        | std::views::filter([&](const Vector point) { return grid.at(point) == '@'; })
        | std::ranges::to<std::vector>();
    auto graph = std::vector<std::vector<Edge>>(first_robot + robots.size());
    std::ranges::for_each(grid.points(), [&](const Vector point) {
        if (is_key(grid.at(point))) {
            graph.at(static_cast<usize>(grid.at(point) - 'a')) = edges_from(grid, point);
        }
    });
    std::ranges::for_each(std::views::iota(usize{0}, robots.size()), [&](const usize robot) {
        graph.at(first_robot + robot) = edges_from(grid, robots.at(robot));
    });

    // State: collected keys, then the node of each robot
    const auto node_of = [](const u64 state, const usize robot) {
        return static_cast<usize>(
            (state >> (mask_bits + (node_bits * robot))) & ((1U << node_bits) - 1)
        );
    };
    using Entry     = std::pair<i32, u64>; // (-distance, state): max-heap
    auto       best = U64Map<i32>{};
    auto       heap = std::vector<Entry>{};
    const auto push = [&](const i32 distance, const u64 state) {
        if (const auto known = best.find(state); known and *known <= distance) { return; }
        best.set(state, distance);
        heap.emplace_back(-distance, state);
        std::ranges::push_heap(heap);
    };
    push(
        0,
        std::ranges::fold_left(
            std::views::iota(usize{0}, robots.size()),
            u64{0},
            [](const u64 state, const usize robot) {
                return state | (u64{first_robot + robot} << (mask_bits + (node_bits * robot)));
            }
        )
    );
    auto result = Result{0};
    repeat_until([&] {
        std::ranges::pop_heap(heap);
        const auto [negative, state] = heap.back();
        heap.pop_back();
        if (best.find(state) != -negative) { return false; }
        const auto keys = static_cast<Mask>(state & ((u64{1} << mask_bits) - 1));
        if (keys == all_keys) {
            result = -negative;
            return true;
        }
        std::ranges::for_each(std::views::iota(usize{0}, robots.size()), [&](const usize robot) {
            const auto shift = mask_bits + (node_bits * robot);
            std::ranges::for_each(graph.at(node_of(state, robot)), [&](const Edge& edge) {
                const auto key = Mask{1} << edge.target;
                if ((keys & key) != 0 or (edge.needed & all_keys & ~keys) != 0) { return; }
                const auto moved = (state & ~(((u64{1} << node_bits) - 1) << shift))
                                 | (u64{edge.target} << shift);
                push(-negative + edge.distance, moved | key);
            });
        });
        return false;
    });
    return result;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return collect(parse_grid(input));
}

// The entrance splits into four vaults, each with its robot
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto grid = parse_grid(input);
    if (std::ranges::count(grid.cells, '@') == 1) {
        const auto     center = grid.point_of(static_cast<isize>(grid.cells.find('@')));
        constexpr auto vaults = std::string_view{"@#@###@#@"};
        std::ranges::for_each(std::views::iota(isize{0}, isize{9}), [&](const isize index) {
            grid.at(center + Vector{.x = (index % 3) - 1, .y = (index / 3) - 1})
                = vaults.at(static_cast<usize>(index));
        });
    }
    return collect(grid);
}

namespace tests {
inline constexpr auto input_p1           = R"(########################
#f.D.E.e.C.b.A.@.a.B.c.#
######################.#
#d.....................#
########################
)";
inline constexpr auto input_p2           = R"(#############
#g#f.D#..h#l#
#F###e#E###.#
#dCba@#@BcIJ#
#############
#nK.L@#@G...#
#M###N#H###.#
#o#m..#i#jk.#
#############
)";
inline constexpr auto expected_result_p1 = Result{86};
inline constexpr auto expected_result_p2 = Result{72};

inline constexpr auto puzzle_expected_p1 = Result{3216};
inline constexpr auto puzzle_expected_p2 = Result{1538};
} // namespace tests

} // namespace aoc::y2019::day18
