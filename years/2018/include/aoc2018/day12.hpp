#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day12.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>

namespace aoc::y2018::day12 {

// Plant of each 5-pot pattern, pattern bit 4 being the leftmost pot
using Rules = std::array<bool, 32>;

// Pots from the first to the last plant
struct Row {
    std::string pots;
    Result      first; // number of the first pot

    [[nodiscard]] constexpr auto plant_sum() const -> Result {
        return sum(
            std::views::iota(Result{0}, std::ssize(pots))
            | std::views::filter([this](const Result pot) {
                  return pots.at(static_cast<usize>(pot)) == '#';
              })
            | std::views::transform([this](const Result pot) { return first + pot; })
        );
    }
};

struct Tunnel {
    Row   row;
    Rules rules{};
};

[[nodiscard]] constexpr auto pattern_of(const std::string_view pots) -> usize {
    return std::ranges::fold_left(pots, usize{0}, [](const usize acc, const char pot) {
        return (acc << 1U) | (pot == '#' ? 1U : 0U);
    });
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Tunnel {
    auto rules = Rules{};
    std::ranges::for_each(lines(input) | std::views::drop(1), [&](const std::string_view rule) {
        rules.at(pattern_of(rule.substr(0, rule.find(' ')))) = rule.back() == '#';
    });
    constexpr auto header = std::string_view{"initial state: "};
    return {
        .row   = {.pots = std::string{(*lines(input).begin()).substr(header.size())}, .first = 0},
        .rules = rules,
    };
}

[[nodiscard]] constexpr auto next_generation(
    const Row&   row,
    const Rules& rules
) -> Row {
    const auto padded = "...." + row.pots + "....";
    const auto pots
        = padded
        | std::views::slide(5)
        | std::views::transform([&](const auto window) {
              return rules.at(pattern_of(std::string_view{window.begin(), window.end()})) ? '#'
                                                                                          : '.';
          })
        | std::ranges::to<std::string>();
    const auto first = pots.find('#');
    return {
        .pots  = pots.substr(first, pots.rfind('#') - first + 1),
        .first = row.first - 2 + static_cast<Result>(first),
    };
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto tunnel = parse_input(input);
    auto       row    = tunnel.row;
    std::ranges::for_each(std::views::iota(0, 20), [&](int) {
        row = next_generation(row, tunnel.rules);
    });
    return row.plant_sum();
}

// The pattern ends up moving at a constant speed
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto generations = Result{50'000'000'000};
    const auto     tunnel      = parse_input(input);
    auto           row         = tunnel.row;
    auto           generation  = Result{0};
    auto           shift       = Result{0};
    repeat_until([&] {
        const auto next = next_generation(row, tunnel.rules);
        shift           = next.first - row.first;
        ++generation;
        const auto stable = next.pots == row.pots;
        row               = next;
        return stable;
    });
    const auto plants = std::ranges::count(row.pots, '#');
    return row.plant_sum() + ((generations - generation) * shift * plants);
}

namespace tests {
inline constexpr auto input              = R"(initial state: #..#.#..##......###...###

...## => #
..#.. => #
.#... => #
.#.#. => #
.#.## => #
.##.. => #
.#### => #
#.#.# => #
#.### => #
##.#. => #
##.## => #
###.. => #
###.# => #
####. => #
)";
inline constexpr auto expected_result_p1 = Result{325};
inline constexpr auto expected_result_p2 = Result{999999999374};

inline constexpr auto puzzle_expected_p1 = Result{2542};
inline constexpr auto puzzle_expected_p2 = Result{2550000000883};
} // namespace tests

} // namespace aoc::y2018::day12
