#pragma once
#include <aoc/core.hpp>
#include <aoc/paragraphs.hpp>
#include <aoc2021/inputs/day04.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day04 {

inline constexpr auto board_size = usize{5};

struct Win {
    usize  turn;
    Result score;
};

// Turn at which each board wins, and its score
[[nodiscard]] constexpr auto wins(const std::string_view input) -> std::vector<Win> {
    const auto first = input.find('\n');
    const auto draws
        = split(input.substr(0, first), ',') | to_integer<usize> | std::ranges::to<std::vector>();
    auto turn_of = std::array<usize, 100>{};
    std::ranges::for_each(std::views::enumerate(draws), [&](const auto entry) {
        turn_of.at(std::get<1>(entry)) = static_cast<usize>(std::get<0>(entry));
    });

    return paragraphs(input.substr(first))
         | std::views::transform([&](const std::string_view block) {
               const auto cells = split(block, ' ')
                                | std::views::transform([](const std::string_view field) {
                                      return split(field, '\n');
                                  })
                                | std::views::join
                                | to_integer<usize>
                                | std::ranges::to<std::vector>();
               const auto turn_at = [&](const usize row, const usize col) {
                   return turn_of.at(cells.at((row * board_size) + col));
               };
               const auto lines_turns
                   = std::views::iota(usize{0}, board_size)
                   | std::views::transform([&](const usize index) {
                         const auto range = std::views::iota(usize{0}, board_size);
                         return std::min(
                             std::ranges::max(range | std::views::transform([&](const usize col) {
                                                  return turn_at(index, col);
                                              })),
                             std::ranges::max(range | std::views::transform([&](const usize row) {
                                                  return turn_at(row, index);
                                              }))
                         );
                     });
               const auto turn     = std::ranges::min(lines_turns);
               const auto unmarked = sum(cells | std::views::filter([&](const usize cell) {
                                             return turn_of.at(cell) > turn;
                                         }));
               return Win{.turn = turn, .score = unmarked * static_cast<Result>(draws.at(turn))};
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::min(wins(input), {}, &Win::turn).score;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::max(wins(input), {}, &Win::turn).score;
}

namespace tests {
inline constexpr auto input
    = R"(7,4,9,5,11,17,23,2,0,14,21,24,10,16,13,6,15,25,12,22,18,20,8,19,3,26,1

22 13 17 11  0
 8  2 23  4 24
21  9 14 16  7
 6 10  3 18  5
 1 12 20 15 19

 3 15  0  2 22
 9 18 13 17  5
19  8  7 25 23
20 11 10 24  4
14 21 16 12  6

14 21 17 24  4
10 16 15  9 19
18  8 23 26 20
22 11 13  6  5
 2  0 12  3  7
)";
inline constexpr auto expected_result_p1 = Result{4512};
inline constexpr auto expected_result_p2 = Result{1924};

inline constexpr auto puzzle_expected_p1 = Result{35711};
inline constexpr auto puzzle_expected_p2 = Result{5586};
} // namespace tests

} // namespace aoc::y2021::day04
