#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day07.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day07 {

struct Hand {
    // Hand type, then card strengths: compared lexicographically
    std::array<Result, 6> strength;
    Result                bid;
};

[[nodiscard]] constexpr auto parse_hand(
    const std::string_view line,
    const bool             jokers
) -> Hand {
    constexpr auto order = std::string_view{"J23456789TQKA"};
    constexpr auto plain = std::string_view{"23456789TJQKA"};
    const auto     space = line.find(' ');
    const auto     cards = line.substr(0, space);

    auto counts = std::array<Result, 13>{};
    std::ranges::for_each(cards, [&](const char card) { ++counts.at(index_of(plain, card)); });
    const auto joker_count = jokers ? std::exchange(counts.at(index_of(plain, 'J')), 0) : 0;
    std::ranges::sort(counts, std::greater{});
    counts.at(0) += joker_count;

    auto hand = Hand{
        .strength = {(3 * counts.at(0)) + counts.at(1)},
        .bid      = parse_integer<Result>(line.substr(space + 1)),
    };
    std::ranges::transform(cards, std::next(hand.strength.begin()), [&](const char card) {
        return static_cast<Result>(index_of(jokers ? order : plain, card));
    });
    return hand;
}

[[nodiscard]] constexpr auto winnings(
    const std::string_view input,
    const bool             jokers
) -> Result {
    auto hands = lines(input)
               | std::views::transform([&](const std::string_view line) {
                     return parse_hand(line, jokers);
                 })
               | std::ranges::to<std::vector>();
    std::ranges::sort(hands, {}, &Hand::strength);
    return sum(hands | std::views::enumerate | std::views::transform([](const auto& ranked) {
                   const auto& [rank, hand] = ranked;
                   return (rank + 1) * hand.bid;
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return winnings(input, false);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return winnings(input, true);
}

namespace tests {
inline constexpr auto input              = R"(32T3K 765
T55J5 684
KK677 28
KTJJT 220
QQQJA 483
)";
inline constexpr auto expected_result_p1 = Result{6440};
inline constexpr auto expected_result_p2 = Result{5905};

inline constexpr auto puzzle_expected_p1 = Result{249726565};
inline constexpr auto puzzle_expected_p2 = Result{251135960};
} // namespace tests

} // namespace aoc::y2023::day07
