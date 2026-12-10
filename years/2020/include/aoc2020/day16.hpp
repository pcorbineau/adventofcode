#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day16.hpp>

#include <algorithm>
#include <bit>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day16 {

using Ticket = std::vector<Result>;

// "name: a-b or c-d"
struct Rule {
    std::string_view name;
    Result           low1;
    Result           high1;
    Result           low2;
    Result           high2;

    [[nodiscard]] constexpr auto accepts(const Result value) const noexcept -> bool {
        return (low1 <= value and value <= high1) or (low2 <= value and value <= high2);
    }
};

struct Notes {
    std::vector<Rule>   rules;
    Ticket              mine;
    std::vector<Ticket> nearby;
};

[[nodiscard]] constexpr auto parse_rule(const std::string_view line) -> Rule {
    constexpr auto separator = std::string_view{" or "};
    const auto     colon     = line.find(':');
    const auto     ranges    = line.substr(colon + std::string_view{": "}.size());
    const auto     first     = ranges.substr(0, ranges.find(separator));
    const auto     second    = ranges.substr(ranges.find(separator) + separator.size());
    return {
        .name  = line.substr(0, colon),
        .low1  = parse_integer<Result>(first),
        .high1 = parse_integer<Result>(first.substr(first.find('-') + 1)),
        .low2  = parse_integer<Result>(second),
        .high2 = parse_integer<Result>(second.substr(second.find('-') + 1)),
    };
}

[[nodiscard]] constexpr auto parse_ticket(const std::string_view line) -> Ticket {
    return split(line, ',') | to_integer<Result> | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Notes {
    const auto sections = paragraphs(input) | std::ranges::to<std::vector>();
    return {
        .rules = lines(sections.at(0))
               | std::views::transform(parse_rule)
               | std::ranges::to<std::vector>(),
        .mine   = parse_ticket(*std::ranges::next(lines(sections.at(1)).begin())),
        .nearby = lines(sections.at(2))
                | std::views::drop(1)
                | std::views::transform(parse_ticket)
                | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto is_valid_value(
    const std::vector<Rule>& rules,
    const Result             value
) -> bool {
    return std::ranges::any_of(rules, [&](const Rule& rule) { return rule.accepts(value); });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto notes = parse_input(input);
    return sum(notes.nearby | std::views::transform([&](const Ticket& ticket) {
                   return sum(ticket | std::views::filter([&](const Result value) {
                                  return not is_valid_value(notes.rules, value);
                              }));
               }));
}

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
// Product of my values for the fields whose name starts with `prefix`
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const std::string_view prefix = "departure"
) -> Result {
    const auto notes = parse_input(input);
    const auto valid = notes.nearby
                     | std::views::filter([&](const Ticket& ticket) {
                           return std::ranges::all_of(ticket, [&](const Result value) {
                               return is_valid_value(notes.rules, value);
                           });
                       })
                     | std::ranges::to<std::vector>();
    // Bit p of candidates[r]: rule r fits position p of every valid ticket
    const auto candidates = notes.rules
                          | std::views::transform([&](const Rule& rule) {
                                return std::ranges::fold_left(
                                    std::views::iota(usize{0}, notes.mine.size()),
                                    u64{0},
                                    [&](const u64 mask, const usize position) {
                                        const auto fits
                                            = std::ranges::all_of(valid, [&](const Ticket& ticket) {
                                                  return rule.accepts(ticket.at(position));
                                              });
                                        return mask | (u64{fits} << position);
                                    }
                                );
                            })
                          | std::ranges::to<std::vector>();
    // Each rule fits exactly one more position than the previous one
    auto order = std::views::iota(usize{0}, notes.rules.size()) | std::ranges::to<std::vector>();
    std::ranges::sort(order, {}, [&](const usize rule) {
        return std::popcount(candidates.at(rule));
    });
    auto taken = u64{0};
    return product(order | std::views::transform([&](const usize rule) {
                       const auto position
                           = static_cast<usize>(std::countr_zero(candidates.at(rule) & ~taken));
                       taken |= u64{1} << position;
                       return notes.rules.at(rule).name.starts_with(prefix)
                                ? notes.mine.at(position)
                                : 1;
                   }));
}
// NOLINTEND(bugprone-easily-swappable-parameters)

namespace tests {
inline constexpr auto input              = R"(class: 1-3 or 5-7
row: 6-11 or 33-44
seat: 13-40 or 45-50

your ticket:
7,1,14

nearby tickets:
7,3,47
40,4,50
55,2,20
38,6,12
)";
inline constexpr auto expected_result_p1 = Result{71};
inline constexpr auto input_p2           = R"(class: 0-1 or 4-19
row: 0-5 or 8-19
seat: 0-13 or 16-19

your ticket:
11,12,13

nearby tickets:
3,9,18
15,1,5
5,14,9
)";
// class 12, row 11, seat 13
inline constexpr auto prefix             = std::string_view{"s"};
inline constexpr auto expected_result_p2 = Result{13};

inline constexpr auto puzzle_expected_p1 = Result{28873};
inline constexpr auto puzzle_expected_p2 = Result{2587271823407};
} // namespace tests

} // namespace aoc::y2020::day16
