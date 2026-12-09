#pragma once
#include <aoc/core.hpp>
#include <aoc2020/inputs/day15.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day15 {

// Number spoken at turn `turns`
[[nodiscard]] constexpr auto spoken(
    const std::string_view input,
    const u32              turns
) -> Result {
    const auto starting
        = split(strip(input), ',') | to_integer<u32> | std::ranges::to<std::vector>();
    const auto count     = static_cast<u32>(starting.size());
    // Turn (1-based) each number was last spoken, 0 if never: a flat array is
    // much faster than a hash map
    auto       last_turn = std::vector<u32>(turns, 0);
    std::ranges::for_each(std::views::iota(u32{0}, count - 1), [&](const u32 turn) {
        last_turn.at(starting.at(turn)) = turn + 1;
    });
    return std::ranges::fold_left(
        std::views::iota(count, turns),
        starting.back(),
        [&](const u32 current, const u32 turn) {
            const auto previous   = last_turn.at(current);
            last_turn.at(current) = turn;
            return previous == 0 ? 0 : turn - previous;
        }
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return spoken(input, 2020);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return spoken(input, 30'000'000);
}

namespace tests {
inline constexpr auto input              = "0,3,6\n";
inline constexpr auto expected_result_p1 = Result{436};
inline constexpr auto expected_result_p2 = Result{175594};

inline constexpr auto puzzle_expected_p1 = Result{517};
inline constexpr auto puzzle_expected_p2 = Result{1047739};
} // namespace tests

} // namespace aoc::y2020::day15
