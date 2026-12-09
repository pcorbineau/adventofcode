#pragma once
#include <aoc/core.hpp>
#include <aoc2021/inputs/day03.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2021::day03 {

[[nodiscard]] constexpr auto parse_binary(const std::string_view bits) -> Result {
    return std::ranges::fold_left(bits, Result{0}, [](const Result value, const char bit) {
        return (value * 2) + (bit - '0');
    });
}

// Ties count as '1'
[[nodiscard]] constexpr auto most_common(
    const std::vector<std::string_view>& numbers,
    const usize                          bit
) -> char {
    const auto ones = std::ranges::count_if(numbers, [bit](const std::string_view number) {
        return number.at(bit) == '1';
    });
    return 2 * ones >= std::ssize(numbers) ? '1' : '0';
}

[[nodiscard]] constexpr auto flip(const char bit) noexcept -> char {
    return bit == '1' ? '0' : '1';
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto numbers = lines(input) | std::ranges::to<std::vector>();
    const auto gamma
        = std::views::iota(usize{0}, numbers.front().size())
        | std::views::transform([&](const usize bit) { return most_common(numbers, bit); })
        | std::ranges::to<std::string>();
    const auto epsilon = gamma | std::views::transform(flip) | std::ranges::to<std::string>();
    return parse_binary(gamma) * parse_binary(epsilon);
}

[[nodiscard]] constexpr auto rating(
    std::vector<std::string_view> numbers,
    const bool                    keep_most_common
) -> Result {
    std::ranges::for_each(std::views::iota(usize{0}, numbers.front().size()), [&](const usize bit) {
        if (numbers.size() == 1) { return; }
        const auto common = most_common(numbers, bit);
        const auto wanted = keep_most_common ? common : flip(common);
        std::erase_if(numbers, [&](const std::string_view number) {
            return number.at(bit) != wanted;
        });
    });
    return parse_binary(numbers.front());
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto numbers = lines(input) | std::ranges::to<std::vector>();
    return rating(numbers, true) * rating(numbers, false);
}

namespace tests {
inline constexpr auto input              = R"(00100
11110
10110
10111
10101
01111
00111
11100
10000
11001
00010
01010
)";
inline constexpr auto expected_result_p1 = Result{198};
inline constexpr auto expected_result_p2 = Result{230};

inline constexpr auto puzzle_expected_p1 = Result{775304};
inline constexpr auto puzzle_expected_p2 = Result{1370737};
} // namespace tests

} // namespace aoc::y2021::day03
