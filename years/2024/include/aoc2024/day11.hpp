#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day11.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2024::day11 {

using Stones = std::vector<std::pair<u64, Result>>; // engraving, count

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto digits(const u64 value) -> u64 {
    return value < 10 ? 1 : 1 + digits(value / 10);
}

[[nodiscard]] constexpr auto pow10(const u64 exponent) -> u64 {
    return exponent == 0 ? 1 : 10 * pow10(exponent - 1);
}
// NOLINTEND(misc-no-recursion)

// Merges equal engravings
[[nodiscard]] constexpr auto merged(Stones stones) -> Stones {
    std::ranges::sort(stones);
    return stones
         | std::views::chunk_by([](const auto& a, const auto& b) { return a.first == b.first; })
         | std::views::transform([](const auto& group) {
               return std::pair{
                   std::ranges::begin(group)->first,
                   sum(group | std::views::values),
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto blink(const Stones& stones) -> Stones {
    return merged(
        stones
        | std::views::transform([](const auto& stone) {
              const auto [value, count] = stone;
              const auto length         = digits(value);
              if (value == 0) { return Stones{{1, count}}; }
              if (length % 2 == 0) {
                  const auto half = pow10(length / 2);
                  return Stones{{value / half, count}, {value % half, count}};
              }
              return Stones{{value * 2024, count}};
          })
        | std::views::join
        | std::ranges::to<std::vector>()
    );
}

[[nodiscard]] constexpr auto stones_after(
    const std::string_view input,
    const usize            blinks
) -> Result {
    auto stones = merged(
        split(strip(input), ' ')
        | to_integer<u64>
        | std::views::transform([](const u64 value) { return std::pair{value, Result{1}}; })
        | std::ranges::to<std::vector>()
    );
    std::ranges::for_each(std::views::iota(usize{0}, blinks), [&](usize) {
        stones = blink(stones);
    });
    return sum(stones | std::views::values);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return stones_after(input, 25);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return stones_after(input, 75);
}

namespace tests {
inline constexpr auto input              = "125 17\n";
inline constexpr auto expected_result_p1 = Result{55312};
// Not given by the puzzle
inline constexpr auto expected_result_p2 = Result{65601038650482};

inline constexpr auto puzzle_expected_p1 = Result{198089};
inline constexpr auto puzzle_expected_p2 = Result{236302670835517};
} // namespace tests

} // namespace aoc::y2024::day11
