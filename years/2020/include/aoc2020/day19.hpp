#pragma once
#include <aoc/blocks.hpp>
#include <aoc/core.hpp>
#include <aoc2020/inputs/day19.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day19 {

struct Rule {
    char                            letter; // '\0' unless a literal
    std::vector<std::vector<usize>> alternatives;
};

// "4 1 5", "2 3 | 3 2" or ""a""
[[nodiscard]] constexpr auto parse_body(const std::string_view body) -> Rule {
    if (body.front() == '"') { return {.letter = body.at(1), .alternatives = {}}; }
    return {
        .letter       = '\0',
        .alternatives = split(body, '|')
                      | std::views::transform([](const std::string_view sequence) {
                            return split(sequence, ' ') | to_integer<usize> | std::ranges::to<std::vector>();
                        })
                      | std::ranges::to<std::vector>(),
    };
}

[[nodiscard]] constexpr auto parse_rules(const std::string_view text) -> std::vector<Rule> {
    auto rules = std::vector<Rule>{};
    std::ranges::for_each(lines(text), [&](const std::string_view line) {
        const auto number = parse_integer<usize>(line);
        rules.resize(std::max(rules.size(), number + 1));
        rules.at(number) = parse_body(line.substr(line.find(':') + 2));
    });
    return rules;
}

// Positions where a match of `rule` starting at `start` can end
[[nodiscard]] constexpr auto match_ends(
    const std::vector<Rule>& rules,
    const usize              rule,
    const std::string_view   message,
    const usize              start
) -> std::vector<usize> {
    const auto& [letter, alternatives] = rules.at(rule);
    if (letter != '\0') {
        if (start < message.size() and message.at(start) == letter) { return {start + 1}; }
        return {};
    }
    return alternatives
         | std::views::transform([&](const std::vector<usize>& sequence) {
               return std::ranges::fold_left(
                   sequence,
                   std::vector{start},
                   [&](const std::vector<usize>& starts, const usize part) {
                       return starts
                            | std::views::transform([&](const usize from) {
                                  return match_ends(rules, part, message, from);
                              })
                            | std::views::join
                            | std::ranges::to<std::vector>();
                   }
               );
           })
         | std::views::join
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto count_matches(
    const std::string_view input,
    auto                   patch
) -> Result {
    const auto sections = blocks(input) | std::ranges::to<std::vector>();
    auto       rules    = parse_rules(sections.at(0));
    patch(rules);
    return std::ranges::count_if(lines(sections.at(1)), [&](const std::string_view message) {
        return std::ranges::contains(match_ends(rules, 0, message, 0), message.size());
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_matches(input, [](std::vector<Rule>&) {});
}

// Every rule consumes a letter, so the loops end with the message
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_matches(input, [](std::vector<Rule>& rules) {
        rules.at(8)  = parse_body("42 | 42 8");
        rules.at(11) = parse_body("42 31 | 42 11 31");
    });
}

namespace tests {
inline constexpr auto input              = R"(0: 4 1 5
1: 2 3 | 3 2
2: 4 4 | 5 5
3: 4 5 | 5 4
4: "a"
5: "b"

ababbb
bababa
abbbab
aaabbb
aaaabbb
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto input_p2           = R"(42: 9 14 | 10 1
9: 14 27 | 1 26
10: 23 14 | 28 1
1: "a"
11: 42 31
5: 1 14 | 15 1
19: 14 1 | 14 14
12: 24 14 | 19 1
16: 15 1 | 14 14
31: 14 17 | 1 13
6: 14 14 | 1 14
2: 1 24 | 14 4
0: 8 11
13: 14 3 | 1 12
15: 1 | 14
17: 14 2 | 1 7
23: 25 1 | 22 14
28: 16 1
4: 1 1
20: 14 14 | 1 15
3: 5 14 | 16 1
27: 1 6 | 14 18
14: "b"
21: 14 1 | 1 14
25: 1 1 | 1 14
22: 14 14
8: 42
26: 14 22 | 1 20
18: 15 15
7: 14 5 | 1 21
24: 14 1

abbbbbabbbaaaababbaabbbbabababbbabbbbbbabaaaa
bbabbbbaabaabba
babbbbaabbbbbabbbbbbaabaaabaaa
aaabbbbbbaaaabaababaabababbabaaabbababababaaa
bbbbbbbaaaabbbbaaabbabaaa
bbbababbbbaaaaaaaabbababaaababaabab
ababaaaaaabaaab
ababaaaaabbbaba
baabbaaaabbaaaababbaababb
abbbbabbbbaaaababbbbbbaaaababb
aaaaabbaabaaaaababaa
aaaabbaaaabbaaa
aaaabbaabbaaaaaaabbbabbbaaabbaabaaa
babaaabbbaaabaababbaabababaaab
aabbbbbaabbbaaaaaabbbbbababaaaaabbaaabba
)";
inline constexpr auto expected_result_p1_large = Result{3};
inline constexpr auto expected_result_p2       = Result{12};

inline constexpr auto puzzle_expected_p1 = Result{0};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2020::day19
