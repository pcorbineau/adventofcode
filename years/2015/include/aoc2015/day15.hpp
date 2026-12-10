#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day15.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day15 {

inline constexpr Result teaspoons = 100;
inline constexpr usize  scores    = 4;

// capacity, durability, flavor, texture, calories
using Properties = std::array<Result, scores + 1>;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Properties> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               auto properties = Properties{};
               std::ranges::copy(
                   split(line, ' ')
                       | std::views::drop(2)
                       | std::views::stride(2)
                       | to_integer<Result>,
                   properties.begin()
               );
               return properties;
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto score(const Properties& totals) -> Result {
    return product(
        totals | std::views::take(scores) | std::views::transform([](const Result total) {
            return std::max(Result{0}, total);
        })
    );
}

// Best score of the recipes completing `totals` with ingredients from `next`
// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto best_score(
    const std::vector<Properties>& ingredients,
    const usize                    next,
    const Result                   remaining,
    const Properties&              totals,
    const std::optional<Result>    calories
) -> Result {
    const auto add = [&](const Result spoons) {
        auto sums = totals;
        std::ranges::transform(
            sums,
            ingredients.at(next),
            sums.begin(),
            [&](const Result total, const Result value) { return total + (spoons * value); }
        );
        return sums;
    };
    if (next + 1 == ingredients.size()) {
        const auto final_totals = add(remaining);
        if (calories and final_totals.back() != *calories) { return 0; }
        return score(final_totals);
    }
    return std::ranges::max(
        std::views::iota(Result{0}, remaining + 1)
        | std::views::transform([&](const Result spoons) {
              return best_score(ingredients, next + 1, remaining - spoons, add(spoons), calories);
          })
    );
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return best_score(parse_input(input), 0, teaspoons, {}, std::nullopt);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return best_score(parse_input(input), 0, teaspoons, {}, 500);
}

namespace tests {
inline constexpr auto input
    = R"(Butterscotch: capacity -1, durability -2, flavor 6, texture 3, calories 8
Cinnamon: capacity 2, durability 3, flavor -2, texture -1, calories 3
)";
inline constexpr auto expected_result_p1 = Result{62842880};
inline constexpr auto expected_result_p2 = Result{57600000};

inline constexpr auto puzzle_expected_p1 = Result{13882464};
inline constexpr auto puzzle_expected_p2 = Result{11171160};
} // namespace tests

} // namespace aoc::y2015::day15
