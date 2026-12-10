#pragma once
#include <aoc/text.hpp>
#include <aoc2022/inputs/day06.hpp>

#include <algorithm>
#include <bit>
#include <ranges>
#include <string_view>
#include <utility>

namespace aoc::y2022::day06 {

// Characters read once the last `size` ones are all different
[[nodiscard]] constexpr auto marker_end(
    const std::string_view input,
    const usize            size
) -> Result {
    const auto windows = strip(input) | std::views::slide(size);
    const auto marker  = std::ranges::find_if(windows, [size](const auto window) {
        const auto letters
            = std::ranges::fold_left(window, u32{0}, [](const u32 set, const char c) {
                  return set | (u32{1} << static_cast<u32>(c - 'a'));
              });
        return std::cmp_equal(std::popcount(letters), size);
    });
    return std::ranges::distance(windows.begin(), marker) + static_cast<Result>(size);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return marker_end(input, 4);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return marker_end(input, 14);
}

namespace tests {
inline constexpr auto input              = R"(mjqjpqmgbljsphdztnvjfqwrcgsmlb
)";
inline constexpr auto expected_result_p1 = Result{7};
inline constexpr auto expected_result_p2 = Result{19};

inline constexpr auto puzzle_expected_p1 = Result{1625};
inline constexpr auto puzzle_expected_p2 = Result{2250};
} // namespace tests

} // namespace aoc::y2022::day06
