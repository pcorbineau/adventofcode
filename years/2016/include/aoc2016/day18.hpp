#pragma once
#include <aoc/text.hpp>
#include <aoc2016/inputs/day18.hpp>

#include <algorithm>
#include <bitset>
#include <ranges>
#include <string_view>

namespace aoc::y2016::day18 {

using Row = std::bitset<128>;

// A tile is a trap exactly when its left and right neighbours differ
[[nodiscard]] constexpr auto safe_tiles(
    const std::string_view input,
    const i64              rows
) -> Result {
    const auto first = strip(input);
    const auto width = first.size();
    auto       mask  = Row{};
    mask.set();
    mask     >>= mask.size() - width;
    auto row   = std::ranges::fold_left(first, Row{}, [](const Row bits, const char tile) {
        return (bits << 1U) | Row{tile == '^' ? 1U : 0U};
    });
    return std::ranges::fold_left(
        std::views::iota(i64{0}, rows),
        Result{0},
        [&](const Result safe, i64) {
            const auto count = static_cast<Result>(width - row.count());
            row              = ((row << 1U) ^ (row >> 1U)) & mask;
            return safe + count;
        }
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return safe_tiles(input, 40);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return safe_tiles(input, 400000);
}

namespace tests {
inline constexpr auto input         = ".^^.^.^^^^";
inline constexpr auto rows          = i64{10};
inline constexpr auto expected_safe = Result{38};

inline constexpr auto puzzle_expected_p1 = Result{1956};
inline constexpr auto puzzle_expected_p2 = Result{19995121};
} // namespace tests

} // namespace aoc::y2016::day18
