#pragma once
#include <aoc/core.hpp>
#include <aoc2016/inputs/day09.hpp>

#include <string_view>

namespace aoc::y2016::day09 {

// NOLINTBEGIN(misc-no-recursion)
// Decompressed length; markers inside repeated data are expanded only when `nested`
[[nodiscard]] constexpr auto decompressed_size(
    const std::string_view data,
    const bool             nested
) -> Result {
    const auto open = data.find('(');
    if (open == std::string_view::npos) { return std::ssize(data); }
    const auto cross    = data.find('x', open);
    const auto close    = data.find(')', cross);
    const auto length   = parse_integer<usize>(data.substr(open + 1));
    const auto times    = parse_integer<Result>(data.substr(cross + 1));
    const auto repeated = data.substr(close + 1, length);
    const auto size     = nested ? decompressed_size(repeated, nested) : std::ssize(repeated);
    return static_cast<Result>(open)
         + (times * size)
         + decompressed_size(data.substr(close + 1 + length), nested);
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return decompressed_size(strip(input), false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return decompressed_size(strip(input), true);
}

namespace tests {
inline constexpr auto input              = "X(8x2)(3x3)ABCY";
inline constexpr auto expected_result_p1 = Result{18};
inline constexpr auto expected_result_p2 = Result{20};

inline constexpr auto puzzle_expected_p1 = Result{98135};
inline constexpr auto puzzle_expected_p2 = Result{10964557606};
} // namespace tests

} // namespace aoc::y2016::day09
