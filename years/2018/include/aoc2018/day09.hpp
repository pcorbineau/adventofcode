#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2018/inputs/day09.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day09 {

// Winning score with `players` players and marbles up to `last`
[[nodiscard]] constexpr auto high_score(
    const usize players,
    const u32   last
) -> Result {
    // Circle of marbles as a doubly linked list indexed by marble
    auto next     = std::vector<u32>(last + 1);
    auto previous = std::vector<u32>(last + 1);
    auto current  = u32{0};
    auto scores   = std::vector<Result>(players);
    std::ranges::for_each(std::views::iota(u32{1}, last + 1), [&](const u32 marble) {
        if (marble % 23 == 0) {
            const auto removed             = previous.at(previous.at(
                previous.at(previous.at(previous.at(previous.at(previous.at(current)))))
            ));
            next.at(previous.at(removed))  = next.at(removed);
            previous.at(next.at(removed))  = previous.at(removed);
            current                        = next.at(removed);
            scores.at(marble % players)   += marble + removed;
        } else {
            const auto left     = next.at(current);
            const auto right    = next.at(left);
            next.at(left)       = marble;
            previous.at(right)  = marble;
            next.at(marble)     = right;
            previous.at(marble) = left;
            current             = marble;
        }
    });
    return std::ranges::max(scores);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto values = integers<u32>(input);
    return high_score(values.at(0), values.at(1));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto values = integers<u32>(input);
    return high_score(values.at(0), values.at(1) * 100);
}

namespace tests {
inline constexpr auto input              = "9 players; last marble is worth 25 points\n";
inline constexpr auto expected_result_p1 = Result{32};
inline constexpr auto expected_result_p2 = Result{22563};
inline constexpr auto input_larger       = "10 players; last marble is worth 1618 points\n";
inline constexpr auto expected_larger    = Result{8317};

inline constexpr auto puzzle_expected_p1 = Result{410375};
inline constexpr auto puzzle_expected_p2 = Result{3314195047};
} // namespace tests

} // namespace aoc::y2018::day09
