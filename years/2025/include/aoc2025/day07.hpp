#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2025/inputs/day07.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2025::day07 {

struct Beams {
    std::vector<Result> timelines; // per column
    Result              splits;
};

// Follows the beams from 'S' down through the splitters '^'
[[nodiscard]] constexpr auto simulate(const std::string_view input) -> Beams {
    const auto rows  = lines(input) | std::ranges::to<std::vector>();
    const auto width = rows.front().size();
    auto       start = Beams{.timelines = std::vector<Result>(width, 0), .splits = 0};
    start.timelines.at(rows.front().find('S')) = 1;

    return std::ranges::fold_left(
        rows | std::views::drop(1),
        start,
        [width](const Beams& beams, const std::string_view row) {
            auto next = Beams{.timelines = std::vector<Result>(width, 0), .splits = beams.splits};
            std::ranges::for_each(std::views::iota(usize{0}, width), [&](const usize column) {
                const auto count = beams.timelines.at(column);
                if (count == 0) { return; }
                if (row.at(column) == '^') {
                    ++next.splits;
                    next.timelines.at(column - 1) += count;
                    next.timelines.at(column + 1) += count;
                } else {
                    next.timelines.at(column) += count;
                }
            });
            return next;
        }
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return simulate(input).splits;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(simulate(input).timelines);
}

namespace tests {
inline constexpr auto input              = R"(.......S.......
...............
.......^.......
...............
......^.^......
...............
.....^.^.^.....
...............
....^.^...^....
...............
...^.^...^.^...
...............
..^...^.....^..
...............
.^.^.^.^.^...^.
...............
)";
inline constexpr auto expected_result_p1 = Result{21};
inline constexpr auto expected_result_p2 = Result{40};

inline constexpr auto puzzle_expected_p1 = Result{1524};
inline constexpr auto puzzle_expected_p2 = Result{32982105837605};
} // namespace tests

} // namespace aoc::y2025::day07
