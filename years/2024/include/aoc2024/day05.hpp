#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day05.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day05 {

using Update = std::vector<usize>;

struct Manual {
    std::vector<bool>   before; // [a * 100 + b]: a must be printed before b
    std::vector<Update> updates;
};

inline constexpr auto pages = usize{100};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Manual {
    auto manual = Manual{.before = std::vector<bool>(pages * pages), .updates = {}};
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        if (line.contains('|')) {
            manual.before.at(
                (parse_integer<usize>(line) * pages)
                + parse_integer<usize>(line.substr(line.find('|') + 1))
            ) = true;
        } else {
            manual.updates.push_back(
                split(line, ',') | to_integer<usize> | std::ranges::to<std::vector>()
            );
        }
    });
    return manual;
}

[[nodiscard]] constexpr auto ordered(const Manual& manual) {
    return [&](const usize a, const usize b) { return manual.before.at((a * pages) + b); };
}

[[nodiscard]] constexpr auto middle(const Update& update) -> Result {
    return static_cast<Result>(update.at(update.size() / 2));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto manual = parse_input(input);
    return sum(
        manual.updates
        | std::views::filter([&](const Update& update) {
              return std::ranges::is_sorted(update, ordered(manual));
          })
        | std::views::transform(middle)
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto manual = parse_input(input);
    return sum(
        manual.updates
        | std::views::filter([&](const Update& update) {
              return not std::ranges::is_sorted(update, ordered(manual));
          })
        | std::views::transform([&](Update update) {
              std::ranges::sort(update, ordered(manual));
              return middle(update);
          })
    );
}

namespace tests {
inline constexpr auto input              = R"(47|53
97|13
97|61
97|47
75|29
61|13
75|53
29|13
97|29
53|29
61|53
97|53
61|29
47|13
75|47
97|75
47|61
75|61
47|29
75|13
53|13

75,47,61,53,29
97,61,53,29,13
75,29,13
75,97,47,61,53
61,13,29
97,13,75,29,47
)";
inline constexpr auto expected_result_p1 = Result{143};
inline constexpr auto expected_result_p2 = Result{123};

inline constexpr auto puzzle_expected_p1 = Result{5166};
inline constexpr auto puzzle_expected_p2 = Result{4679};
} // namespace tests

} // namespace aoc::y2024::day05
