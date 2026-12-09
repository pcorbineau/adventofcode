#pragma once

#include <aoc/types.hpp>

#include <limits>
#include <vector>

namespace aoc {

// Dijkstra with a bucket queue (Dial), for small integer weights 1..max_weight.
// `edges(node, relax)` calls `relax(next, weight)` for each edge out of `node`.
// Returns the distance from `source` to `target`, or -1 if unreachable.
template <typename EdgesFn>
[[nodiscard]] constexpr auto bucket_shortest_distance(
    const usize    node_count,
    const EdgesFn& edges,
    const usize    source,
    const usize    target,
    const usize    max_weight
) -> i64 {
    constexpr auto unseen    = std::numeric_limits<i64>::max();
    const auto     ring      = max_weight + 1;
    auto           distances = std::vector<i64>(node_count, unseen);
    auto           buckets   = std::vector<std::vector<usize>>(ring);
    auto           pending   = usize{1};

    distances.at(source) = 0;
    buckets.front().push_back(source);
    for (i64 distance = 0; pending > 0; ++distance) {
        auto& bucket = buckets.at(static_cast<usize>(distance) % ring);
        while (not bucket.empty()) {
            const auto node = bucket.back();
            bucket.pop_back();
            --pending;
            if (distances.at(node) != distance) { continue; }
            if (node == target) { return distance; }
            edges(node, [&](const usize next, const usize weight) {
                const auto candidate = distance + static_cast<i64>(weight);
                if (candidate < distances.at(next)) {
                    distances.at(next) = candidate;
                    buckets.at(static_cast<usize>(candidate) % ring).push_back(next);
                    ++pending;
                }
            });
        }
    }
    return -1;
}

} // namespace aoc
