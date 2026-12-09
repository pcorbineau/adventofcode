#pragma once
#include <aoc/core.hpp>
#include <aoc2021/inputs/day02.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2021::day02 {

struct Submarine {
    Result position{};
    Result depth{};
    Result aim{};
};

struct Command {
    char   direction;
    Result amount;
};

[[nodiscard]] constexpr auto commands(const std::string_view input) {
    return lines(input) | std::views::transform([](const std::string_view line) {
               return Command{
                   .direction = line.front(),
                   .amount    = parse_integer<Result>(line.substr(line.find(' ') + 1)),
               };
           });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto sub = std::ranges::fold_left(
        commands(input),
        Submarine{},
        [](Submarine state, const Command command) {
            switch (command.direction) {
            case 'f': state.position += command.amount; break;
            case 'd': state.depth += command.amount; break;
            default:  state.depth -= command.amount; break;
            }
            return state;
        }
    );
    return sub.position * sub.depth;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto sub = std::ranges::fold_left(
        commands(input),
        Submarine{},
        [](Submarine state, const Command command) {
            switch (command.direction) {
            case 'f':
                state.position += command.amount;
                state.depth    += state.aim * command.amount;
                break;
            case 'd': state.aim += command.amount; break;
            default:  state.aim -= command.amount; break;
            }
            return state;
        }
    );
    return sub.position * sub.depth;
}

namespace tests {
inline constexpr auto input              = R"(forward 5
down 5
forward 8
up 3
down 8
forward 2
)";
inline constexpr auto expected_result_p1 = Result{150};
inline constexpr auto expected_result_p2 = Result{900};

inline constexpr auto puzzle_expected_p1 = Result{1815044};
inline constexpr auto puzzle_expected_p2 = Result{1739283308};
} // namespace tests

} // namespace aoc::y2021::day02
