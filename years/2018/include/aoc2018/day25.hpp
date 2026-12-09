#pragma once
#include <aoc/core.hpp>
#include <aoc/disjoint_sets.hpp>
#include <aoc/integers.hpp>
#include <aoc2018/inputs/day25.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day25 {

[[nodiscard]] constexpr auto parse_input(const std::string_view input)
    -> std::vector<std::vector<Result>> {
    auto points
        = lines(input) | std::views::transform(integers<Result>) | std::ranges::to<std::vector>();
    std::ranges::sort(points);
    return points;
}

[[nodiscard]] constexpr auto distance(
    const std::vector<Result>& lhs,
    const std::vector<Result>& rhs
) -> Result {
    return sum(
        std::views::zip_transform(
            [](const Result a, const Result b) { return a < b ? b - a : a - b; },
            lhs,
            rhs
        )
    );
}

// Number of constellations
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto points         = parse_input(input);
    auto       constellations = DisjointSets{points.size()};
    std::ranges::for_each(std::views::iota(usize{0}, points.size()), [&](const usize first) {
        // Sorted on the first coordinate: later points are too far once it differs by more than 3
        auto near = std::views::iota(first + 1, points.size())
                  | std::views::take_while([&](const usize second) {
                        return points.at(second).front() - points.at(first).front() <= 3;
                    });
        std::ranges::for_each(near, [&](const usize second) {
            if (distance(points.at(first), points.at(second)) <= 3) {
                constellations.unite(first, second);
            }
        });
    });
    return static_cast<Result>(constellations.count());
}

// Day 25 has no second part: the last star comes from solving every other puzzle
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto input              = R"( 0,0,0,0
 3,0,0,0
 0,3,0,0
 0,0,3,0
 0,0,0,3
 0,0,0,6
 9,0,0,0
12,0,0,0
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto input_4            = R"(-1,2,2,0
0,0,2,-2
0,0,0,-2
-1,2,0,0
-2,-2,-2,2
3,0,2,-1
-1,3,2,2
-1,0,-1,0
0,2,1,-2
3,0,0,0
)";
inline constexpr auto input_3            = R"(1,-1,0,1
2,0,-1,0
3,2,-1,0
0,0,3,1
0,0,-1,-1
2,3,-2,0
-2,2,0,0
2,-2,0,-1
1,-1,0,-1
3,2,0,2
)";
inline constexpr auto input_8            = R"(1,-1,-1,-2
-2,-2,0,1
0,2,1,3
-2,3,-2,1
0,2,3,-2
-1,-1,1,-2
0,-2,-1,0
-2,2,3,-1
1,2,2,0
-1,-2,0,-2
)";

inline constexpr auto puzzle_expected_p1 = Result{338};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2018::day25
