#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2026/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc::y2026::day02 {
inline constexpr std::string_view word = "roygbv";

// Steps from `word[position]` to `target`: 1 to 6, a same colour costing a full turn
[[nodiscard]] constexpr auto distance(
    const usize position,
    const char  target
) -> usize {
    return ((index_of(word, target) + word.size() - position - 1) % word.size()) + 1;
}

[[nodiscard]] constexpr auto total_distance(std::string_view stripped_string) -> Result {
    if (stripped_string.empty()) { return 0; }
    const auto step = [](const auto& pair) {
        const auto [previous, current] = pair;
        return static_cast<Result>(distance(index_of(word, previous), current));
    };
    return static_cast<Result>(distance(0, stripped_string.front()))
         + sum(stripped_string | std::views::pairwise | std::views::transform(step));
}

[[nodiscard]] constexpr auto part1(std::string_view input) -> Result {
    return total_distance(strip(input));
}

[[nodiscard]] constexpr auto part2(std::string_view input) -> Result {
    std::string stripped{strip(input)};
    // Colours farthest from 'r' first maximise the total distance
    std::ranges::sort(stripped, [](const char a, const char b) {
        return distance(0, a) > distance(0, b);
    });
    return total_distance(stripped);
}

namespace tests {

inline constexpr auto input_1_1 = R"(obbvb)";
inline constexpr auto input_1_2 = R"(roygbv)";
inline constexpr auto input_1_3 = R"(vbgyor)";
inline constexpr auto input_1_4 = R"(vvvvvv)";

inline constexpr auto expected_result_p1_1 = Result{16};
inline constexpr auto expected_result_p1_2 = Result{11};
inline constexpr auto expected_result_p1_3 = Result{30};
inline constexpr auto expected_result_p1_4 = Result{35};

inline constexpr auto input_2_1 = R"(rybryb)";
inline constexpr auto input_2_2 = R"(vrvbvg)";
inline constexpr auto input_2_3 = R"(groovyyoyo)";
inline constexpr auto input_2_4 = R"(roygbvroygbvroygbv)";

inline constexpr auto expected_result_p2_1 = Result{32};
inline constexpr auto expected_result_p2_2 = Result{33};
inline constexpr auto expected_result_p2_3 = Result{55};
inline constexpr auto expected_result_p2_4 = Result{103};

inline constexpr auto puzzle_expected_p1 = Result{3368};
inline constexpr auto puzzle_expected_p2 = Result{5629};

} // namespace tests

} // namespace aoc::y2026::day02
