#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2025/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2025::day02 {

struct Range {
    Result first;
    Result last;

    constexpr auto operator==(const Range&) const -> bool = default;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Range> {
    return split(strip(input), ',')
         | std::views::transform([](const std::string_view range) {
               const auto dash = range.find('-');
               return Range{
                   .first = parse_integer<Result>(range.substr(0, dash)),
                   .last  = parse_integer<Result>(range.substr(dash + 1)),
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto pow10(const Result exponent) -> Result {
    return product(std::views::repeat(Result{10}, exponent));
}

[[nodiscard]] constexpr auto digit_count(const Result value) -> Result {
    return static_cast<Result>(
        std::ranges::count_if(std::views::iota(Result{1}, Result{19}), [&](const Result digits) {
            return pow10(digits - 1) <= value;
        })
    );
}

// IDs of `range` made of a block of `block` digits repeated to `digits` digits,
// for every (digits, block) accepted by `is_pattern`. Sorted, without duplicates.
[[nodiscard]] constexpr auto invalid_ids(
    const Range range,
    auto        is_pattern
) -> std::vector<Result> {
    auto ids = std::views::iota(digit_count(range.first), digit_count(range.last) + 1)
             | std::views::transform([=](const Result digits) {
                   const auto low  = std::max(range.first, pow10(digits - 1));
                   const auto high = std::min(range.last, pow10(digits) - 1);
                   return std::views::iota(Result{1}, digits)
                        | std::views::filter([=](const Result block) {
                              return digits % block == 0 and is_pattern(digits, block);
                          })
                        | std::views::transform([=](const Result block) {
                              // seed * repeater repeats the `block` digits of seed
                              const auto repeater = (pow10(digits) - 1) / (pow10(block) - 1);
                              return std::views::iota(
                                         (low + repeater - 1) / repeater,
                                         (high / repeater) + 1
                                     )
                                   | std::views::transform([=](const Result seed) {
                                         return seed * repeater;
                                     });
                          })
                        | std::views::join;
               })
             | std::views::join
             | std::ranges::to<std::vector>();
    std::ranges::sort(ids);
    const auto duplicates = std::ranges::unique(ids);
    ids.erase(duplicates.begin(), duplicates.end());
    return ids;
}

[[nodiscard]] constexpr auto sum_invalid_ids(
    const std::string_view input,
    auto                   is_pattern
) -> Result {
    return sum(parse_input(input) | std::views::transform([&](const Range range) {
                   return sum(invalid_ids(range, is_pattern));
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum_invalid_ids(input, [](const Result digits, const Result block) {
        return block * 2 == digits;
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum_invalid_ids(input, [](Result /*digits*/, Result /*block*/) { return true; });
}

namespace tests {
inline constexpr auto input
    = "11-22,95-115,998-1012,1188511880-1188511890,222220-222224,1698522-1698528,446443-446449,"
      "38593856-38593862,565653-565659,824824821-824824827,2121212118-2121212124\n";
inline constexpr auto expected_result_p1 = Result{1227775554};
inline constexpr auto expected_result_p2 = Result{4174379265};

inline constexpr auto puzzle_expected_p1 = Result{23534117921};
inline constexpr auto puzzle_expected_p2 = Result{31755323497};
} // namespace tests

} // namespace aoc::y2025::day02
