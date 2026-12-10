#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day18.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day18 {

// Shunting-yard evaluation; `precedence(op)` sets the rules
[[nodiscard]] constexpr auto evaluate(
    const std::string_view expression,
    auto                   precedence
) -> Result {
    auto       values    = std::vector<Result>{};
    auto       operators = std::vector<char>{};
    const auto apply     = [&] {
        const auto rhs = values.back();
        values.pop_back();
        values.back() = operators.back() == '+' ? values.back() + rhs : values.back() * rhs;
        operators.pop_back();
    };
    // Applies the pending operators while `condition(top operator)` holds
    const auto apply_while = [&](auto condition) {
        repeat_until([&] {
            if (operators.empty() or not condition(operators.back())) { return true; }
            apply();
            return false;
        });
    };
    std::ranges::for_each(expression, [&](const char c) {
        if (c >= '0' and c <= '9') {
            values.push_back(c - '0');
        } else if (c == '(') {
            operators.push_back(c);
        } else if (c == ')') {
            apply_while([](const char top) { return top != '('; });
            operators.pop_back();
        } else if (c == '+' or c == '*') {
            apply_while([&](const char top) {
                return top != '(' and precedence(top) >= precedence(c);
            });
            operators.push_back(c);
        }
    });
    apply_while([](char) { return true; });
    return values.back();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(lines(input) | std::views::transform([](const std::string_view line) {
                   return evaluate(line, [](char) { return 0; });
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(lines(input) | std::views::transform([](const std::string_view line) {
                   return evaluate(line, [](const char op) { return op == '+' ? 1 : 0; });
               }));
}

namespace tests {
inline constexpr auto input              = R"(1 + 2 * 3 + 4 * 5 + 6
1 + (2 * 3) + (4 * (5 + 6))
2 * 3 + (4 * 5)
5 + (8 * 3 + 9 + 3 * 4 * 3)
5 * 9 * (7 * 3 * 3 + 9 * 3 + (8 + 6 * 4))
((2 + 4 * 9) * (6 + 9 * 8 + 6) + 6) + 2 + 4 * 2
)";
inline constexpr auto expected_result_p1 = Result{71 + 51 + 26 + 437 + 12240 + 13632};
inline constexpr auto expected_result_p2 = Result{231 + 51 + 46 + 1445 + 669060 + 23340};

inline constexpr auto puzzle_expected_p1 = Result{11076907812171};
inline constexpr auto puzzle_expected_p2 = Result{283729053022731};
} // namespace tests

} // namespace aoc::y2020::day18
