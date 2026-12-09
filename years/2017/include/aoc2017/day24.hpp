#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2017/inputs/day24.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2017::day24 {

struct Component {
    Result left;
    Result right;
};

struct Bridge {
    Result port; // free port at its end
    u64    used; // bit set of the components
    Result length;
    Result strength;
};

// Explores every bridge (depth first); returns the best one for `better`
[[nodiscard]] constexpr auto best_bridge(
    const std::string_view input,
    auto                   better
) -> Bridge {
    const auto components = lines(input)
                          | std::views::transform([](const std::string_view line) {
                                const auto ports = integers<Result>(line);
                                return Component{.left = ports.at(0), .right = ports.at(1)};
                            })
                          | std::ranges::to<std::vector>();
    // Components having each port
    const auto max_port
        = std::ranges::max(components | std::views::transform([](const Component& c) {
                               return std::max(c.left, c.right);
                           }));
    const auto fitting = std::views::iota(Result{0}, max_port + 1)
                       | std::views::transform([&](const Result port) {
                             return std::views::iota(usize{0}, components.size())
                                  | std::views::filter([&, port](const usize index) {
                                        const auto& component = components.at(index);
                                        return component.left == port or component.right == port;
                                    })
                                  | std::ranges::to<std::vector>();
                         })
                       | std::ranges::to<std::vector>();
    auto best  = Bridge{};
    auto stack = std::vector<Bridge>{Bridge{}};
    repeat_until([&] {
        const auto bridge = stack.back();
        stack.pop_back();
        best = better(bridge, best) ? bridge : best;
        std::ranges::for_each(fitting.at(static_cast<usize>(bridge.port)), [&](const usize index) {
            const auto& component = components.at(index);
            const auto  bit       = u64{1} << index;
            if ((bridge.used & bit) != 0) { return; }
            stack.push_back({
                .port     = component.left == bridge.port ? component.right : component.left,
                .used     = bridge.used | bit,
                .length   = bridge.length + 1,
                .strength = bridge.strength + component.left + component.right,
            });
        });
        return stack.empty();
    });
    return best;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return best_bridge(
               input,
               [](const Bridge& lhs, const Bridge& rhs) { return lhs.strength > rhs.strength; }
    ).strength;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return best_bridge(
               input,
               [](const Bridge& lhs, const Bridge& rhs) {
                   return std::pair{lhs.length, lhs.strength} > std::pair{rhs.length, rhs.strength};
               }
    ).strength;
}

namespace tests {
inline constexpr auto input              = "0/2\n2/2\n2/3\n3/4\n3/5\n0/1\n10/1\n9/10\n";
inline constexpr auto expected_result_p1 = Result{31};
inline constexpr auto expected_result_p2 = Result{19};

inline constexpr auto puzzle_expected_p1 = Result{1511};
inline constexpr auto puzzle_expected_p2 = Result{1471};
} // namespace tests

} // namespace aoc::y2017::day24
