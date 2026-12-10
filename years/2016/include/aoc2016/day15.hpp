#pragma once
#include <aoc/text.hpp>
#include <aoc2016/inputs/day15.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2016::day15 {

struct Disc {
    i64 positions;
    i64 start;
};

struct Sieve {
    i64 time;
    i64 step;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Disc> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               // "Disc #1 has 5 positions; at time=0, it is at position 4."
               const auto words = split(line, ' ') | std::ranges::to<std::vector>();
               return Disc{
                   .positions = parse_integer<i64>(words.at(3)),
                   .start     = parse_integer<i64>(words.at(11)),
               };
           })
         | std::ranges::to<std::vector>();
}

// Sieve: keep the times aligning the first discs, stepping by the lcm of their sizes
[[nodiscard]] constexpr auto first_time(const std::vector<Disc>& discs) -> Result {
    return std::ranges::fold_left(
               discs | std::views::enumerate,
               Sieve{.time = 0, .step = 1},
               [](const Sieve sieve, const auto& indexed) {
                   const auto [index, disc] = indexed;
                   const auto times
                       = std::views::iota(i64{0}) | std::views::transform([&](const i64 i) {
                             return sieve.time + (i * sieve.step);
                         });
                   const auto time = *std::ranges::find_if(times, [&](const i64 t) {
                       return (disc.start + t + index + 1) % disc.positions == 0;
                   });
                   return Sieve{.time = time, .step = std::lcm(sieve.step, disc.positions)};
               }
    ).time;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return first_time(parse_input(input));
}

// One more disc with 11 positions, starting at position 0
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto discs = parse_input(input);
    discs.push_back({.positions = 11, .start = 0});
    return first_time(discs);
}

namespace tests {
inline constexpr auto input = R"(Disc #1 has 5 positions; at time=0, it is at position 4.
Disc #2 has 2 positions; at time=0, it is at position 1.
)";
inline constexpr auto expected_result_p1 = Result{5};

inline constexpr auto puzzle_expected_p1 = Result{148737};
inline constexpr auto puzzle_expected_p2 = Result{2353212};
} // namespace tests

} // namespace aoc::y2016::day15
