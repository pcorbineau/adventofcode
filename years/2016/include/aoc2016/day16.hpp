#pragma once
#include <aoc/text.hpp>
#include <aoc2016/inputs/day16.hpp>

#include <algorithm>
#include <bit>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc::y2016::day16 {

// NOLINTBEGIN(misc-no-recursion)
// Ones among the first `count` separators of the dragon curve: the regular paperfolding
// sequence, where bit n = 2^k * (2j + 1) is j mod 2
[[nodiscard]] constexpr auto separator_ones(const i64 count) -> i64 {
    if (count == 0) { return 0; }
    return ((((count - 1) / 2) + 1) / 2) + separator_ones(count / 2);
}
// NOLINTEND(misc-no-recursion)

// Ones in the first `length` bits of a, s1, b, s2, a, s3, b... where b reverses and flips a
[[nodiscard]] constexpr auto ones_before(
    const std::string_view seed,
    const i64              length
) -> i64 {
    const auto size   = std::ssize(seed);
    const auto ones_a = std::ranges::count(seed, '1');
    const auto blocks = length / (size + 1);
    const auto rest   = length % (size + 1);
    const auto partial
        = blocks % 2 == 0
            ? std::ranges::count(seed | std::views::take(rest), '1')
            : rest - std::ranges::count(seed | std::views::reverse | std::views::take(rest), '1');
    return (((blocks + 1) / 2) * ones_a)
         + ((blocks / 2) * (size - ones_a))
         + separator_ones(blocks)
         + partial;
}

// Each checksum digit folds a chunk as long as the largest power of two dividing the disk
// size: it is 1 when the chunk holds an even number of ones
[[nodiscard]] constexpr auto checksum(
    const std::string_view input,
    const i64              disk_size
) -> std::string {
    const auto seed  = strip(input);
    const auto chunk = static_cast<i64>(
        u64{1} << static_cast<u32>(std::countr_zero(static_cast<u64>(disk_size)))
    );
    return std::views::iota(i64{0}, disk_size / chunk)
         | std::views::transform([&](const i64 index) {
               const auto ones
                   = ones_before(seed, (index + 1) * chunk) - ones_before(seed, index * chunk);
               return ones % 2 == 0 ? '1' : '0';
           })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return checksum(input, 272);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return checksum(input, 35651584);
}

namespace tests {
inline constexpr auto input             = "10000";
inline constexpr auto disk_size         = i64{20};
inline constexpr auto expected_checksum = std::string_view{"01100"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"10010010110011010"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"01010100101011100"};
} // namespace tests

} // namespace aoc::y2016::day16
