#pragma once
#include <aoc/permutations.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day13.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day13 {

// Best total happiness change; `guests` beyond those of the input are neutral
[[nodiscard]] constexpr auto best_seating(
    const std::string_view input,
    const usize            extra_guests
) -> Result {
    const auto rules
        = lines(input)
        | std::views::transform([](const std::string_view line) {
              return split(line.substr(0, line.size() - 1), ' ') | std::ranges::to<std::vector>();
          })
        | std::ranges::to<std::vector>();
    auto names = rules
               | std::views::transform([](const auto& words) { return words.at(0); })
               | std::ranges::to<std::vector>();
    std::ranges::sort(names);
    names.erase(std::ranges::unique(names).begin(), names.end());

    const auto count     = names.size() + extra_guests;
    auto       happiness = std::vector<Result>(count * count);
    // "Alice would gain 54 happiness units by sitting next to Bob."
    std::ranges::for_each(rules, [&](const auto& words) {
        const auto units = parse_integer<Result>(words.at(3));
        happiness.at((index_of(names, words.at(0)) * count) + index_of(names, words.at(10)))
            = words.at(2) == "gain" ? units : -units;
    });
    const auto pair = [&](const usize lhs, const usize rhs) {
        return happiness.at((lhs * count) + rhs) + happiness.at((rhs * count) + lhs);
    };

    // Seating is circular: the first guest stays in place
    auto best = Result{0};
    std::ranges::for_each(
        permutations(std::views::iota(usize{1}, count) | std::ranges::to<std::vector>()),
        [&](const auto& others) {
            const auto total = sum(others | std::views::pairwise_transform(pair))
                             + pair(0, others.front())
                             + pair(others.back(), 0);
            best = std::max(best, total);
        }
    );
    return best;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return best_seating(input, 0);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return best_seating(input, 1);
}

namespace tests {
inline constexpr auto input = R"(Alice would gain 54 happiness units by sitting next to Bob.
Alice would lose 79 happiness units by sitting next to Carol.
Alice would lose 2 happiness units by sitting next to David.
Bob would gain 83 happiness units by sitting next to Alice.
Bob would lose 7 happiness units by sitting next to Carol.
Bob would lose 63 happiness units by sitting next to David.
Carol would lose 62 happiness units by sitting next to Alice.
Carol would gain 60 happiness units by sitting next to Bob.
Carol would gain 55 happiness units by sitting next to David.
David would gain 46 happiness units by sitting next to Alice.
David would lose 7 happiness units by sitting next to Bob.
David would gain 41 happiness units by sitting next to Carol.
)";
inline constexpr auto expected_result_p1 = Result{330};
inline constexpr auto expected_result_p2 = Result{286};

inline constexpr auto puzzle_expected_p1 = Result{664};
inline constexpr auto puzzle_expected_p2 = Result{640};
} // namespace tests

} // namespace aoc::y2015::day13
