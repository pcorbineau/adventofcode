#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2021/inputs/day21.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day21 {

struct Start {
    Result first;
    Result second;
};

[[nodiscard]] constexpr auto parse_start(const std::string_view input) -> Start {
    const auto values = lines(input)
                      | std::views::transform([](const std::string_view line) {
                            return integers<Result>(line.substr(line.find(':'))).front();
                        })
                      | std::ranges::to<std::vector>();
    return {.first = values.at(0), .second = values.at(1)};
}

[[nodiscard]] constexpr auto advance(
    const Result position,
    const Result steps
) noexcept -> Result {
    return ((position + steps - 1) % 10) + 1;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto start     = parse_start(input);
    auto       positions = std::array{start.first, start.second};
    auto       scores    = std::array<Result, 2>{};
    auto       rolls     = Result{0};
    repeat_until([&] {
        const auto player     = static_cast<usize>((rolls / 3) % 2);
        // The deterministic die rolls r+1, r+2, r+3 (mod 100)
        const auto moved      = (3 * (rolls % 100)) + 6;
        rolls                += 3;
        positions.at(player)  = advance(positions.at(player), moved);
        scores.at(player)    += positions.at(player);
        return scores.at(player) >= 1000;
    });
    return std::ranges::min(scores) * rolls;
}

// Number of ways three Dirac rolls sum to 3..9
inline constexpr auto roll_ways = std::array<Result, 7>{1, 3, 6, 7, 6, 3, 1};

struct Wins {
    Result current;
    Result other;
};

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto start = parse_start(input);
    // Wins of the player to move, memoised on (positions, scores)
    auto       memo = std::vector<Wins>(usize{10} * 10 * 21 * 21, Wins{.current = -1, .other = -1});
    const auto wins = [&](this const auto& self,
                          const Result     position,
                          const Result     other_position,
                          const Result     score,
                          const Result     other_score) -> Wins {
        auto& cached = memo.at(
            static_cast<usize>(
                (((((((position - 1) * 10) + other_position - 1) * 21) + score) * 21) + other_score)
            )
        );
        if (cached.current < 0) {
            cached = std::ranges::fold_left(
                std::views::iota(usize{0}, roll_ways.size()),
                Wins{.current = 0, .other = 0},
                [&](const Wins total, const usize roll) {
                    const auto next = advance(position, static_cast<Result>(roll) + 3);
                    const auto ways = roll_ways.at(roll);
                    if (score + next >= 21) {
                        return Wins{.current = total.current + ways, .other = total.other};
                    }
                    const auto after = self(other_position, next, other_score, score + next);
                    return Wins{
                        .current = total.current + (ways * after.other),
                        .other   = total.other + (ways * after.current),
                    };
                }
            );
        }
        return cached;
    };
    const auto result = wins(start.first, start.second, 0, 0);
    return std::max(result.current, result.other);
}
// NOLINTEND(misc-no-recursion)

namespace tests {
inline constexpr auto input              = R"(Player 1 starting position: 4
Player 2 starting position: 8
)";
inline constexpr auto expected_result_p1 = Result{739785};
inline constexpr auto expected_result_p2 = Result{444356092776315};

inline constexpr auto puzzle_expected_p1 = Result{913560};
inline constexpr auto puzzle_expected_p2 = Result{110271560863819};
} // namespace tests

} // namespace aoc::y2021::day21
