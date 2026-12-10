#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day25.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day25 {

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
    auto       flows      = adjacency
               | std::views::transform([](const std::vector<usize>& edges) {
                     return std::vector<i8>(edges.size(), 0);
                 })
               | std::ranges::to<std::vector>();
    // Index of the reverse edge
    const auto reverse = [&](const usize node, const usize k) {
        return index_of(adjacency.at(adjacency.at(node).at(k)), node);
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
        auto head         = usize{0};
        auto found        = false;
        // The queue grows while being read
        repeat_until([&] {
            const auto node = queue.at(head++);
            found           = std::ranges::any_of(
                std::views::iota(usize{0}, adjacency.at(node).size()),
                [&](const usize k) {
                    const auto next = adjacency.at(node).at(k);
                    if (parent.at(next) != none or flows.at(node).at(k) >= 1) { return false; }
                    parent.at(next) = node;
                    via.at(next)    = k;
                    if (next == sink) { return true; }
                    queue.push_back(next);
                    return false;
                }
            );
            return found or head == queue.size();
        });
        return found;
    };

    auto flow = usize{0};
    repeat_until([&] {
        if (flow > limit or not search()) { return true; }
        auto node = sink;
        repeat_until([&] {
            const auto from = parent.at(node);
            const auto k    = via.at(node);
            ++flows.at(from).at(k);
            --flows.at(node).at(reverse(from, k));
            node = from;
            return node == source;
        });
        ++flow;
        return false;
    });
    if (flow > limit) { return {.flow = flow, .source_side = 0}; }
    return {.flow = flow, .source_side = queue.size()};
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input)
    -> std::vector<std::vector<usize>> {
    const auto words = lines(input)
                     | std::views::transform([](const std::string_view line) {
                           return split(line, ' ')
                                | std::views::transform([](const std::string_view word) {
                                      return word.substr(0, 3);
                                  })
                                | std::ranges::to<std::vector>();
                       })
                     | std::ranges::to<std::vector>();
    auto names = words | std::views::join | std::ranges::to<std::vector>();
    std::ranges::sort(names);
    const auto [first, last] = std::ranges::unique(names);
    names.erase(first, last);

    auto adjacency = std::vector<std::vector<usize>>(names.size());
    std::ranges::for_each(words, [&](const std::vector<std::string_view>& line) {
        const auto from = index_of(names, line.front());
        std::ranges::for_each(line | std::views::drop(1), [&](const std::string_view name) {
            const auto to = index_of(names, name);
            adjacency.at(from).push_back(to);
            adjacency.at(to).push_back(from);
        });
    });
    return adjacency;
}

// The 3-edge cut separates node 0 from any node on the other side
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto graph = parse_input(input);
    auto       cuts  = std::views::iota(usize{1}, graph.size())
              | std::views::transform([&](const usize sink) { return min_cut(graph, 0, sink, 3); })
              | std::views::filter([](const Cut& cut) { return cut.flow == 3; });
    const auto side = static_cast<Result>((*std::ranges::begin(cuts)).source_side);
    return side * (std::ssize(graph) - side);
}

// Day 25 has no second puzzle
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto input              = R"(jqt: rhn xhk nvd
rsh: frs pzl lsr
xhk: hfx
cmg: qnr nvd lhk bvb
rhn: xhk bvb hfx
bvb: xhk hfx
pzl: lsr hfx nvd
qnr: nvd
ntq: jqt hfx bvb xhk
nvd: lhk
lsr: lhk
rzs: qnr cmg lsr rsh
frs: qnr lhk lsr
)";
inline constexpr auto expected_result_p1 = Result{54};

inline constexpr auto puzzle_expected_p1 = Result{572000};
} // namespace tests

} // namespace aoc::y2023::day25
