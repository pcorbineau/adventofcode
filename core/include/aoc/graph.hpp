#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <functional>
#include <limits>
#include <optional>
#include <utility>
#include <vector>

namespace aoc {

inline constexpr auto unreached = i32{-1};

// Steps from `source` to each node 0..node_count-1 (`unreached` if unreachable
// within `max_depth`). `neighbors(node)` returns the nodes one step away.
template <typename NeighborsFn>
[[nodiscard]] constexpr auto bfs_distances(
    const usize              node_count,
    const NeighborsFn&       neighbors,
    const usize              source,
    const std::optional<i32> max_depth = std::nullopt
) -> std::vector<i32> {
    auto distances = std::vector<i32>(node_count, unreached);
    auto queue     = std::vector<usize>{};
    queue.reserve(node_count);

    distances.at(source) = 0;
    queue.push_back(source);

    // The queue grows while being read
    for (usize head = 0; head < queue.size(); ++head) {
        const auto node  = queue.at(head);
        const auto depth = distances.at(node);
        if (max_depth.has_value() and depth >= *max_depth) { continue; }

        for (const auto next : neighbors(node)) {
            const auto index = static_cast<usize>(next);
            if (distances.at(index) == unreached) {
                distances.at(index) = depth + 1;
                queue.push_back(index);
            }
        }
    }
    return distances;
}

inline constexpr auto unreachable_cost = std::numeric_limits<i64>::max();

// Cheapest cost from any of `sources` to each node 0..node_count-1 (`unreachable_cost` if
// unreachable). `edges(node, push)` calls `push(next, cost)` for each edge leaving `node`.
template <typename EdgesFn>
[[nodiscard]] constexpr auto dijkstra_costs(
    const usize               node_count,
    const EdgesFn&            edges,
    const std::vector<usize>& sources
) -> std::vector<i64> {
    auto costs = std::vector<i64>(node_count, unreachable_cost);
    auto heap  = std::vector<std::pair<i64, usize>>{};
    for (const auto source : sources) {
        costs.at(source) = 0;
        heap.emplace_back(0, source);
    }
    while (not heap.empty()) {
        std::ranges::pop_heap(heap, std::greater{});
        const auto [cost, node] = heap.back();
        heap.pop_back();
        if (cost > costs.at(node)) { continue; }
        edges(node, [&](const usize next, const i64 step) {
            if (cost + step < costs.at(next)) {
                costs.at(next) = cost + step;
                heap.emplace_back(cost + step, next);
                std::ranges::push_heap(heap, std::greater{});
            }
        });
    }
    return costs;
}

} // namespace aoc
