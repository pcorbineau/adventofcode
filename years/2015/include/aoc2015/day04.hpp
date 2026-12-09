#pragma once
#include <aoc/core.hpp>
#include <aoc/md5.hpp>
#include <aoc/parallel.hpp>
#include <aoc2015/inputs/day04.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <string_view>

namespace aoc::y2015::day04 {

// Lowest number from `from` whose hash, salted by `input`, has its first 3 bytes masked to 0
[[nodiscard]] constexpr auto mine(
    const u32              mask,
    const std::string_view input,
    const Result           from
) -> Result {
    const auto key = strip(input);
    return find_first_parallel(from, [&](const Result number) {
        auto        buffer = std::array<char, 32>{};
        auto* const digits = std::ranges::copy(key, buffer.begin()).out;
        auto* const end    = std::to_chars(digits, buffer.end(), number).ptr;
        return (md5_short({buffer.begin(), end}).at(0) & mask) == 0;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return mine(0xf0ffff, input, 1);
}

// Six zeros imply five: start the search from part 1
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return mine(0xffffff, input, part1(input));
}

namespace tests {
inline constexpr auto input              = "abcdef";
inline constexpr auto expected_result_p1 = Result{609043};

inline constexpr auto puzzle_expected_p1 = Result{346386};
inline constexpr auto puzzle_expected_p2 = Result{9958218};
} // namespace tests

} // namespace aoc::y2015::day04
