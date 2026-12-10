#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day08.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day08 {

struct Instruction {
    std::string_view operation;
    isize            argument;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Instruction> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto space    = line.find(' ');
               const auto argument = line.substr(space + 1);
               const auto value    = parse_integer<isize>(argument.substr(1));
               return Instruction{
                   .operation = line.substr(0, space),
                   .argument  = argument.front() == '-' ? -value : value,
               };
           })
         | std::ranges::to<std::vector>();
}

struct Run {
    Result accumulator;
    bool   terminated;
};

// Runs until an instruction repeats or the program ends
[[nodiscard]] constexpr auto run(const std::vector<Instruction>& program) -> Run {
    auto   visited     = std::vector<bool>(program.size(), false);
    isize  counter     = 0;
    Result accumulator = 0;
    repeat_until([&] {
        if (counter == std::ssize(program) or visited.at(static_cast<usize>(counter))) {
            return true;
        }
        visited.at(static_cast<usize>(counter)) = true;
        const auto& [operation, argument]       = program.at(static_cast<usize>(counter));
        if (operation == "acc") { accumulator += argument; }
        counter += operation == "jmp" ? argument : 1;
        return false;
    });
    return {.accumulator = accumulator, .terminated = counter == std::ssize(program)};
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return run(parse_input(input)).accumulator;
}

// Swaps one jmp / nop so that the program terminates
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto program = parse_input(input);
    auto       runs    = std::views::iota(usize{0}, program.size())
              | std::views::filter([&](const usize index) {
                    return program.at(index).operation != "acc";
                })
              | std::views::transform([&](const usize index) {
                    auto  patched = program;
                    auto& op      = patched.at(index).operation;
                    op            = op == "jmp" ? "nop" : "jmp";
                    return run(patched);
                })
              | std::views::filter(&Run::terminated);
    return (*runs.begin()).accumulator;
}

namespace tests {
inline constexpr auto input              = R"(nop +0
acc +1
jmp +4
acc +3
jmp -3
acc -99
acc +1
jmp -4
acc +6
)";
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = Result{8};

inline constexpr auto puzzle_expected_p1 = Result{2014};
inline constexpr auto puzzle_expected_p2 = Result{2251};
} // namespace tests

} // namespace aoc::y2020::day08
