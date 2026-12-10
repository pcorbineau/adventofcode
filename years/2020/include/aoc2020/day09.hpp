#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day09.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day09 {

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Result> {
    return lines(input) | to_integer<Result> | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto slice(
    const std::vector<Result>& numbers,
    const usize                first,
    const usize                last
) {
    return numbers | std::views::drop(first) | std::views::take(last - first);
}

// First number that is not the sum of two of the `preamble` numbers before it
[[nodiscard]] constexpr auto first_invalid(
    const std::vector<Result>& numbers,
    const usize                preamble
) -> Result {
    const auto index
        = *std::ranges::find_if(std::views::iota(preamble, numbers.size()), [&](const usize i) {
              const auto window = slice(numbers, i - preamble, i);
              return std::ranges::none_of(
                  std::views::cartesian_product(window, window),
                  [&](const auto& pair) {
                      const auto [a, b] = pair;
                      return a != b and a + b == numbers.at(i);
                  }
              );
          });
    return numbers.at(index);
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            preamble = 25
) -> Result {
    return first_invalid(parse_input(input), preamble);
}

// Contiguous range of at least two numbers summing to the invalid one: with
// positive numbers, prefix sums are increasing and can be binary searched
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const usize            preamble = 25
) -> Result {
    const auto numbers = parse_input(input);
    const auto target  = first_invalid(numbers, preamble);
    auto       prefix  = std::vector<Result>(numbers.size() + 1, 0);
    std::inclusive_scan(numbers.begin(), numbers.end(), prefix.begin() + 1);
    const auto end_of
        = [&](const usize first) { return index_of(prefix, prefix.at(first) + target); };
    const auto first
        = *std::ranges::find_if(std::views::iota(usize{0}, numbers.size()), [&](const usize i) {
              const auto last = end_of(i);
              return last < prefix.size() and last > i + 1;
          });
    const auto range = slice(numbers, first, end_of(first));
    return std::ranges::min(range) + std::ranges::max(range);
}

namespace tests {
inline constexpr auto input              = R"(35
20
15
25
47
40
62
55
65
95
102
117
150
182
127
219
299
277
309
576
)";
inline constexpr auto preamble           = usize{5};
inline constexpr auto expected_result_p1 = Result{127};
inline constexpr auto expected_result_p2 = Result{62};

inline constexpr auto puzzle_expected_p1 = Result{70639851};
inline constexpr auto puzzle_expected_p2 = Result{8249240};
} // namespace tests

} // namespace aoc::y2020::day09
