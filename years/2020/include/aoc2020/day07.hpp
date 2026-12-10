#pragma once
#include <aoc/graph.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day07.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2020::day07 {

inline constexpr std::string_view shiny_gold = "shiny gold";

struct Content {
    Result count;
    usize  bag;
};

struct Rules {
    std::vector<std::string_view>     colors;
    std::vector<std::vector<Content>> contents; // indexed like `colors`
};

// Color of "<adjective> <color> bag..."
[[nodiscard]] constexpr auto color_of(const std::string_view text) -> std::string_view {
    return text.substr(0, text.find(" bag"));
}

// "light red bags contain 1 bright white bag, 2 muted yellow bags."
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Rules {
    auto rules = Rules{
        .colors   = lines(input) | std::views::transform(color_of) | std::ranges::to<std::vector>(),
        .contents = {},
    };
    rules.contents
        = lines(input)
        | std::views::transform([&](const std::string_view line) {
              constexpr auto contain = std::string_view{"contain "};
              const auto     list    = line.substr(line.find(contain) + contain.size());
              if (list.starts_with("no")) { return std::vector<Content>{}; }
              return split(list, ',')
                   | std::views::transform([&](const std::string_view item) {
                         const auto content = strip(item);
                         const auto space   = content.find(' ');
                         return Content{
                             .count = parse_integer<Result>(content),
                             .bag   = index_of(rules.colors, color_of(content.substr(space + 1))),
                         };
                     })
                   | std::ranges::to<std::vector>();
          })
        | std::ranges::to<std::vector>();
    return rules;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto rules   = parse_input(input);
    auto       holders = std::vector<std::vector<usize>>(rules.colors.size());
    std::ranges::for_each(std::views::iota(usize{0}, rules.colors.size()), [&](const usize bag) {
        std::ranges::for_each(rules.contents.at(bag), [&](const Content& content) {
            holders.at(content.bag).push_back(bag);
        });
    });
    const auto distances = bfs_distances(
        rules.colors.size(),
        [&](const usize bag) { return std::views::all(holders.at(bag)); },
        index_of(rules.colors, shiny_gold)
    );
    return std::ranges::count_if(distances, [](const i32 distance) { return distance > 0; });
}

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto bags_inside(
    const Rules& rules,
    const usize  bag
) -> Result {
    return std::ranges::fold_left(
        rules.contents.at(bag),
        Result{0},
        [&](const Result total, const Content& content) {
            return total + (content.count * (1 + bags_inside(rules, content.bag)));
        }
    );
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto rules = parse_input(input);
    return bags_inside(rules, index_of(rules.colors, shiny_gold));
}

namespace tests {
inline constexpr auto input = R"(light red bags contain 1 bright white bag, 2 muted yellow bags.
dark orange bags contain 3 bright white bags, 4 muted yellow bags.
bright white bags contain 1 shiny gold bag.
muted yellow bags contain 2 shiny gold bags, 9 faded blue bags.
shiny gold bags contain 1 dark olive bag, 2 vibrant plum bags.
dark olive bags contain 3 faded blue bags, 4 dotted black bags.
vibrant plum bags contain 5 faded blue bags, 6 dotted black bags.
faded blue bags contain no other bags.
dotted black bags contain no other bags.
)";
inline constexpr auto expected_result_p1 = Result{4};
inline constexpr auto expected_result_p2 = Result{32};

inline constexpr auto puzzle_expected_p1 = Result{115};
inline constexpr auto puzzle_expected_p2 = Result{1250};
} // namespace tests

} // namespace aoc::y2020::day07
