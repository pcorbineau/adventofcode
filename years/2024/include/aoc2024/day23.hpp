#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day23.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2024::day23 {

inline constexpr auto names = usize{26} * 26;

struct Network {
    std::vector<bool>               linked; // [a * names + b]
    std::vector<std::vector<usize>> neighbours;
};

[[nodiscard]] constexpr auto node(const std::string_view name) -> usize {
    return (static_cast<usize>(name.at(0) - 'a') * 26) + static_cast<usize>(name.at(1) - 'a');
}

[[nodiscard]] constexpr auto name(const usize node) -> std::string {
    return {static_cast<char>('a' + (node / 26)), static_cast<char>('a' + (node % 26))};
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Network {
    auto network = Network{
        .linked     = std::vector<bool>(names * names),
        .neighbours = std::vector<std::vector<usize>>(names),
    };
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        const auto dash                    = line.find('-');
        const auto a                       = node(line.substr(0, dash));
        const auto b                       = node(line.substr(dash + 1));
        network.linked.at((a * names) + b) = true;
        network.linked.at((b * names) + a) = true;
        network.neighbours.at(a).push_back(b);
        network.neighbours.at(b).push_back(a);
    });
    return network;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto network = parse_input(input);
    const auto starts_with_t
        = [](const usize n) { return n / 26 == static_cast<usize>('t' - 'a'); };
    return sum(std::views::iota(usize{0}, names) | std::views::transform([&](const usize a) {
                   const auto& adjacent = network.neighbours.at(a);
                   return std::ranges::count_if(
                       std::views::cartesian_product(adjacent, adjacent),
                       [&](const auto& pair) {
                           const auto [b, c] = pair;
                           return a < b
                              and b < c
                              and network.linked.at((b * names) + c)
                              and (starts_with_t(a) or starts_with_t(b) or starts_with_t(c));
                       }
                   );
               }));
}

// Greedy clique from each computer: enough for the puzzle's regular graphs
[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    const auto network = parse_input(input);
    auto       cliques
        = std::views::iota(usize{0}, names) | std::views::transform([&](const usize start) {
              auto clique = std::vector{start};
              std::ranges::for_each(network.neighbours.at(start), [&](const usize candidate) {
                  if (std::ranges::all_of(clique, [&](const usize member) {
                          return network.linked.at((member * names) + candidate);
                      })) {
                      clique.push_back(candidate);
                  }
              });
              std::ranges::sort(clique);
              return clique;
          });
    return std::ranges::max(cliques, {}, &std::vector<usize>::size)
         | std::views::transform(name)
         | std::views::join_with(',')
         | std::ranges::to<std::string>();
}

namespace tests {
inline constexpr auto input              = R"(kh-tc
qp-kh
de-cg
ka-co
yn-aq
qp-ub
cg-tb
vc-aq
tb-ka
wh-tc
yn-cg
kh-ub
ta-co
de-co
tc-td
tb-wq
wh-td
ta-ka
td-qp
aq-cg
wq-ub
ub-vc
de-ta
wq-aq
wq-vc
wh-yn
ka-de
kh-ta
co-tc
wh-qp
tb-vc
td-yn
)";
inline constexpr auto expected_result_p1 = Result{7};
inline constexpr auto expected_result_p2 = std::string_view{"co,de,ka,ta"};

inline constexpr auto puzzle_expected_p1 = Result{1400};
inline constexpr auto puzzle_expected_p2
    = std::string_view{"am,bc,cz,dc,gy,hk,li,qf,th,tj,wf,xk,xo"};
} // namespace tests

} // namespace aoc::y2024::day23
