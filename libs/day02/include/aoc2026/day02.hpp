#pragma once
#include <aoc2026/core.hpp>
#include <aoc2026/inputs/day02.hpp>

#include <algorithm>
#include <cassert>
#include <string>
#include <string_view>

namespace aoc2026 {

namespace day02 {
inline constexpr std::string_view word = "roygbv";

struct DistanceResult {
    usize distance;
    usize next_position;
};

constexpr auto distance(usize position, char target) -> DistanceResult {
    const auto target_pos = index_of(word, target);
    const auto distance   = (target_pos + word.size() - position - 1) % word.size() + 1;
    return {
        .distance      = distance,
        .next_position = target_pos,
    };
}

constexpr auto common(std::string_view stripped_string) -> Result {
    struct State {
        usize  position;
        Result total;
    };
    return std::ranges::fold_left(
               stripped_string, State{0, 0},
               [](const State &state, const char c) {
                   const auto [dist, next_position] = distance(state.position, c);
                   return State{next_position, state.total + static_cast<Result>(dist)};
               })
        .total;
}

constexpr auto part1(std::string_view input) -> Result { return common(strip(input)); }

constexpr auto part2(std::string_view input) -> Result {
    std::string stripped{strip(input)};
    // we want to rearrange the string so that it each character is in the max
    // distance from the previous one
    std::ranges::sort(stripped, [](const char a, const char b) {
        return distance(0, a).distance > distance(0, b).distance;
    });
    return common(stripped);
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

static_assert(part1(input_1_1) == expected_result_p1_1);
static_assert(part1(input_1_2) == expected_result_p1_2);
static_assert(part1(input_1_3) == expected_result_p1_3);
static_assert(part1(input_1_4) == expected_result_p1_4);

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
#ifdef AOC2026_PUZZLE_STATIC_ASSERT
static_assert(part1(inputs::day02) == puzzle_expected_p1);
static_assert(part2(inputs::day02) == puzzle_expected_p2);
#endif

static_assert(part2(input_2_1) == expected_result_p2_1);
static_assert(part2(input_2_2) == expected_result_p2_2);
static_assert(part2(input_2_3) == expected_result_p2_3);
static_assert(part2(input_2_4) == expected_result_p2_4);

} // namespace tests

} // namespace day02

} // namespace aoc2026
