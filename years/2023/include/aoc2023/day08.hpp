#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day08.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day08 {

struct Node {
    std::string_view name;
    std::string_view left;
    std::string_view right;
};

struct Network {
    std::string_view  instructions;
    std::vector<Node> nodes; // Sorted by name
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Network {
    auto nodes = lines(input)
               | std::views::drop(1)
               | std::views::transform([](const std::string_view line) {
                     constexpr auto size  = std::string_view{"AAA"}.size();
                     constexpr auto left  = std::string_view{"AAA = ("}.size();
                     constexpr auto right = std::string_view{"AAA = (BBB, "}.size();
                     return Node{
                         .name  = line.substr(0, size),
                         .left  = line.substr(left, size),
                         .right = line.substr(right, size),
                     };
                 })
               | std::ranges::to<std::vector>();
    std::ranges::sort(nodes, {}, &Node::name);
    return {.instructions = *lines(input).begin(), .nodes = std::move(nodes)};
}

// Steps from `start` until a node ending with `end` is reached
[[nodiscard]] constexpr auto steps(
    const Network&         network,
    const std::string_view start,
    const std::string_view end
) -> Result {
    auto current = start;
    auto count   = Result{0};
    repeat_until([&] {
        const auto& node = *std::ranges::lower_bound(network.nodes, current, {}, &Node::name);
        const auto  turn
            = network.instructions.at(static_cast<usize>(count) % network.instructions.size());
        current = turn == 'L' ? node.left : node.right;
        ++count;
        return current.ends_with(end);
    });
    return count;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return steps(parse_input(input), "AAA", "ZZZ");
}
// Each ghost loops with a period equal to its first arrival
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto network = parse_input(input);
    return std::ranges::fold_left(
        network.nodes | std::views::filter([](const Node& node) {
            return node.name.ends_with('A');
        }) | std::views::transform([&](const Node& node) {
            return steps(network, node.name, "Z");
        }),
        Result{1},
        [](const Result lhs, const Result rhs) { return std::lcm(lhs, rhs); }
    );
}

namespace tests {
inline constexpr auto input                     = R"(RL

AAA = (BBB, CCC)
BBB = (DDD, EEE)
CCC = (ZZZ, GGG)
DDD = (DDD, DDD)
EEE = (EEE, EEE)
GGG = (GGG, GGG)
ZZZ = (ZZZ, ZZZ)
)";
inline constexpr auto input_repeat              = R"(LLR

AAA = (BBB, BBB)
BBB = (AAA, ZZZ)
ZZZ = (ZZZ, ZZZ)
)";
inline constexpr auto input_p2                  = R"(LR

11A = (11B, XXX)
11B = (XXX, 11Z)
11Z = (11B, XXX)
22A = (22B, XXX)
22B = (22C, 22C)
22C = (22Z, 22Z)
22Z = (22B, 22B)
XXX = (XXX, XXX)
)";
inline constexpr auto expected_result_p1        = Result{2};
inline constexpr auto expected_result_p1_repeat = Result{6};
inline constexpr auto expected_result_p2        = Result{6};

inline constexpr auto puzzle_expected_p1 = Result{21883};
inline constexpr auto puzzle_expected_p2 = Result{12833235391111};
} // namespace tests

} // namespace aoc::y2023::day08
