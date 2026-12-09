#pragma once
#include <aoc/core.hpp>
#include <aoc/disjoint_sets.hpp>
#include <aoc/integers.hpp>
#include <aoc2017/inputs/day12.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day12 {

// "2 <-> 0, 3, 4"
[[nodiscard]] constexpr auto connect(const std::string_view input) -> DisjointSets {
    const auto pipes
        = lines(input) | std::views::transform(integers<usize>) | std::ranges::to<std::vector>();
    auto sets = DisjointSets{pipes.size()};
    std::ranges::for_each(pipes, [&](const std::vector<usize>& pipe) {
        std::ranges::for_each(pipe | std::views::drop(1), [&](const usize other) {
            sets.unite(pipe.front(), other);
        });
    });
    return sets;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return static_cast<Result>(connect(input).size_of(0));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return static_cast<Result>(connect(input).count());
}

namespace tests {
inline constexpr auto input              = "0 <-> 2\n"
                                           "1 <-> 1\n"
                                           "2 <-> 0, 3, 4\n"
                                           "3 <-> 2, 4\n"
                                           "4 <-> 2, 3, 6\n"
                                           "5 <-> 6\n"
                                           "6 <-> 4, 5\n";
inline constexpr auto expected_result_p1 = Result{6};
inline constexpr auto expected_result_p2 = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{288};
inline constexpr auto puzzle_expected_p2 = Result{211};
} // namespace tests

} // namespace aoc::y2017::day12
