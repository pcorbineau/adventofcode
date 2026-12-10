#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2016/inputs/day20.hpp>

#include <algorithm>
#include <limits>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2016::day20 {

inline constexpr auto max_address = i64{std::numeric_limits<u32>::max()}; // 32-bit IPs

struct Range {
    i64 first;
    i64 last;
};

// Allowed addresses in 0..max, as disjoint ranges in increasing order
[[nodiscard]] constexpr auto allowed(
    const std::string_view input,
    const i64              max
) -> std::vector<Range> {
    auto blocked = lines(input)
                 | std::views::transform([](const std::string_view line) {
                       return Range{
                           .first = parse_integer<i64>(line),
                           .last  = parse_integer<i64>(line.substr(line.find('-') + 1)),
                       };
                   })
                 | std::ranges::to<std::vector>();
    std::ranges::sort(blocked, {}, &Range::first);
    blocked.push_back({.first = max + 1, .last = max + 1});
    auto gaps   = std::vector<Range>{};
    auto lowest = i64{0};
    std::ranges::for_each(blocked, [&](const Range& range) {
        if (range.first > lowest) { gaps.push_back({.first = lowest, .last = range.first - 1}); }
        lowest = std::max(lowest, range.last + 1);
    });
    return gaps;
}

[[nodiscard]] constexpr auto allowed_count(
    const std::string_view input,
    const i64              max
) -> Result {
    return sum(allowed(input, max) | std::views::transform([](const Range& gap) {
                   return gap.last - gap.first + 1;
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return allowed(input, max_address).front().first;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return allowed_count(input, max_address);
}

namespace tests {
inline constexpr auto input           = R"(5-8
0-2
4-7
)";
inline constexpr auto max             = i64{9};
inline constexpr auto expected_lowest = Result{3};
inline constexpr auto expected_count  = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{31053880};
inline constexpr auto puzzle_expected_p2 = Result{117};
} // namespace tests

} // namespace aoc::y2016::day20
