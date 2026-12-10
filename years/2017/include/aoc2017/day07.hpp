#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day07.hpp>

#include <algorithm>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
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
    std::vector<Program>            programs;
    std::vector<std::vector<usize>> children;
    std::vector<Result>             totals; // weight of each program with everything above it

    constexpr explicit Tower(std::vector<Program> parsed)
        : programs{std::move(parsed)},
          children{
              programs | std::views::transform([this](const Program& program) {
                  return program.children
                       | std::views::transform([this](const std::string_view child) {
                             return aoc::index_of(
                                 programs | std::views::transform(&Program::name),
                                 child
                             );
                         })
                       | std::ranges::to<std::vector>();
              }) | std::ranges::to<std::vector>(),
          },
          totals(
              programs.size(),
              0
          ) {
        // Fill the totals from the top, a program once all its children are known
        repeat_until([this] {
            std::ranges::for_each(
                std::views::iota(usize{0}, programs.size()),
                [this](const usize index) {
                    const auto weights = child_totals(index);
                    if (totals.at(index) == 0 and not std::ranges::contains(weights, 0)) {
                        totals.at(index) = programs.at(index).weight + sum(weights);
                    }
                }
            );
            return not std::ranges::contains(totals, 0);
        });
    }

    [[nodiscard]] constexpr auto child_totals(const usize index) const -> std::vector<Result> {
        return children.at(index)
             | std::views::transform([this](const usize child) { return totals.at(child); })
             | std::ranges::to<std::vector>();
    }

    [[nodiscard]] constexpr auto bottom() const -> usize {
        return static_cast<usize>(std::ranges::max_element(totals) - totals.begin());
    }

    // Child whose tower weighs differently from its siblings, if any
    [[nodiscard]] constexpr auto odd_child(const usize index) const -> std::optional<usize> {
        const auto weights = child_totals(index);
        const auto odd     = std::ranges::find_if(weights, [&](const Result weight) {
            return std::ranges::count(weights, weight) == 1;
        });
        if (odd == weights.end() or weights.size() < 3) { return std::nullopt; }
        return children.at(index).at(static_cast<usize>(odd - weights.begin()));
    }
};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    const auto tower = Tower{parse_input(input)};
    return std::string{tower.programs.at(tower.bottom()).name};
}

// Climbs the unbalanced towers up to the program of wrong weight
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto tower   = Tower{parse_input(input)};
    const auto bottom  = tower.bottom();
    auto       wrong   = tower.odd_child(bottom).value_or(bottom);
    const auto weights = tower.child_totals(bottom);
    const auto excess
        = tower.totals.at(wrong) - *std::ranges::find_if(weights, [&](const Result weight) {
              return weight != tower.totals.at(wrong);
          });
    repeat_until([&] {
        const auto odd = tower.odd_child(wrong);
        wrong          = odd.value_or(wrong);
        return not odd.has_value();
    });
    return tower.programs.at(wrong).weight - excess;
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
