#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day07.hpp>

#include <algorithm>
#include <ranges>
#include <span>
#include <string_view>
#include <vector>

namespace aoc::y2024::day07 {

struct Equation {
    Result              target;
    std::vector<Result> numbers;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Equation> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto colon = line.find(':');
               return Equation{
                   .target  = parse_integer<Result>(line),
                   .numbers = split(line.substr(colon + 1), ' ')
                            | to_integer<Result>
                            | std::ranges::to<std::vector>(),
               };
           })
         | std::ranges::to<std::vector>();
}

// Smallest power of 10 above `value`
[[nodiscard]] constexpr auto magnitude(const Result value) -> Result {
    auto power = Result{10};
    repeat_until([&] {
        if (power > value) { return true; }
        power *= 10;
        return false;
    });
    return power;
}

// Undoes the operators from the last number
// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto solvable(
    const Result                  target,
    const std::span<const Result> numbers,
    const bool                    concatenation
) -> bool {
    const auto last = numbers.back();
    if (numbers.size() == 1) { return target == last; }
    const auto rest = numbers.first(numbers.size() - 1);
    if (target % last == 0 and solvable(target / last, rest, concatenation)) { return true; }
    if (concatenation) {
        const auto power = magnitude(last);
        if (target > last
            and (target - last) % power == 0
            and solvable((target - last) / power, rest, concatenation)) {
            return true;
        }
    }
    return target > last and solvable(target - last, rest, concatenation);
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto calibration(
    const std::string_view input,
    const bool             concatenation
) -> Result {
    return sum(
        parse_input(input)
        | std::views::filter([&](const Equation& equation) {
              return solvable(equation.target, equation.numbers, concatenation);
          })
        | std::views::transform(&Equation::target)
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return calibration(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return calibration(input, true);
}

namespace tests {
inline constexpr auto input              = R"(190: 10 19
3267: 81 40 27
83: 17 5
156: 15 6
7290: 6 8 6 15
161011: 16 10 13
192: 17 8 14
21037: 9 7 18 13
292: 11 6 16 20
)";
inline constexpr auto expected_result_p1 = Result{3749};
inline constexpr auto expected_result_p2 = Result{11387};

inline constexpr auto puzzle_expected_p1 = Result{465126289353};
inline constexpr auto puzzle_expected_p2 = Result{70597497486371};
} // namespace tests

} // namespace aoc::y2024::day07
