#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2024/inputs/day17.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2024::day17 {

struct Computer {
    std::array<u64, 3> registers; // A, B, C
    std::vector<u64>   program;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Computer {
    const auto values = integers<u64>(input);
    return {
        .registers = {values.at(0), values.at(1), values.at(2)},
        .program   = values | std::views::drop(3) | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto
run(const std::vector<u64>& program,
    std::array<
        u64,
        3> registers) -> std::vector<u64> {
    auto output     = std::vector<u64>{};
    auto ip         = usize{0};
    auto& [a, b, c] = registers;
    repeat_until([&] {
        if (ip + 1 >= program.size()) { return true; }
        const auto opcode   = program.at(ip);
        const auto literal  = program.at(ip + 1);
        const auto combo    = [&] { return literal < 4 ? literal : registers.at(literal - 4); };
        ip                 += 2;
        switch (opcode) {
        case 0: a = a >> combo(); break;
        case 1: b = b ^ literal; break;
        case 2: b = combo() % 8; break;
        case 3:
            if (a != 0) { ip = literal; }
            break;
        case 4:  b = b ^ c; break;
        case 5:  output.push_back(combo() % 8); break;
        case 6:  b = a >> combo(); break;
        default: c = a >> combo(); break;
        }
        return false;
    });
    return output;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    const auto computer = parse_input(input);
    return run(computer.program, computer.registers)
         | std::views::transform([](const u64 value) {
               return std::views::single(static_cast<char>('0' + value));
           })
         | std::views::join_with(',')
         | std::ranges::to<std::string>();
}

// Each output depends on the low bits of A, shifted 3 bits per iteration:
// build A 3 bits at a time, matching the program from its end
// NOLINTBEGIN(misc-no-recursion,bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto lowest_a(
    const Computer& computer,
    const u64       prefix,
    const usize     matched
) -> std::optional<u64> {
    const auto& program = computer.program;
    if (matched == program.size()) { return prefix; }
    const auto tail  = program | std::views::drop(program.size() - matched - 1);
    auto       found = std::optional<u64>{};
    // The boolean only decides whether to stop early: `found` holds the answer
    static_cast<void>(std::ranges::any_of(std::views::iota(u64{0}, u64{8}), [&](const u64 bits) {
        const auto a = (prefix << 3U) | bits;
        if (a == 0) { return false; }
        if (std::ranges::equal(
                run(program, {a, computer.registers.at(1), computer.registers.at(2)}),
                tail
            )) {
            found = lowest_a(computer, a, matched + 1);
        }
        return found.has_value();
    }));
    return found;
}
// NOLINTEND(misc-no-recursion,bugprone-easily-swappable-parameters)

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return static_cast<Result>(lowest_a(parse_input(input), 0, 0).value_or(0));
}

namespace tests {
inline constexpr auto input_p1           = R"(Register A: 729
Register B: 0
Register C: 0

Program: 0,1,5,4,3,0
)";
inline constexpr auto input_p2           = R"(Register A: 2024
Register B: 0
Register C: 0

Program: 0,3,5,4,3,0
)";
inline constexpr auto expected_result_p1 = std::string_view{"4,6,3,5,6,3,5,2,1,0"};
inline constexpr auto expected_result_p2 = Result{117440};

inline constexpr auto puzzle_expected_p1 = std::string_view{"2,3,4,7,5,7,3,0,7"};
inline constexpr auto puzzle_expected_p2 = Result{190384609508367};
} // namespace tests

} // namespace aoc::y2024::day17
