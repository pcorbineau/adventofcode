#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day01.hpp>

#include <ranges>
#include <string_view>

namespace aoc::y2017::day01 {

// Sum of the digits matching the digit `offset(size)` further, circularly
[[nodiscard]] constexpr auto captcha(
    const std::string_view input,
    auto                   offset
) -> Result {
    const auto digits = strip(input);
    const auto size   = digits.size();
    const auto shift  = offset(size);
    return sum(
        std::views::iota(usize{0}, size)
        | std::views::filter([&](const usize index) {
              return digits.at(index) == digits.at((index + shift) % size);
          })
        | std::views::transform([&](const usize index) { return Result{digits.at(index) - '0'}; })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return captcha(input, [](const usize /*size*/) { return usize{1}; });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return captcha(input, [](const usize size) { return size / 2; });
}

namespace tests {
inline constexpr auto input_p1           = "91212129\n";
inline constexpr auto expected_result_p1 = Result{9};
inline constexpr auto input_p2           = "12131415\n";
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{1182};
inline constexpr auto puzzle_expected_p2 = Result{1152};
} // namespace tests

} // namespace aoc::y2017::day01
