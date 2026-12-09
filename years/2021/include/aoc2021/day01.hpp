#pragma once
#include <aoc/core.hpp>
#include <aoc2021/inputs/day01.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day01 {

// Comparing sliding-window sums only needs the values `gap` apart
[[nodiscard]] constexpr auto count_increases(
    const std::string_view input,
    const usize            gap
) -> Result {
    const auto depths = lines(input) | to_integer<i32> | std::ranges::to<std::vector>();
    return std::ranges::count_if(
        std::views::zip(depths, depths | std::views::drop(gap)),
        [](const auto pair) { return std::get<0>(pair) < std::get<1>(pair); }
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_increases(input, 1);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_increases(input, 3);
}

namespace tests {
inline constexpr auto input              = R"(199
200
208
210
200
207
240
269
260
263
)";
inline constexpr auto expected_result_p1 = Result{7};
inline constexpr auto expected_result_p2 = Result{5};

inline constexpr auto puzzle_expected_p1 = Result{1400};
inline constexpr auto puzzle_expected_p2 = Result{1429};
} // namespace tests

} // namespace aoc::y2021::day01
