#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day23.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day23 {

struct Operand {
    bool   is_register;
    usize  name;
    Result value;
};

[[nodiscard]] constexpr auto parse_operand(const std::string_view text) -> Operand {
    const auto is_register = text.front() >= 'a' and text.front() <= 'h';
    return {
        .is_register = is_register,
        .name        = is_register ? static_cast<usize>(text.front() - 'a') : 0,
        .value       = is_register ? 0 : parse_integer<Result>(text),
    };
}

struct Instruction {
    std::string_view operation;
    Operand          x;
    Operand          y;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Instruction> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto words = split(line, ' ') | std::ranges::to<std::vector>();
               return Instruction{
                   .operation = words.at(0),
                   .x         = parse_operand(words.at(1)),
                   .y         = parse_operand(words.at(2)),
               };
           })
         | std::ranges::to<std::vector>();
}

struct Coprocessor {
    std::array<Result, 8> registers{};
    isize                 counter{};
    Result                multiplications{};

    [[nodiscard]] constexpr auto value(const Operand operand) const -> Result {
        return operand.is_register ? registers.at(operand.name) : operand.value;
    }

    // Runs until the counter reaches `stop` or leaves the program
    constexpr auto
    run(const std::vector<Instruction>& code,
        const isize                     stop) -> void {
        repeat_until([&] {
            const auto& instruction = code.at(static_cast<usize>(counter));
            auto&       x           = registers.at(instruction.x.name);
            const auto  y           = value(instruction.y);
            if (instruction.operation == "set") {
                x = y;
            } else if (instruction.operation == "sub") {
                x -= y;
            } else if (instruction.operation == "mul") {
                x *= y;
                ++multiplications;
            } else if (value(instruction.x) != 0) {
                counter += y - 1;
            }
            ++counter;
            return counter == stop or counter < 0 or counter >= std::ssize(code);
        });
    }
};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto cpu = Coprocessor{};
    cpu.run(parse_input(input), -1);
    return cpu.multiplications;
}

// The program counts the composite numbers among b, b + step, ..., c: run its
// set-up to get b and c, then count them directly
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto setup = isize{8};
    const auto     code  = parse_input(input);
    auto           cpu   = Coprocessor{};
    cpu.registers.at(0)  = 1;
    cpu.run(code, setup);
    const auto first = cpu.registers.at(1);
    const auto last  = cpu.registers.at(2);
    const auto step  = -code.at(code.size() - 2).y.value;
    return static_cast<Result>(std::ranges::count_if(
        std::views::iota(Result{0}, ((last - first) / step) + 1),
        [&](const Result index) {
            const auto number = first + (index * step);
            return std::ranges::any_of(
                std::views::iota(Result{2})
                    | std::views::take_while([number](const Result d) { return d * d <= number; }),
                [number](const Result d) { return number % d == 0; }
            );
        }
    ));
}

namespace tests {
inline constexpr auto puzzle_expected_p1 = Result{6241};
inline constexpr auto puzzle_expected_p2 = Result{909};
} // namespace tests

} // namespace aoc::y2017::day23
