#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2020/inputs/day21.hpp>

#include <algorithm>
#include <iterator>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2020::day21 {

using Names = std::vector<std::string_view>; // sorted

struct Food {
    Names ingredients;
    Names allergens;
};

[[nodiscard]] constexpr auto sorted(Names names) -> Names {
    std::ranges::sort(names);
    return names;
}

// "a b c (contains dairy, fish)"
[[nodiscard]] constexpr auto parse_food(const std::string_view line) -> Food {
    constexpr auto marker = std::string_view{" (contains "};
    const auto     paren  = line.find(marker);
    const auto     start  = paren + marker.size();
    const auto     list   = line.substr(start, line.size() - start - std::string_view{")"}.size());
    return {
        .ingredients = sorted(split(line.substr(0, paren), ' ') | std::ranges::to<std::vector>()),
        .allergens
        = sorted(split(list, ',') | std::views::transform(strip) | std::ranges::to<std::vector>()),
    };
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Food> {
    return lines(input) | std::views::transform(parse_food) | std::ranges::to<std::vector>();
}

struct Suspects {
    Names              allergens;
    std::vector<Names> ingredients; // that may contain each allergen
};

[[nodiscard]] constexpr auto suspects(const std::vector<Food>& foods) -> Suspects {
    auto allergens = sorted(
        foods
        | std::views::transform(&Food::allergens)
        | std::views::join
        | std::ranges::to<std::vector>()
    );
    const auto duplicates = std::ranges::unique(allergens);
    allergens.erase(duplicates.begin(), duplicates.end());
    auto ingredients = allergens
                     | std::views::transform([&](const std::string_view allergen) {
                           auto containing
                               = foods | std::views::filter([&](const Food& food) {
                                     return std::ranges::binary_search(food.allergens, allergen);
                                 });
                           return std::ranges::fold_left(
                               containing | std::views::drop(1),
                               (*containing.begin()).ingredients,
                               [](const Names& common, const Food& food) {
                                   auto both = Names{};
                                   std::ranges::set_intersection(
                                       common,
                                       food.ingredients,
                                       std::back_inserter(both)
                                   );
                                   return both;
                               }
                           );
                       })
                     | std::ranges::to<std::vector>();
    return {.allergens = std::move(allergens), .ingredients = std::move(ingredients)};
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto foods = parse_input(input);
    const auto dangerous
        = suspects(foods).ingredients | std::views::join | std::ranges::to<std::vector>();
    return std::ranges::count_if(
        foods | std::views::transform(&Food::ingredients) | std::views::join,
        [&](const std::string_view ingredient) {
            return not std::ranges::contains(dangerous, ingredient);
        }
    );
}

// Resolves the allergens whose ingredient is certain, until none is left
[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    auto found     = suspects(parse_input(input));
    auto dangerous = Names(found.allergens.size());
    repeat_until([&] {
        const auto certain = std::ranges::find_if(found.ingredients, [](const Names& names) {
            return names.size() == 1;
        });
        if (certain == found.ingredients.end()) { return true; }
        const auto ingredient                                                 = certain->front();
        dangerous.at(static_cast<usize>(certain - found.ingredients.begin())) = ingredient;
        std::ranges::for_each(found.ingredients, [&](Names& names) {
            std::erase(names, ingredient);
        });
        return false;
    });
    return dangerous | std::views::join_with(',') | std::ranges::to<std::string>();
}

namespace tests {
inline constexpr auto input              = R"(mxmxvkd kfcds sqjhc nhms (contains dairy, fish)
trh fvjkl sbzzf mxmxvkd (contains dairy)
sqjhc fvjkl (contains soy)
sqjhc mxmxvkd sbzzf (contains fish)
)";
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = std::string_view{"mxmxvkd,sqjhc,fvjkl"};

inline constexpr auto puzzle_expected_p1 = Result{2659};
inline constexpr auto puzzle_expected_p2
    = std::string_view{"rcqb,cltx,nrl,qjvvcvz,tsqpn,xhnk,tfqsb,zqzmzl"};
} // namespace tests

} // namespace aoc::y2020::day21
