#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day02.hpp>

#include <ranges>
#include <string_view>

namespace aoc::y2022::day02 {

// Shapes and outcomes are 0..2: rock, paper, scissors / lose, draw, win
[[nodiscard]] constexpr auto score(
    const Result shape,
    const Result outcome
) noexcept -> Result {
    return shape + 1 + (3 * outcome);
}

template <typename Strategy>
[[nodiscard]] constexpr auto total_score(
    const std::string_view input,
    Strategy               strategy
) -> Result {
    return sum(lines(input) | std::views::transform([&](const std::string_view line) {
                   return strategy(Result{line.at(0) - 'A'}, Result{line.at(2) - 'X'});
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return total_score(input, [](const Result opponent, const Result shape) {
        return score(shape, (shape - opponent + 4) % 3);
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return total_score(input, [](const Result opponent, const Result outcome) {
        return score((opponent + outcome + 2) % 3, outcome);
    });
}

namespace tests {
inline constexpr auto input              = R"(A Y
B X
C Z
)";
inline constexpr auto expected_result_p1 = Result{15};
inline constexpr auto expected_result_p2 = Result{12};

inline constexpr auto puzzle_expected_p1 = Result{13268};
inline constexpr auto puzzle_expected_p2 = Result{15508};
} // namespace tests

} // namespace aoc::y2022::day02
