#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2016/inputs/day10.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2016::day10 {

inline constexpr auto max_ids = usize{256};

struct Target {
    bool  is_output;
    usize id;
};

struct Rule {
    Target low;
    Target high;
};

struct Comparison {
    usize bot;
    i64   low;
    i64   high;
};

struct Factory {
    std::vector<std::vector<i64>> bots    = std::vector<std::vector<i64>>(max_ids);
    std::vector<i64>              outputs = std::vector<i64>(max_ids);
    std::vector<Rule>             rules   = std::vector<Rule>(max_ids);
    std::vector<Comparison>       comparisons;

    constexpr auto give(
        const Target target,
        const i64    chip
    ) -> void {
        if (target.is_output) {
            outputs.at(target.id) = chip;
        } else {
            bots.at(target.id).push_back(chip);
        }
    }
};

[[nodiscard]] constexpr auto parse_target(
    const std::string_view kind,
    const std::string_view id
) -> Target {
    return {.is_output = kind == "output", .id = parse_integer<usize>(id)};
}

// Runs every bot until none holds two chips
[[nodiscard]] constexpr auto run(const std::string_view input) -> Factory {
    auto factory = Factory{};
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        // "value 5 goes to bot 2" / "bot 2 gives low to bot 1 and high to bot 0"
        const auto words = split(line, ' ') | std::ranges::to<std::vector>();
        if (words.at(0) == "value") {
            factory.give(
                {.is_output = false, .id = parse_integer<usize>(words.at(5))},
                parse_integer<i64>(words.at(1))
            );
        } else {
            factory.rules.at(parse_integer<usize>(words.at(1))) = {
                .low  = parse_target(words.at(5), words.at(6)),
                .high = parse_target(words.at(10), words.at(11)),
            };
        }
    });
    repeat_until([&] {
        const auto full = std::ranges::find_if(factory.bots, [](const std::vector<i64>& chips) {
            return chips.size() == 2;
        });
        if (full == factory.bots.end()) { return true; }
        const auto bot = static_cast<usize>(std::ranges::distance(factory.bots.begin(), full));
        const auto [low, high] = std::ranges::minmax(*full);
        full->clear();
        factory.comparisons.push_back({.bot = bot, .low = low, .high = high});
        factory.give(factory.rules.at(bot).low, low);
        factory.give(factory.rules.at(bot).high, high);
        return false;
    });
    return factory;
}

[[nodiscard]] constexpr auto bot_comparing(
    const std::string_view input,
    const i64              low,
    const i64              high
) -> Result {
    const auto factory = run(input);
    const auto found = std::ranges::find_if(factory.comparisons, [&](const Comparison& comparison) {
        return comparison.low == low and comparison.high == high;
    });
    return static_cast<Result>(found->bot);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return bot_comparing(input, 17, 61);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return product(run(input).outputs | std::views::take(3));
}

namespace tests {
inline constexpr auto input              = R"(value 5 goes to bot 2
bot 2 gives low to bot 1 and high to bot 0
value 3 goes to bot 1
bot 1 gives low to output 1 and high to bot 0
bot 0 gives low to output 2 and high to output 0
value 2 goes to bot 2
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{30};

inline constexpr auto puzzle_expected_p1 = Result{27};
inline constexpr auto puzzle_expected_p2 = Result{13727};
} // namespace tests

} // namespace aoc::y2016::day10
