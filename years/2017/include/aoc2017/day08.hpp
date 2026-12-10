#pragma once
#include <aoc/text.hpp>
#include <aoc2017/inputs/day08.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2017::day08 {

struct Register {
    std::string_view name;
    Result           value;
};

struct Cpu {
    std::vector<Register> registers;
    Result                highest;

    [[nodiscard]] constexpr auto at(const std::string_view name) -> Result& {
        const auto found = std::ranges::find(registers, name, &Register::name);
        if (found != registers.end()) { return found->value; }
        return registers.emplace_back(Register{.name = name, .value = 0}).value;
    }
};

[[nodiscard]] constexpr auto holds(
    const Result           lhs,
    const std::string_view comparison,
    const Result           rhs
) -> bool {
    if (comparison == "<") { return lhs < rhs; }
    if (comparison == "<=") { return lhs <= rhs; }
    if (comparison == ">") { return lhs > rhs; }
    if (comparison == ">=") { return lhs >= rhs; }
    if (comparison == "==") { return lhs == rhs; }
    return lhs != rhs;
}

// "b inc 5 if a > 1"
[[nodiscard]] constexpr auto run(const std::string_view input) -> Cpu {
    return std::ranges::fold_left(lines(input), Cpu{}, [](Cpu cpu, const std::string_view line) {
        const auto words = split(line, ' ') | std::ranges::to<std::vector>();
        if (holds(cpu.at(words.at(4)), words.at(5), parse_integer<Result>(words.at(6)))) {
            const auto amount  = parse_integer<Result>(words.at(2));
            auto&      value   = cpu.at(words.at(0));
            value             += words.at(1) == "inc" ? amount : -amount;
            cpu.highest        = std::max(cpu.highest, value);
        }
        return cpu;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::max(run(input).registers | std::views::transform(&Register::value));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return run(input).highest;
}

namespace tests {
inline constexpr auto input              = "b inc 5 if a > 1\n"
                                           "a inc 1 if b < 5\n"
                                           "c dec -10 if a >= 1\n"
                                           "c inc -20 if c == 10\n";
inline constexpr auto expected_result_p1 = Result{1};
inline constexpr auto expected_result_p2 = Result{10};

inline constexpr auto puzzle_expected_p1 = Result{4163};
inline constexpr auto puzzle_expected_p2 = Result{5347};
} // namespace tests

} // namespace aoc::y2017::day08
