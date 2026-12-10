#pragma once
#include <aoc/iterate.hpp>
#include <aoc2019/inputs/day13.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2019::day13 {

inline constexpr auto block  = i64{2};
inline constexpr auto paddle = i64{3};
inline constexpr auto ball   = i64{4};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::count(
        run_program(input, {}) | std::views::drop(2) | std::views::stride(3),
        block
    );
}

// Final score, the paddle following the ball
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto game     = Intcode{parse_program(input)};
    game.at(0)    = 2;
    auto output   = std::array<i64, 3>{};
    auto received = usize{0};
    auto score    = Result{0};
    auto ball_x   = i64{0};
    auto paddle_x = i64{0};
    repeat_until([&] {
        switch (game.run()) {
        case Intcode::State::halted: return true;
        case Intcode::State::input:  game.push((ball_x > paddle_x) - (ball_x < paddle_x)); break;
        case Intcode::State::output:
            output.at(received++ % 3) = game.output();
            if (received % 3 != 0) { break; }
            if (output.at(0) == -1 and output.at(1) == 0) {
                score = output.at(2);
            } else if (output.at(2) == ball) {
                ball_x = output.at(0);
            } else if (output.at(2) == paddle) {
                paddle_x = output.at(0);
            }
            break;
        }
        return false;
    });
    return score;
}

namespace tests {
// Draws a block then the score; quarters turn its first add into a multiply
inline constexpr auto input              = "1,0,0,20,104,1,104,1,104,2,104,-1,104,0,104,42,99";
inline constexpr auto expected_result_p1 = Result{1};
inline constexpr auto expected_result_p2 = Result{42};

inline constexpr auto puzzle_expected_p1 = Result{251};
inline constexpr auto puzzle_expected_p2 = Result{12779};
} // namespace tests

} // namespace aoc::y2019::day13
