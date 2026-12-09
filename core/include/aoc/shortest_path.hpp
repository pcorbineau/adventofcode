#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <functional>
#include <limits>
#include <unordered_map>
#include <utility>
#include <vector>

namespace aoc {

struct Endpoints {
    usize source;
    usize target;
};

// Dijkstra with a bucket queue (Dial), for small integer weights 1..max_weight.
// `edges(node, relax)` calls `relax(next, weight)` for each edge out of `node`.
// Returns the distance between the endpoints, or -1 if unreachable.
template <typename EdgesFn>
[[nodiscard]] constexpr auto bucket_shortest_distance(
    const usize     node_count,
    const EdgesFn&  edges,
    const Endpoints endpoints,
    const usize     max_weight
) -> i64 {
    constexpr auto unseen    = std::numeric_limits<i64>::max();
    const auto     ring      = max_weight + 1;
    auto           distances = std::vector<i64>(node_count, unseen);
    auto           buckets   = std::vector<std::vector<usize>>(ring);
    auto           pending   = usize{1};

    distances.at(endpoints.source) = 0;
    buckets.front().push_back(endpoints.source);
    for (i64 distance = 0; pending > 0; ++distance) {
        auto& bucket = buckets.at(static_cast<usize>(distance) % ring);
        while (not bucket.empty()) {
            const auto node = bucket.back();
            bucket.pop_back();
            --pending;
            if (distances.at(node) != distance) { continue; }
            if (node == endpoints.target) { return distance; }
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

// Dijkstra over states encoded as integers, discovered on the fly.
// `edges(state, relax)` calls `relax(next, cost)` for each move out of `state`.
// Returns the distance between the endpoints, or -1 if unreachable.
template <typename EdgesFn>
[[nodiscard]] constexpr auto state_shortest_distance(
    const EdgesFn&  edges,
    const Endpoints endpoints
) -> i64 {
    using Entry    = std::pair<i64, usize>; // (distance, state)
    auto distances = std::unordered_map<usize, i64>{{endpoints.source, 0}};
    auto heap      = std::vector<Entry>{{0, endpoints.source}};
    while (not heap.empty()) {
        std::ranges::pop_heap(heap, std::greater{});
        const auto [distance, state] = heap.back();
        heap.pop_back();
        if (state == endpoints.target) { return distance; }
        if (distances.at(state) != distance) { continue; }
        edges(state, [&](const usize next, const i64 cost) {
            const auto candidate      = distance + cost;
            const auto [it, inserted] = distances.try_emplace(next, candidate);
            if (inserted or candidate < it->second) {
                it->second = candidate;
                heap.emplace_back(candidate, next);
                std::ranges::push_heap(heap, std::greater{});
            }
        });
    }
    return -1;
}

} // namespace aoc
