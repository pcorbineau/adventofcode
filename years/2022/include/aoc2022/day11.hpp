#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day11.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day11 {

struct Monkey {
    std::vector<Result> items;
    bool                multiply;
    Result              operand; // 0: the old value itself
    Result              divisor;
    usize               if_true;
    usize               if_false;

    [[nodiscard]] constexpr auto inspect(const Result worry) const noexcept -> Result {
        const auto value = operand == 0 ? worry : operand;
        return multiply ? worry * value : worry + value;
    }

    [[nodiscard]] constexpr auto target(const Result worry) const noexcept -> usize {
        return worry % divisor == 0 ? if_true : if_false;
    }
};

[[nodiscard]] constexpr auto parse_monkey(const std::string_view block) -> Monkey {
    // "Monkey 0:", "Starting items: 79, 98", "Operation: new = old * 19",
    // "Test: divisible by 23", "If true: throw to monkey 2", "If false: throw to monkey 3"
    constexpr auto old       = std::string_view{"old "};
    const auto     rows      = lines(block) | std::ranges::to<std::vector>();
    const auto     operation = rows.at(2).substr(rows.at(2).find(old) + old.size());
    const auto     last      = [&](const usize row) {
        return static_cast<usize>(integers<Result>(rows.at(row)).back());
    };
    return {
        .items    = integers<Result>(rows.at(1)),
        .multiply = operation.front() == '*',
        .operand  = parse_integer<Result>(operation.substr(std::string_view{"* "}.size())),
        .divisor  = static_cast<Result>(last(3)),
        .if_true  = last(4),
        .if_false = last(5),
    };
}

// Items move independently: follow each one through every round
template <typename Relief>
[[nodiscard]] constexpr auto monkey_business(
    const std::string_view input,
    const i32              rounds,
    Relief                 relief
) -> Result {
    const auto monkeys
        = paragraphs(input) | std::views::transform(parse_monkey) | std::ranges::to<std::vector>();
    auto inspections = std::vector<Result>(monkeys.size(), 0);
    std::ranges::for_each(std::views::iota(usize{0}, monkeys.size()), [&](const usize first) {
        std::ranges::for_each(monkeys.at(first).items, [&](Result worry) {
            auto holder = first;
            auto round  = 0;
            repeat_until([&] {
                const auto& monkey = monkeys.at(holder);
                ++inspections.at(holder);
                worry             = relief(monkey.inspect(worry));
                const auto target = monkey.target(worry);
                // A monkey already done this round throws again next round
                if (target < holder) { ++round; }
                holder = target;
                return round == rounds;
            });
        });
    });
    std::ranges::sort(inspections, std::ranges::greater{});
    return inspections.at(0) * inspections.at(1);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return monkey_business(input, 20, [](const Result worry) { return worry / 3; });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    // Divisors are primes: tests still hold modulo their product
    const auto modulus
        = product(paragraphs(input) | std::views::transform([](const std::string_view block) {
                      return parse_monkey(block).divisor;
                  }));
    return monkey_business(input, 10'000, [modulus](const Result worry) {
        return worry % modulus;
    });
}

namespace tests {
inline constexpr auto input              = R"(Monkey 0:
  Starting items: 79, 98
  Operation: new = old * 19
  Test: divisible by 23
    If true: throw to monkey 2
    If false: throw to monkey 3

Monkey 1:
  Starting items: 54, 65, 75, 74
  Operation: new = old + 6
  Test: divisible by 19
    If true: throw to monkey 2
    If false: throw to monkey 0

Monkey 2:
  Starting items: 79, 60, 97
  Operation: new = old * old
  Test: divisible by 13
    If true: throw to monkey 1
    If false: throw to monkey 3

Monkey 3:
  Starting items: 74
  Operation: new = old + 3
  Test: divisible by 17
    If true: throw to monkey 0
    If false: throw to monkey 1
)";
inline constexpr auto expected_result_p1 = Result{10605};
inline constexpr auto expected_result_p2 = Result{2713310158};

inline constexpr auto puzzle_expected_p1 = Result{61005};
inline constexpr auto puzzle_expected_p2 = Result{20567144694};
} // namespace tests

} // namespace aoc::y2022::day11
