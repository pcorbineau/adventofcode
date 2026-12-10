#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day23.hpp>

#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day23 {

struct Instruction {
    std::string_view op;
    usize            reg;
    isize            offset;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Instruction> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               // "jio a, +2"
               constexpr auto op_size = std::string_view{"jio"}.size();
               constexpr auto reg_at  = std::string_view{"jio "}.size();
               const auto     sign    = line.find_first_of("+-");
               return Instruction{
                   .op  = line.substr(0, op_size),
                   .reg = line.at(reg_at) == 'b' ? usize{1} : usize{0},
                   .offset
                   = sign == std::string_view::npos
                       ? 1
                       : parse_integer<isize>(line.substr(sign + (line.at(sign) == '+' ? 1 : 0))),
               };
           })
         | std::ranges::to<std::vector>();
}

// Registers a and b once the program starting with `a` exits
[[nodiscard]] constexpr auto
run(const std::string_view input,
    const u64              a)
    -> std::array<
        u64,
        2> {
    const auto program   = parse_input(input);
    auto       registers = std::array<u64, 2>{a, 0};
    auto       pc        = isize{0};
    repeat_until([&] {
        const auto& [op, reg, offset] = program.at(static_cast<usize>(pc));
        auto& value                   = registers.at(reg);
        auto  jump                    = isize{1};
        if (op == "hlf") {
            value /= 2;
        } else if (op == "tpl") {
            value *= 3;
        } else if (op == "inc") {
            ++value;
        } else if (op == "jmp"
                   or (op == "jie" and value % 2 == 0)
                   or (op == "jio" and value == 1)) {
            jump = offset;
        }
        pc += jump;
        return pc < 0 or pc >= std::ssize(program);
    });
    return registers;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return static_cast<Result>(run(input, 0).at(1));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return static_cast<Result>(run(input, 1).at(1));
}

namespace tests {
inline constexpr auto input      = R"(inc a
jio a, +2
tpl a
inc a
)";
inline constexpr auto expected_a = u64{2};

inline constexpr auto puzzle_expected_p1 = Result{184};
inline constexpr auto puzzle_expected_p2 = Result{231};
} // namespace tests

} // namespace aoc::y2015::day23
