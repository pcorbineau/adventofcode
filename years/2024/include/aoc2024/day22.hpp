#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day22.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day22 {

inline constexpr auto rounds = 2000;

[[nodiscard]] constexpr auto next_secret(u64 secret) -> u64 {
    // Mix with secret * 64, / 32 and * 2048, pruned modulo 16777216
    constexpr auto prune = u64{1} << 24U;
    secret               = (secret ^ (secret << 6U)) % prune;
    secret               = (secret ^ (secret >> 5U)) % prune;
    return (secret ^ (secret << 11U)) % prune;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(lines(input) | to_integer<u64> | std::views::transform([](u64 secret) {
                   std::ranges::for_each(std::views::iota(0, rounds), [&](int) {
                       secret = next_secret(secret);
                   });
                   return static_cast<Result>(secret);
               }));
}

// Bananas per sequence of 4 price changes, each encoded in base 19
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto sequences = usize{19} * 19 * 19 * 19;
    auto           bananas   = std::vector<Result>(sequences);
    auto           seen      = std::vector<usize>(sequences);
    std::ranges::for_each(
        std::views::enumerate(lines(input) | to_integer<u64>),
        [&](const auto& entry) {
            auto [buyer, secret] = entry;
            auto key             = usize{0};
            std::ranges::for_each(std::views::iota(0, rounds), [&](const int round) {
                const auto next   = next_secret(secret);
                const auto change = (next % 10) + 9 - (secret % 10);
                key               = ((key * 19) + change) % sequences;
                secret            = next;
                if (round >= 3 and seen.at(key) != static_cast<usize>(buyer) + 1) {
                    seen.at(key)     = static_cast<usize>(buyer) + 1;
                    bananas.at(key) += static_cast<Result>(next % 10);
                }
            });
        }
    );
    return std::ranges::max(bananas);
}

namespace tests {
inline constexpr auto input_p1           = "1\n10\n100\n2024\n";
inline constexpr auto input_p2           = "1\n2\n3\n2024\n";
inline constexpr auto expected_result_p1 = Result{37327623};
inline constexpr auto expected_result_p2 = Result{23};

inline constexpr auto puzzle_expected_p1 = Result{13584398738};
inline constexpr auto puzzle_expected_p2 = Result{1612};
} // namespace tests

} // namespace aoc::y2024::day22
