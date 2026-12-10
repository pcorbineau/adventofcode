#pragma once
#include <aoc/graph.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day16.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day16 {

struct Network {
    std::vector<Result>           rates;     // of the valves with a flow, then AA last
    std::vector<std::vector<i32>> distances; // between those valves
};

[[nodiscard]] constexpr auto parse_network(const std::string_view input) -> Network {
    // Valve names in each line: its own one, then its tunnels
    const auto is_name = [](const std::string_view token) {
        return token.size() >= 2
           and token.at(0) >= 'A'
           and token.at(0) <= 'Z'
           and token.at(1) >= 'A'
           and token.at(1) <= 'Z';
    };
    const auto rows = lines(input)
                    | std::views::transform([&](const std::string_view line) {
                          return split(line, ' ')
                               | std::views::filter(is_name)
                               | std::views::transform([](const std::string_view token) {
                                     return token.substr(0, 2);
                                 })
                               | std::ranges::to<std::vector>();
                      })
                    | std::ranges::to<std::vector>();
    const auto rates = lines(input)
                     | std::views::transform([](const std::string_view line) {
                           return parse_integer<Result>(line.substr(line.find('=') + 1));
                       })
                     | std::ranges::to<std::vector>();
    const auto names = rows
                     | std::views::transform([](const auto& row) { return row.front(); })
                     | std::ranges::to<std::vector>();
    const auto adjacency = rows
                         | std::views::transform([&](const auto& row) {
                               return row
                                    | std::views::drop(1)
                                    | std::views::transform([&](const std::string_view name) {
                                          return index_of(names, name);
                                      })
                                    | std::ranges::to<std::vector>();
                           })
                         | std::ranges::to<std::vector>();
    auto useful = std::views::iota(usize{0}, names.size())
                | std::views::filter([&](const usize valve) { return rates.at(valve) > 0; })
                | std::ranges::to<std::vector>();
    useful.push_back(index_of(names, std::string_view{"AA"}));
    return {
        .rates = useful
               | std::views::transform([&](const usize valve) { return rates.at(valve); })
               | std::ranges::to<std::vector>(),
        .distances = useful
                   | std::views::transform([&](const usize from) {
                         const auto all = bfs_distances(
                             names.size(),
                             [&](const usize valve) { return adjacency.at(valve); },
                             from
                         );
                         return useful
                              | std::views::transform([&](const usize to) { return all.at(to); })
                              | std::ranges::to<std::vector>();
                     })
                   | std::ranges::to<std::vector>(),
    };
}

// Most pressure released in `minutes` by opening exactly each set of useful valves
// NOLINTBEGIN(misc-no-recursion,bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto best_by_opened(
    const Network& network,
    const i32      minutes
) -> std::vector<Result> {
    const auto valves = network.rates.size() - 1;
    auto       best   = std::vector<Result>(usize{1} << valves, 0);
    const auto visit  = [&](this const auto& self,
                           const usize      at,
                           const i32        time,
                           const usize      opened,
                           const Result     released) -> void {
        best.at(opened) = std::max(best.at(opened), released);
        std::ranges::for_each(std::views::iota(usize{0}, valves), [&](const usize next) {
            const auto left = time - network.distances.at(at).at(next) - 1;
            if ((opened >> next & 1U) == 0 and left > 0) {
                self(
                    next,
                    left,
                    opened | (usize{1} << next),
                    released + (left * network.rates.at(next))
                );
            }
        });
    };
    visit(valves, minutes, 0, 0);
    return best;
}
// NOLINTEND(misc-no-recursion,bugprone-easily-swappable-parameters)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::max(best_by_opened(parse_network(input), 30));
}

// You and the elephant open disjoint sets of valves
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto network = parse_network(input);
    auto       best    = best_by_opened(network, 26);
    const auto valves  = network.rates.size() - 1;
    const auto all     = (usize{1} << valves) - 1;
    // Best with at most each set opened
    std::ranges::for_each(std::views::iota(usize{0}, valves), [&](const usize valve) {
        std::ranges::for_each(std::views::iota(usize{0}, best.size()), [&](const usize opened) {
            if ((opened >> valve & 1U) != 0) {
                best.at(opened) = std::max(best.at(opened), best.at(opened ^ (usize{1} << valve)));
            }
        });
    });
    return std::ranges::max(
        std::views::iota(usize{0}, best.size()) | std::views::transform([&](const usize mine) {
            return best.at(mine) + best.at(all ^ mine);
        })
    );
}

namespace tests {
inline constexpr auto input = R"(Valve AA has flow rate=0; tunnels lead to valves DD, II, BB
Valve BB has flow rate=13; tunnels lead to valves CC, AA
Valve CC has flow rate=2; tunnels lead to valves DD, BB
Valve DD has flow rate=20; tunnels lead to valves CC, AA, EE
Valve EE has flow rate=3; tunnels lead to valves FF, DD
Valve FF has flow rate=0; tunnels lead to valves EE, GG
Valve GG has flow rate=0; tunnels lead to valves FF, HH
Valve HH has flow rate=22; tunnel leads to valve GG
Valve II has flow rate=0; tunnels lead to valves AA, JJ
Valve JJ has flow rate=21; tunnel leads to valve II
)";
inline constexpr auto expected_result_p1 = Result{1651};
inline constexpr auto expected_result_p2 = Result{1707};

inline constexpr auto puzzle_expected_p1 = Result{1474};
inline constexpr auto puzzle_expected_p2 = Result{2100};
} // namespace tests

} // namespace aoc::y2022::day16
