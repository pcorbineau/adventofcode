#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day12.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2023::day12 {

// Arrangements of `springs` matching the damaged `groups`
[[nodiscard]] constexpr auto arrangements(
    const std::string_view    springs,
    const std::vector<usize>& groups
) -> Result {
    const auto size                         = springs.size();
    const auto width                        = groups.size() + 1;
    // ways[i * width + j]: arrangements of springs[i..] with groups[j..]
    auto       ways                         = std::vector<Result>((size + 1) * width, 0);
    ways.at((size * width) + groups.size()) = 1;
    std::ranges::for_each(
        std::views::iota(usize{0}, size) | std::views::reverse,
        [&](const usize i) {
            std::ranges::for_each(std::views::iota(usize{0}, width), [&](const usize j) {
                const auto spring = springs.at(i);
                auto&      count  = ways.at((i * width) + j);
                if (spring != '#') { count += ways.at(((i + 1) * width) + j); }
                if (spring == '.' or j == groups.size()) { return; }
                const auto end = i + groups.at(j);
                if (end > size
                    or springs.substr(i, groups.at(j)).contains('.')
                    or (end < size and springs.at(end) == '#')) {
                    return;
                }
                count += ways.at((std::min(end + 1, size) * width) + j + 1);
            });
        }
    );
    return ways.at(0);
}

[[nodiscard]] constexpr auto solve(
    const std::string_view input,
    const usize            copies
) -> Result {
    return sum(lines(input) | std::views::transform([&](const std::string_view line) {
                   const auto space   = line.find(' ');
                   const auto springs = line.substr(0, space);
                   const auto groups  = split(line.substr(space + 1), ',')
                                     | to_integer<usize>
                                     | std::ranges::to<std::vector>();
                   return arrangements(
                       std::views::repeat(springs, copies)
                           | std::views::join_with('?')
                           | std::ranges::to<std::string>(),
                       std::views::repeat(groups, copies)
                           | std::views::join
                           | std::ranges::to<std::vector>()
                   );
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return solve(input, 1);
}
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return solve(input, 5);
}

namespace tests {
inline constexpr auto input              = R"(???.### 1,1,3
.??..??...?##. 1,1,3
?#?#?#?#?#?#?#? 1,3,1,6
????.#...#... 4,1,1
????.######..#####. 1,6,5
?###???????? 3,2,1
)";
inline constexpr auto expected_result_p1 = Result{21};
inline constexpr auto expected_result_p2 = Result{525152};

inline constexpr auto puzzle_expected_p1 = Result{7939};
inline constexpr auto puzzle_expected_p2 = Result{850504257483930};
} // namespace tests

} // namespace aoc::y2023::day12
