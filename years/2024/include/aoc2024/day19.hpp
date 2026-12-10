#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day19.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2024::day19 {

// Ways to arrange each design
[[nodiscard]] constexpr auto arrangements(const std::string_view input) -> std::vector<Result> {
    const auto first  = input.find('\n');
    auto       towels = split(input.substr(0, first), ',')
                | std::views::transform(strip)
                | std::ranges::to<std::vector>();
    std::ranges::sort(towels);
    const auto longest = std::ranges::max(towels | std::views::transform(&std::string_view::size));
    return lines(input.substr(first))
         | std::views::transform([&](const std::string_view design) {
               // ways[i]: arrangements of design[i..]
               auto ways   = std::vector<Result>(design.size() + 1);
               ways.back() = 1;
               std::ranges::for_each(
                   std::views::iota(usize{0}, design.size()) | std::views::reverse,
                   [&](const usize i) {
                       ways.at(i) = sum(
                           std::views::iota(usize{1}, std::min(longest, design.size() - i) + 1)
                           | std::views::filter([&](const usize length) {
                                 return std::ranges::binary_search(
                                     towels,
                                     design.substr(i, length)
                                 );
                             })
                           | std::views::transform([&](const usize length) {
                                 return ways.at(i + length);
                             })
                       );
                   }
               );
               return ways.front();
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return static_cast<Result>(std::ranges::count_if(arrangements(input), [](const Result ways) {
        return ways > 0;
    }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(arrangements(input));
}

namespace tests {
inline constexpr auto input              = R"(r, wr, b, g, bwu, rb, gb, br

brwrr
bggr
gbbr
rrbgbr
ubwu
bwurrg
brgr
bbrgwb
)";
inline constexpr auto expected_result_p1 = Result{6};
inline constexpr auto expected_result_p2 = Result{16};

inline constexpr auto puzzle_expected_p1 = Result{278};
inline constexpr auto puzzle_expected_p2 = Result{569808947758890};
} // namespace tests

} // namespace aoc::y2024::day19
