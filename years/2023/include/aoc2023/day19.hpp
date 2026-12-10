#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day19.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2023::day19 {

using Part = std::array<Result, 4>;

struct Rule {
    usize            category;   // Index in "xmas"
    char             comparison; // '<', '>', or 0 when unconditional
    Result           value;
    std::string_view target;
};

struct Workflow {
    std::string_view  name;
    std::vector<Rule> rules;
};

struct System {
    std::vector<Workflow> workflows; // Sorted by name
    std::vector<Part>     parts;
};

[[nodiscard]] constexpr auto parse_rule(const std::string_view rule) -> Rule {
    const auto colon = rule.find(':');
    if (colon == std::string_view::npos) {
        return {.category = 0, .comparison = 0, .value = 0, .target = rule};
    }
    return {
        .category   = index_of(std::string_view{"xmas"}, rule.front()),
        .comparison = rule.at(1),
        .value      = parse_integer<Result>(rule.substr(2)),
        .target     = rule.substr(colon + 1),
    };
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> System {
    const auto separator = input.find("\n\n");
    auto       workflows = lines(input.substr(0, separator))
                   | std::views::transform([](const std::string_view line) {
                         const auto brace = line.find('{');
                         return Workflow{
                             .name  = line.substr(0, brace),
                             .rules = split(line.substr(brace + 1, line.size() - brace - 2), ',')
                                    | std::views::transform(parse_rule)
                                    | std::ranges::to<std::vector>(),
                         };
                     })
                   | std::ranges::to<std::vector>();
    std::ranges::sort(workflows, {}, &Workflow::name);
    return {
        .workflows = std::move(workflows),
        .parts     = lines(input.substr(separator))
               | std::views::transform([](const std::string_view line) {
                     auto part = Part{};
                     std::ranges::copy(
                         split(line.substr(1, line.size() - 2), ',')
                             | std::views::transform([](const std::string_view rating) {
                                   return parse_integer<Result>(rating.substr(2));
                               }),
                         part.begin()
                     );
                     return part;
                 })
               | std::ranges::to<std::vector>(),
    };
}

// Inclusive bounds of each category
using Ratings = std::array<std::array<Result, 2>, 4>;

// NOLINTBEGIN(misc-no-recursion)
// Number of combinations within `ratings` accepted from workflow `name`
[[nodiscard]] constexpr auto accepted(
    const System&          system,
    const std::string_view name,
    Ratings                ratings
) -> Result {
    if (name == "R") { return 0; }
    if (name == "A") {
        return product(ratings | std::views::transform([](const auto& bounds) {
                           return std::max(Result{0}, bounds.at(1) - bounds.at(0) + 1);
                       }));
    }
    const auto& workflow = *std::ranges::lower_bound(system.workflows, name, {}, &Workflow::name);
    return std::ranges::fold_left(
        workflow.rules | std::views::transform([&](const Rule& rule) {
            if (rule.comparison == 0) { return accepted(system, rule.target, ratings); }
            auto  matching = ratings;
            auto& bounds   = ratings.at(rule.category);
            auto& matched  = matching.at(rule.category);
            if (rule.comparison == '<') {
                matched.at(1) = std::min(matched.at(1), rule.value - 1);
                bounds.at(0)  = std::max(bounds.at(0), rule.value);
            } else {
                matched.at(0) = std::max(matched.at(0), rule.value + 1);
                bounds.at(1)  = std::min(bounds.at(1), rule.value);
            }
            return accepted(system, rule.target, matching);
        }),
        Result{0},
        std::plus{}
    );
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto system = parse_input(input);
    return sum(
        system.parts
        | std::views::filter([&](const Part& part) {
              auto ratings = Ratings{};
              std::ranges::transform(part, ratings.begin(), [](const Result r) {
                  return std::array{r, r};
              });
              return accepted(system, "in", ratings) == 1;
          })
        | std::views::transform([](const Part& part) { return sum(part); })
    );
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto full = std::array<Result, 2>{1, 4000};
    return accepted(parse_input(input), "in", {full, full, full, full});
}

namespace tests {
inline constexpr auto input              = R"(px{a<2006:qkq,m>2090:A,rfg}
pv{a>1716:R,A}
lnx{m>1548:A,A}
rfg{s<537:gd,x>2440:R,A}
qs{s>3448:A,lnx}
qkq{x<1416:A,crn}
crn{x>2662:A,R}
in{s<1351:px,qqz}
qqz{s>2770:qs,m<1801:hdj,R}
gd{a>3333:R,R}
hdj{m>838:A,pv}

{x=787,m=2655,a=1222,s=2876}
{x=1679,m=44,a=2067,s=496}
{x=2036,m=264,a=79,s=2244}
{x=2461,m=1339,a=466,s=291}
{x=2127,m=1623,a=2188,s=1013}
)";
inline constexpr auto expected_result_p1 = Result{19114};
inline constexpr auto expected_result_p2 = Result{167409079868000};

inline constexpr auto puzzle_expected_p1 = Result{476889};
inline constexpr auto puzzle_expected_p2 = Result{132380153677887};
} // namespace tests

} // namespace aoc::y2023::day19
