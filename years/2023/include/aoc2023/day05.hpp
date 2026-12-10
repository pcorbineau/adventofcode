#pragma once
#include <aoc/text.hpp>
#include <aoc2023/inputs/day05.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2023::day05 {

// Half-open range of ids [first, last)
struct Interval {
    Result first;
    Result last;
};

struct Rule {
    Interval source;
    Result   shift;
};

using Map = std::vector<Rule>;

struct Almanac {
    std::vector<Result> seeds;
    std::vector<Map>    maps;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Almanac {
    const auto separator = input.find("\n\n");
    return {
        .seeds = split(input.substr(input.find(':') + 1, separator), ' ')
               | to_integer<Result>
               | std::ranges::to<std::vector>(),
        .maps = input.substr(separator)
              | std::views::split(std::string_view{"\n\n"})
              | to_string_view
              | remove_empty
              | std::views::transform([](const std::string_view block) {
                    return lines(block)
                         | std::views::drop(1)
                         | std::views::transform([](const std::string_view line) {
                               const auto values = split(line, ' ')
                                                 | to_integer<Result>
                                                 | std::ranges::to<std::vector>();
                               return Rule{
                                   .source
                                   = {.first = values.at(1), .last = values.at(1) + values.at(2)},
                                   .shift = values.at(0) - values.at(1),
                               };
                           })
                         | std::ranges::to<std::vector>();
                })
              | std::ranges::to<std::vector>(),
    };
}

// Images of `intervals` through `map`
[[nodiscard]] constexpr auto apply(
    const Map&            map,
    std::vector<Interval> intervals
) -> std::vector<Interval> {
    auto mapped = std::vector<Interval>{};
    std::ranges::for_each(map, [&](const Rule& rule) {
        auto unmapped = std::vector<Interval>{};
        std::ranges::for_each(intervals, [&](const Interval interval) {
            const auto first = std::max(interval.first, rule.source.first);
            const auto last  = std::min(interval.last, rule.source.last);
            if (first >= last) {
                unmapped.push_back(interval);
                return;
            }
            mapped.push_back({.first = first + rule.shift, .last = last + rule.shift});
            if (interval.first < first) {
                unmapped.push_back({.first = interval.first, .last = first});
            }
            if (last < interval.last) {
                unmapped.push_back({.first = last, .last = interval.last});
            }
        });
        intervals = std::move(unmapped);
    });
    mapped.append_range(intervals);
    return mapped;
}

[[nodiscard]] constexpr auto lowest_location(
    const Almanac&        almanac,
    std::vector<Interval> seeds
) -> Result {
    return std::ranges::min(
        std::ranges::fold_left(
            almanac.maps,
            std::move(seeds),
            [](std::vector<Interval> intervals, const Map& map) {
                return apply(map, std::move(intervals));
            }
        )
        | std::views::transform(&Interval::first)
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto almanac = parse_input(input);
    return lowest_location(almanac, almanac.seeds | std::views::transform([](const Result seed) {
                                        return Interval{.first = seed, .last = seed + 1};
                                    }) | std::ranges::to<std::vector>());
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto almanac = parse_input(input);
    return lowest_location(
        almanac,
        almanac.seeds | std::views::chunk(2) | std::views::transform([](const auto& pair) {
            return Interval{.first = pair.front(), .last = pair.front() + pair.back()};
        }) | std::ranges::to<std::vector>()
    );
}

namespace tests {
inline constexpr auto input              = R"(seeds: 79 14 55 13

seed-to-soil map:
50 98 2
52 50 48

soil-to-fertilizer map:
0 15 37
37 52 2
39 0 15

fertilizer-to-water map:
49 53 8
0 11 42
42 0 7
57 7 4

water-to-light map:
88 18 7
18 25 70

light-to-temperature map:
45 77 23
81 45 19
68 64 13

temperature-to-humidity map:
0 69 1
1 0 69

humidity-to-location map:
60 56 37
56 93 4
)";
inline constexpr auto expected_result_p1 = Result{35};
inline constexpr auto expected_result_p2 = Result{46};

inline constexpr auto puzzle_expected_p1 = Result{251346198};
inline constexpr auto puzzle_expected_p2 = Result{72263011};
} // namespace tests

} // namespace aoc::y2023::day05
