#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day06.hpp>

#include <algorithm>
#include <ranges>
#include <span>
#include <string_view>
#include <vector>

namespace aoc::y2015::day06 {

enum class Action : u8 { on, off, toggle };

struct Instruction {
    Action action;
    Result x0;
    Result y0;
    Result x1; // exclusive
    Result y1; // exclusive
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Instruction> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto words  = split(line, ' ') | std::ranges::to<std::vector>();
               auto       action = Action::toggle;
               if (words.at(1) == "on") { action = Action::on; }
               if (words.at(1) == "off") { action = Action::off; }
               const auto from = split(words.at(words.size() - 3), ',')
                               | to_integer<Result>
                               | std::ranges::to<std::vector>();
               const auto to
                   = split(words.back(), ',') | to_integer<Result> | std::ranges::to<std::vector>();
               return Instruction{
                   .action = action,
                   .x0     = from.at(0),
                   .y0     = from.at(1),
                   .x1     = to.at(0) + 1,
                   .y1     = to.at(1) + 1,
               };
           })
         | std::ranges::to<std::vector>();
}

// Sorted distinct bounds of the rectangles
[[nodiscard]] constexpr auto bounds(
    const std::vector<Instruction>& instructions,
    auto                            lower,
    auto                            upper
) -> std::vector<Result> {
    auto values = instructions | std::views::transform(lower) | std::ranges::to<std::vector>();
    std::ranges::copy(instructions | std::views::transform(upper), std::back_inserter(values));
    std::ranges::sort(values);
    values.erase(std::ranges::unique(values).begin(), values.end());
    return values;
}

// Total brightness, `apply(action, brightness)` updating a light.
// Lights are compressed into the blocks delimited by the rectangle bounds.
[[nodiscard]] constexpr auto total_brightness(
    const std::string_view input,
    auto                   apply
) -> Result {
    const auto instructions = parse_input(input);
    const auto xs           = bounds(instructions, &Instruction::x0, &Instruction::x1);
    const auto ys           = bounds(instructions, &Instruction::y0, &Instruction::y1);
    const auto width        = xs.size();
    auto       blocks       = std::vector<Result>(width * ys.size());
    std::ranges::for_each(instructions, [&](const Instruction& instruction) {
        const auto first = index_of(xs, instruction.x0);
        const auto last  = index_of(xs, instruction.x1);
        const auto rows
            = std::views::iota(index_of(ys, instruction.y0), index_of(ys, instruction.y1));
        std::ranges::for_each(rows, [&](const usize row) {
            const auto lights = std::span{blocks}.subspan((row * width) + first, last - first);
            std::ranges::transform(lights, lights.begin(), [&](const Result brightness) {
                return apply(instruction.action, brightness);
            });
        });
    });
    const auto cells = std::views::cartesian_product(
        std::views::iota(usize{0}, ys.size() - 1),
        std::views::iota(usize{0}, width - 1)
    );
    return sum(cells | std::views::transform([&](const auto cell) {
                   const auto [row, column] = cell;
                   return blocks.at((row * width) + column)
                        * (xs.at(column + 1) - xs.at(column))
                        * (ys.at(row + 1) - ys.at(row));
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return total_brightness(input, [](const Action action, const Result lit) -> Result {
        switch (action) {
        case Action::on:  return 1;
        case Action::off: return 0;
        default:          return 1 - lit;
        }
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return total_brightness(input, [](const Action action, const Result brightness) -> Result {
        switch (action) {
        case Action::on:  return brightness + 1;
        case Action::off: return std::max(Result{0}, brightness - 1);
        default:          return brightness + 2;
        }
    });
}

namespace tests {
inline constexpr auto input              = R"(turn on 0,0 through 999,999
toggle 0,0 through 999,0
turn off 499,499 through 500,500
)";
inline constexpr auto expected_result_p1 = Result{998996};
inline constexpr auto expected_result_p2 = Result{1001996};

inline constexpr auto puzzle_expected_p1 = Result{569999};
inline constexpr auto puzzle_expected_p2 = Result{17836115};
} // namespace tests

} // namespace aoc::y2015::day06
