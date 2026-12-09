#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <vector>

namespace aoc {

struct Cut {
    usize flow;        // Number of edges cut, or `limit + 1` if more than `limit`
    usize source_side; // Nodes on the source side of the cut
};

// Minimum cut between `source` and `sink` of an undirected graph with unit
// capacities (Edmonds-Karp), giving up after `limit` augmenting paths
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto min_cut(
    const std::vector<std::vector<usize>>& adjacency,
    const usize                            source,
    const usize                            sink,
    const usize                            limit
) -> Cut {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    const auto node_count = adjacency.size();
    // flows[node][k]: flow along the k-th edge of `node`, in -1..1
    auto       flows      = std::vector<std::vector<i8>>(node_count);
    for (usize node = 0; node < node_count; ++node) {
        flows.at(node).assign(adjacency.at(node).size(), 0);
    }
    // Index of the reverse edge
    const auto reverse = [&](const usize node, const usize k) {
        const auto& back = adjacency.at(adjacency.at(node).at(k));
        return static_cast<usize>(std::ranges::find(back, node) - back.begin());
    };

    constexpr auto none   = static_cast<usize>(-1);
    auto           parent = std::vector<usize>{};
    auto           via    = std::vector<usize>{};
    auto           queue  = std::vector<usize>{};
    // Residual BFS from the source; true when the sink is reached
    const auto     search = [&] {
        parent.assign(node_count, none);
        via.assign(node_count, none);
        queue.assign(1, source);
        parent.at(source) = source;
        for (usize head = 0; head < queue.size(); ++head) {
            const auto node = queue.at(head);
            for (usize k = 0; k < adjacency.at(node).size(); ++k) {
                const auto next = adjacency.at(node).at(k);
                if (parent.at(next) != none or flows.at(node).at(k) >= 1) { continue; }
                parent.at(next) = node;
                via.at(next)    = k;
                if (next == sink) { return true; }
                queue.push_back(next);
            }
        }
        return false;
    };

    usize flow = 0;
    while (flow <= limit and search()) {
        for (auto node = sink; node != source; node = parent.at(node)) {
            const auto from = parent.at(node);
            const auto k    = via.at(node);
            ++flows.at(from).at(k);
            --flows.at(node).at(reverse(from, k));
        }
        ++flow;
    }
    if (flow > limit) { return {.flow = flow, .source_side = 0}; }
    return {.flow = flow, .source_side = queue.size()};
}

} // namespace aoc
