#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <functional>
#include <limits>
#include <utility>
#include <vector>

namespace aoc {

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
