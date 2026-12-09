#pragma once
#include <aoc/core.hpp>
#include <aoc/min_cut.hpp>
#include <aoc2023/inputs/day25.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day25 {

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
