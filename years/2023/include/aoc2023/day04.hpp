#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day04.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day04 {

// Winning numbers held by each card
[[nodiscard]] constexpr auto matches(const std::string_view input) -> std::vector<isize> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto colon   = line.find(':');
               const auto bar     = line.find('|');
               const auto winning = split(line.substr(colon + 1, bar - colon - 1), ' ')
                                  | to_integer<Result>
                                  | std::ranges::to<std::vector>();
               return std::ranges::count_if(
                   split(line.substr(bar + 1), ' ') | to_integer<Result>,
                   [&](const Result n) { return std::ranges::contains(winning, n); }
               );
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(matches(input) | std::views::transform([](const isize count) {
                   return count == 0 ? Result{0}
                                     : static_cast<Result>(u64{1} << static_cast<u64>(count - 1));
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto wins   = matches(input);
    auto       copies = std::vector<Result>(wins.size(), 1);
    std::ranges::for_each(std::views::iota(usize{0}, wins.size()), [&](const usize card) {
        std::ranges::for_each(
            std::views::iota(card + 1, card + 1 + static_cast<usize>(wins.at(card))),
            [&](const usize next) { copies.at(next) += copies.at(card); }
        );
    });
    return sum(copies);
}

namespace tests {
inline constexpr auto input              = R"(Card 1: 41 48 83 86 17 | 83 86  6 31 17  9 48 53
Card 2: 13 32 20 16 61 | 61 30 68 82 17 32 24 19
Card 3:  1 21 53 59 44 | 69 82 63 72 16 21 14  1
Card 4: 41 92 73 84 69 | 59 84 76 51 58  5 54 83
Card 5: 87 83 26 28 32 | 88 30 70 12 93 22 82 36
Card 6: 31 18 13 56 72 | 74 77 10 23 35 67 36 11
)";
inline constexpr auto expected_result_p1 = Result{13};
inline constexpr auto expected_result_p2 = Result{30};

inline constexpr auto puzzle_expected_p1 = Result{21821};
inline constexpr auto puzzle_expected_p2 = Result{5539496};
} // namespace tests

} // namespace aoc::y2023::day04
