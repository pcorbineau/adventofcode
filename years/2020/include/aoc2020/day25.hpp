#pragma once
#include <aoc/text.hpp>
#include <aoc2020/inputs/day25.hpp>

#include <algorithm>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day25 {

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
// `base` ^ `exponent` mod `modulus` (`modulus` below 2^32)
[[nodiscard]] constexpr auto pow_mod(
    u64       base,
    u64       exponent,
    const u64 modulus
) noexcept -> u64 {
    u64 result  = 1 % modulus;
    base       %= modulus;
    while (exponent > 0) {
        if ((exponent & 1U) != 0) { result = result * base % modulus; }
        base       = base * base % modulus;
        exponent >>= 1U;
    }
    return result;
}
// NOLINTEND(bugprone-easily-swappable-parameters)

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
// Smallest x with `base` ^ x = `value` mod `prime` (`prime` below 2^32), by
// baby-step giant-step
[[nodiscard]] constexpr auto discrete_log(
    const u64 base,
    const u64 value,
    const u64 prime
) -> std::optional<u64> {
    auto step = u64{1};
    while (step * step < prime) { ++step; }

    // (base^j << 32) | j
    auto babies = std::vector<u64>{};
    babies.reserve(step);
    auto power = u64{1};
    for (u64 j = 0; j < step; ++j) {
        babies.push_back((power << 32U) | j);
        power = power * base % prime;
    }
    std::ranges::sort(babies);

    // base^-step by Fermat
    const auto giant = pow_mod(pow_mod(base, prime - 2, prime), step, prime);
    auto       gamma = value % prime;
    for (u64 i = 0; i < step; ++i) {
        const auto it = std::ranges::lower_bound(babies, gamma << 32U);
        if (it != babies.end() and (*it >> 32U) == gamma) {
            return (i * step) + (*it & 0xFFFF'FFFFU);
        }
        gamma = gamma * giant % prime;
    }
    return std::nullopt;
}
// NOLINTEND(bugprone-easily-swappable-parameters)

inline constexpr u64 subject = 7;
inline constexpr u64 modulus = 20201227;

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto keys      = lines(input) | to_integer<u64> | std::ranges::to<std::vector>();
    const auto loop_size = discrete_log(subject, keys.at(0), modulus).value_or(0);
    return static_cast<Result>(pow_mod(keys.at(1), loop_size, modulus));
}

// Day 25 has no second puzzle (its star comes with the 49 others): fixed placeholder
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto input              = R"(5764801
17807724
)";
inline constexpr auto expected_result_p1 = Result{14897079};
inline constexpr auto expected_result_p2 = Result{0};

inline constexpr auto puzzle_expected_p1 = Result{9177528};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2020::day25
