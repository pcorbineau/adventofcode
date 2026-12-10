#pragma once
#include <aoc/text.hpp>
#include <aoc2021/inputs/day14.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2021::day14 {

inline constexpr auto letters = usize{26};

using PairCounts = std::array<Result, letters * letters>;

[[nodiscard]] constexpr auto letter(const char element) noexcept -> usize {
    return static_cast<usize>(element - 'A');
}

[[nodiscard]] constexpr auto pair_index(
    const char left,
    const char right
) noexcept -> usize {
    return (letter(left) * letters) + letter(right);
}

// Only pair counts matter: each pair AB with rule AB -> C becomes AC and CB
[[nodiscard]] constexpr auto polymerize(
    const std::string_view input,
    const i32              steps
) -> Result {
    const auto polymer = input.substr(0, input.find('\n'));
    auto       rules   = std::array<char, letters * letters>{};
    std::ranges::for_each(lines(input) | std::views::drop(1), [&](const std::string_view rule) {
        rules.at(pair_index(rule.at(0), rule.at(1))) = rule.back();
    });

    auto pairs = PairCounts{};
    std::ranges::for_each(polymer | std::views::adjacent<2>, [&](const auto pair) {
        ++pairs.at(pair_index(std::get<0>(pair), std::get<1>(pair)));
    });
    std::ranges::for_each(std::views::iota(0, steps), [&](const i32) {
        auto       next    = PairCounts{};
        const auto present = [&](const usize pair) { return pairs.at(pair) > 0; };
        std::ranges::for_each(
            std::views::iota(usize{0}, pairs.size()) | std::views::filter(present),
            [&](const usize pair) {
                const auto left                       = static_cast<char>('A' + (pair / letters));
                const auto right                      = static_cast<char>('A' + (pair % letters));
                const auto inserted                   = rules.at(pair);
                next.at(pair_index(left, inserted))  += pairs.at(pair);
                next.at(pair_index(inserted, right)) += pairs.at(pair);
            }
        );
        pairs = next;
    });

    // Each element is counted as the left of a pair, except the last one
    auto counts = std::array<Result, letters>{};
    std::ranges::for_each(std::views::iota(usize{0}, pairs.size()), [&](const usize pair) {
        counts.at(pair / letters) += pairs.at(pair);
    });
    ++counts.at(letter(polymer.back()));
    auto present = counts | std::views::filter([](const Result count) { return count > 0; });
    return std::ranges::max(present) - std::ranges::min(present);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return polymerize(input, 10);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return polymerize(input, 40);
}

namespace tests {
inline constexpr auto input              = R"(NNCB

CH -> B
HH -> N
CB -> H
NH -> C
HB -> C
HC -> B
HN -> C
NN -> C
BH -> H
NC -> B
NB -> B
BN -> B
BB -> N
BC -> B
CC -> N
CN -> C
)";
inline constexpr auto expected_result_p1 = Result{1588};
inline constexpr auto expected_result_p2 = Result{2188189693529};

inline constexpr auto puzzle_expected_p1 = Result{3697};
inline constexpr auto puzzle_expected_p2 = Result{4371307836157};
} // namespace tests

} // namespace aoc::y2021::day14
