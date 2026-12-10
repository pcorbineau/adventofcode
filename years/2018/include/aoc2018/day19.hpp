#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/elfcode.hpp>
#include <aoc2018/inputs/day19.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day19 {

struct Program {
    usize                    ip_register;
    std::vector<Instruction> instructions;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Program {
    return {
        .ip_register  = static_cast<usize>(integers<Result>(*lines(input).begin()).front()),
        .instructions = lines(input)
                      | std::views::drop(1)
                      | std::views::transform([](const std::string_view line) {
                            const auto values = integers<Result>(line);
                            return Instruction{
                                .opcode = index_of(opcode_names, line.substr(0, line.find(' '))),
                                .a      = values.at(0),
                                .b      = values.at(1),
                                .c      = values.at(2),
                            };
                        })
                      | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto divisor_sum(const Result number) -> Result {
    return sum(
        std::views::iota(Result{1})
        | std::views::take_while([number](const Result d) { return d * d <= number; })
        | std::views::filter([number](const Result d) { return number % d == 0; })
        | std::views::transform([number](const Result d) {
              return d * d == number ? d : d + (number / d);
          })
    );
}

// Register 0 once the program halts. The puzzle programs set up a number, then jump back to
// instruction 1 to sum its divisors the slow way: that sum is computed directly instead.
[[nodiscard]] constexpr auto
run(const std::string_view input,
    const Result           register0) -> Result {
    const auto program   = parse_input(input);
    auto       registers = Registers{register0};
    auto       ip        = usize{0};
    auto       jumped    = false; // back to instruction 1
    repeat_until([&] {
        registers.at(program.ip_register) = static_cast<Result>(ip);
        registers                         = execute(program.instructions.at(ip), registers);
        const auto next = static_cast<usize>(registers.at(program.ip_register) + 1);
        jumped          = next == 1 and ip != 0;
        ip              = next;
        return jumped or ip >= program.instructions.size();
    });
    return jumped ? divisor_sum(std::ranges::max(registers)) : registers.front();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result { return run(input, 0); }

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result { return run(input, 1); }

namespace tests {
inline constexpr auto input              = R"(#ip 0
seti 5 0 1
seti 6 0 2
addi 0 1 0
addr 1 2 3
setr 1 0 0
seti 8 0 4
seti 9 0 5
)";
inline constexpr auto expected_result_p1 = Result{6};

inline constexpr auto puzzle_expected_p1 = Result{1872};
inline constexpr auto puzzle_expected_p2 = Result{18992592};
} // namespace tests

} // namespace aoc::y2018::day19
