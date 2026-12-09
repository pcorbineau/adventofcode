#pragma once
#include <aoc/core.hpp>
#include <aoc/count.hpp>
#include <aoc/lehmer.hpp>
#include <aoc/numbers.hpp>
#include <aoc2017/inputs/day15.hpp>

#include <string_view>

namespace aoc::y2017::day15 {

// Pairs among the first `pairs` whose lowest 16 bits match, generator A
// (B) only yielding multiples of `multiple_a` (`multiple_b`)
[[nodiscard]] constexpr auto judge(
    const std::string_view input,
    const usize            pairs,
    const u64              multiple_a,
    const u64              multiple_b
) -> Result {
    constexpr auto low_bits = u64{0xFFFF};
    const auto     starts   = integers<u64>(input);
    auto           a        = Lehmer{.value = starts.at(0), .factor = 16807};
    auto           b        = Lehmer{.value = starts.at(1), .factor = 48271};
    return static_cast<Result>(count_true(pairs, [&] {
        return ((a.next_multiple(multiple_a) ^ b.next_multiple(multiple_b)) & low_bits) == 0;
    }));
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            pairs = 40'000'000
) -> Result {
    return judge(input, pairs, 1, 1);
}

[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const usize            pairs = 5'000'000
) -> Result {
    return judge(input, pairs, 4, 8);
}

namespace tests {
inline constexpr auto input              = "Generator A starts with 65\n"
                                           "Generator B starts with 8921\n";
inline constexpr auto pairs_p1           = usize{5};
inline constexpr auto expected_result_p1 = Result{1};
inline constexpr auto pairs_p2           = usize{1056};
inline constexpr auto expected_result_p2 = Result{1};

inline constexpr auto puzzle_expected_p1 = Result{600};
inline constexpr auto puzzle_expected_p2 = Result{313};
} // namespace tests

} // namespace aoc::y2017::day15
