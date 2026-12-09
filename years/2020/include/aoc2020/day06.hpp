#pragma once
#include <aoc/core.hpp>
#include <aoc/paragraphs.hpp>
#include <aoc2020/inputs/day06.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2020::day06 {

// Sum over groups of the questions answered according to `combine`
[[nodiscard]] constexpr auto count_answers(
    const std::string_view input,
    auto                   combine
) -> Result {
    return sum(paragraphs(input) | std::views::transform([&](const std::string_view group) {
                   return std::ranges::count_if(std::views::iota('a', '{'), [&](const char q) {
                       return combine(lines(group), [q](const std::string_view person) {
                           return person.contains(q);
                       });
                   });
               }));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_answers(input, std::ranges::any_of);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_answers(input, std::ranges::all_of);
}

namespace tests {
inline constexpr auto input              = R"(abc

a
b
c

ab
ac

a
a
a
a

b
)";
inline constexpr auto expected_result_p1 = Result{11};
inline constexpr auto expected_result_p2 = Result{6};

inline constexpr auto puzzle_expected_p1 = Result{6768};
inline constexpr auto puzzle_expected_p2 = Result{3489};
} // namespace tests

} // namespace aoc::y2020::day06
