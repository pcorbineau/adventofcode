#pragma once

#include <aoc2026/types.hpp>

#include <optional>
#include <vector>

namespace aoc2026 {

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

} // namespace aoc2026
