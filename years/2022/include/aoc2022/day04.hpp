#pragma once
#include <aoc/text.hpp>
#include <aoc2022/inputs/day04.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2022::day04 {

// `matches(a, b, c, d)` for the sections a-b and c-d of each pair
template <typename Predicate>
[[nodiscard]] constexpr auto count_pairs(
    const std::string_view input,
    Predicate              matches
) -> Result {
    return std::ranges::count_if(lines(input), [&](const std::string_view line) {
        // "2-4,6-8"
        auto text = std::string{line};
        std::ranges::replace(text, '-', ',');
        const auto bounds = split(text, ',') | to_integer<Result> | std::ranges::to<std::vector>();
        return matches(bounds.at(0), bounds.at(1), bounds.at(2), bounds.at(3));
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_pairs(input, [](const Result a, const Result b, const Result c, const Result d) {
        return (a <= c and d <= b) or (c <= a and b <= d);
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_pairs(input, [](const Result a, const Result b, const Result c, const Result d) {
        return a <= d and c <= b;
    });
}

namespace tests {
inline constexpr auto input              = R"(2-4,6-8
2-3,4-5
5-7,7-9
2-8,3-7
6-6,4-6
2-6,4-8
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{450};
inline constexpr auto puzzle_expected_p2 = Result{837};
} // namespace tests

} // namespace aoc::y2022::day04
