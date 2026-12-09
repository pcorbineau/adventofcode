#pragma once
#include <aoc/core.hpp>
#include <aoc2017/inputs/day07.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2017::day07 {

struct Program {
    std::string_view              name;
    Result                        weight;
    std::vector<std::string_view> children;
};

// "name (weight) -> child, child"
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Program> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto arrow = line.find(" -> ");
               return Program{
                   .name     = line.substr(0, line.find(' ')),
                   .weight   = parse_integer<Result>(line.substr(line.find('(') + 1)),
                   .children = arrow == std::string_view::npos
                                 ? std::vector<std::string_view>{}
                                 : split(line.substr(arrow + 4), ',')
                                       | std::views::transform(strip)
                                       | std::ranges::to<std::vector>(),
               };
           })
         | std::ranges::to<std::vector>();
}

struct Tower {
    std::vector<Program> programs;

    [[nodiscard]] constexpr auto at(const std::string_view name) const -> const Program& {
        return *std::ranges::find(programs, name, &Program::name);
    }

    [[nodiscard]] constexpr auto bottom() const -> std::string_view {
        const auto children = programs
                            | std::views::transform(&Program::children)
                            | std::views::join
                            | std::ranges::to<std::vector>();
        return std::ranges::find_if(
                   programs,
                   [&](const Program& program) {
                       return std::ranges::find(children, program.name) == children.end();
                   }
        )->name;
    }

    [[nodiscard]] constexpr auto total_weight(const std::string_view name) const -> Result {
        const auto& program = at(name);
        return program.weight
             + sum(program.children | std::views::transform([this](const std::string_view child) {
                       return total_weight(child);
                   }));
    }

    // Child whose tower weighs differently from its siblings, if any
    [[nodiscard]] constexpr auto odd_child(const std::string_view name) const -> std::string_view {
        const auto& children = at(name).children;
        const auto  weights  = children
                           | std::views::transform([this](const std::string_view child) {
                                 return total_weight(child);
                             })
                           | std::ranges::to<std::vector>();
        const auto odd = std::ranges::find_if(weights, [&](const Result weight) {
            return std::ranges::count(weights, weight) == 1;
        });
        return odd == weights.end() or weights.size() < 3
                 ? std::string_view{}
                 : children.at(static_cast<usize>(odd - weights.begin()));
    }

    // Weight `name` should have, its tower being `excess` too heavy
    [[nodiscard]] constexpr auto fixed_weight(
        const std::string_view name,
        const Result           excess
    ) const -> Result {
        const auto odd = odd_child(name);
        return odd.empty() ? at(name).weight - excess : fixed_weight(odd, excess);
    }
};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return std::string{Tower{parse_input(input)}.bottom()};
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto tower  = Tower{parse_input(input)};
    const auto bottom = tower.bottom();
    const auto odd    = tower.odd_child(bottom);
    const auto sibling
        = *std::ranges::find_if(tower.at(bottom).children, [&](const std::string_view child) {
              return child != odd;
          });
    return tower.fixed_weight(odd, tower.total_weight(odd) - tower.total_weight(sibling));
}

namespace tests {
inline constexpr auto input              = "pbga (66)\n"
                                           "xhth (57)\n"
                                           "ebii (61)\n"
                                           "havc (66)\n"
                                           "ktlj (57)\n"
                                           "fwft (72) -> ktlj, cntj, xhth\n"
                                           "qoyq (66)\n"
                                           "padx (45) -> pbga, havc, qoyq\n"
                                           "tknk (41) -> ugml, padx, fwft\n"
                                           "jptl (61)\n"
                                           "ugml (68) -> gyxo, ebii, jptl\n"
                                           "gyxo (61)\n"
                                           "cntj (57)\n";
inline constexpr auto expected_result_p1 = "tknk";
inline constexpr auto expected_result_p2 = Result{60};

inline constexpr auto puzzle_expected_p1 = "cyrupz";
inline constexpr auto puzzle_expected_p2 = Result{193};
} // namespace tests

} // namespace aoc::y2017::day07
