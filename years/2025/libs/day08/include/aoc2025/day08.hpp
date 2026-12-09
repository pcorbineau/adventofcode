#pragma once
#include <aoc2025/core.hpp>
#include <aoc2025/disjoint_sets.hpp>
#include <aoc2025/inputs/day08.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc2025::day08 {

using Box = std::array<Result, 3>;

struct Pair {
    Result distance; // squared
    usize  first;
    usize  second;

    constexpr auto operator<=>(const Pair&) const = default;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Box> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               auto box = Box{};
               std::ranges::copy(split(line, ',') | to_integer<Result>, box.begin());
               return box;
           })
         | std::ranges::to<std::vector>();
}

// Every pair of boxes, closest first
[[nodiscard]] constexpr auto sorted_pairs(const std::vector<Box>& boxes) -> std::vector<Pair> {
    auto pairs = std::views::iota(usize{0}, boxes.size())
               | std::views::transform([&](const usize first) {
                     return std::views::iota(first + 1, boxes.size())
                          | std::views::transform([&boxes, first](const usize second) {
                                return Pair{
                                    .distance = sum(
                                        std::views::zip_transform(
                                            [](const Result a, const Result b) {
                                                return (a - b) * (a - b);
                                            },
                                            boxes.at(first),
                                            boxes.at(second)
                                        )
                                    ),
                                    .first  = first,
                                    .second = second,
                                };
                            });
                 })
               | std::views::join
               | std::ranges::to<std::vector>();
    std::ranges::sort(pairs);
    return pairs;
}

// Product of the sizes of the 3 largest circuits after `connections` connections
[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            connections = 1000
) -> Result {
    const auto boxes    = parse_input(input);
    auto       circuits = DisjointSets{boxes.size()};
    std::ranges::for_each(
        sorted_pairs(boxes) | std::views::take(connections),
        [&](const Pair& pair) { circuits.unite(pair.first, pair.second); }
    );
    auto sizes = std::views::iota(usize{0}, boxes.size())
               | std::views::filter([&](const usize box) { return circuits.find(box) == box; })
               | std::views::transform([&](const usize box) {
                     return static_cast<Result>(circuits.size_of(box));
                 })
               | std::ranges::to<std::vector>();
    std::ranges::sort(sizes, std::ranges::greater{});
    return product(sizes | std::views::take(3));
}

// Product of the X coordinates of the pair making a single circuit
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto boxes    = parse_input(input);
    auto       circuits = DisjointSets{boxes.size()};
    const auto pairs    = sorted_pairs(boxes);
    const auto last     = std::ranges::find_if(pairs, [&](const Pair& pair) {
        return circuits.unite(pair.first, pair.second) and circuits.count() == 1;
    });
    return boxes.at(last->first).front() * boxes.at(last->second).front();
}

namespace tests {
inline constexpr auto input              = R"(162,817,812
57,618,57
906,360,560
592,479,940
352,342,300
466,668,158
542,29,236
431,825,988
739,650,466
52,470,668
216,146,977
819,987,18
117,168,530
805,96,715
346,949,466
970,615,88
941,993,340
862,61,35
984,92,344
425,690,689
)";
inline constexpr auto connections        = usize{10};
inline constexpr auto expected_result_p1 = Result{40};
inline constexpr auto expected_result_p2 = Result{25272};

inline constexpr auto puzzle_expected_p1 = Result{127551};
inline constexpr auto puzzle_expected_p2 = Result{2347225200};
} // namespace tests

} // namespace aoc2025::day08
