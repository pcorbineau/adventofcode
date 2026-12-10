#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day18.hpp>

#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day18 {

struct Operand {
    bool   is_register;
    usize  name;
    Result value;
};

[[nodiscard]] constexpr auto parse_operand(const std::string_view text) -> Operand {
    const auto is_register = text.front() >= 'a' and text.front() <= 'z';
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
                   .y         = words.size() > 2 ? parse_operand(words.at(2)) : Operand{},
               };
           })
         | std::ranges::to<std::vector>();
}

struct Program {
    std::array<Result, 26> registers{};
    isize                  counter{};
    std::vector<Result>    inbox;
    usize                  read{};

    [[nodiscard]] constexpr auto value(const Operand operand) const -> Result {
        return operand.is_register ? registers.at(operand.name) : operand.value;
    }

    [[nodiscard]] constexpr auto running(const std::vector<Instruction>& code) const -> bool {
        return counter >= 0 and counter < std::ssize(code);
    }

    // Executes the arithmetic and jump instructions; false for snd / rcv
    constexpr auto execute(const Instruction& instruction) -> bool {
        auto&      x         = registers.at(instruction.x.name);
        const auto y         = value(instruction.y);
        const auto operation = instruction.operation;
        if (operation == "set") {
            x = y;
        } else if (operation == "add") {
            x += y;
        } else if (operation == "mul") {
            x *= y;
        } else if (operation == "mod") {
            x %= y;
        } else if (operation == "jgz") {
            counter += value(instruction.x) > 0 ? y - 1 : 0;
        } else {
            return false;
        }
        ++counter;
        return true;
    }
};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto code    = parse_input(input);
    auto       program = Program{};
    auto       played  = Result{0};
    repeat_until([&] {
        const auto& instruction = code.at(static_cast<usize>(program.counter));
        if (program.execute(instruction)) { return not program.running(code); }
        ++program.counter;
        if (instruction.operation == "snd") {
            played = program.value(instruction.x);
            return false;
        }
        return program.value(instruction.x) != 0;
    });
    return played;
}

// Runs `program` until it waits for a value or ends; returns the values sent
constexpr auto
run(const std::vector<Instruction>& code,
    Program&                        program) -> std::vector<Result> {
    auto sent = std::vector<Result>{};
    repeat_until([&] {
        if (not program.running(code)) { return true; }
        const auto& instruction = code.at(static_cast<usize>(program.counter));
        if (program.execute(instruction)) { return false; }
        if (instruction.operation == "snd") {
            sent.push_back(program.value(instruction.x));
        } else if (program.read == program.inbox.size()) {
            return true;
        } else {
            program.registers.at(instruction.x.name) = program.inbox.at(program.read++);
        }
        ++program.counter;
        return false;
    });
    return sent;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto pid               = usize{'p' - 'a'};
    const auto     code              = parse_input(input);
    auto           programs          = std::array<Program, 2>{};
    programs.at(1).registers.at(pid) = 1;
    auto sent_by_1                   = Result{0};
    repeat_until([&] {
        const auto from_0 = run(code, programs.at(0));
        programs.at(1).inbox.insert(programs.at(1).inbox.end(), from_0.begin(), from_0.end());
        const auto from_1 = run(code, programs.at(1));
        programs.at(0).inbox.insert(programs.at(0).inbox.end(), from_1.begin(), from_1.end());
        sent_by_1 += std::ssize(from_1);
        return from_0.empty() and from_1.empty();
    });
    return sent_by_1;
}

namespace tests {
inline constexpr auto input_p1           = "set a 1\n"
                                           "add a 2\n"
                                           "mul a a\n"
                                           "mod a 5\n"
                                           "snd a\n"
                                           "set a 0\n"
                                           "rcv a\n"
                                           "jgz a -1\n"
                                           "set a 1\n"
                                           "jgz a -2\n";
inline constexpr auto expected_result_p1 = Result{4};
inline constexpr auto input_p2           = "snd 1\n"
                                           "snd 2\n"
                                           "snd p\n"
                                           "rcv a\n"
                                           "rcv b\n"
                                           "rcv c\n"
                                           "rcv d\n";
inline constexpr auto expected_result_p2 = Result{3};

inline constexpr auto puzzle_expected_p1 = Result{3423};
inline constexpr auto puzzle_expected_p2 = Result{7493};
} // namespace tests

} // namespace aoc::y2017::day18
