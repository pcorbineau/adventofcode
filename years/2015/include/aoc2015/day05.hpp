#pragma once
#include <aoc/core.hpp>
#include <aoc2015/inputs/day05.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2015::day05 {

[[nodiscard]] constexpr auto is_nice_p1(const std::string_view word) -> bool {
    constexpr auto forbidden = std::array<std::string_view, 4>{"ab", "cd", "pq", "xy"};
    const auto     vowels    = std::ranges::count_if(word, [](const char letter) {
        return std::string_view{"aeiou"}.contains(letter);
    });
    return vowels >= 3
       and std::ranges::adjacent_find(word) != word.end()
       and std::ranges::none_of(forbidden, [&](const std::string_view pair) {
               return word.contains(pair);
           });
}

[[nodiscard]] constexpr auto is_nice_p2(const std::string_view word) -> bool {
    const auto indices    = std::views::iota(usize{0}, word.size() - 2);
    const auto pair_twice = std::ranges::any_of(indices, [&](const usize i) {
        return word.substr(i + 2).contains(word.substr(i, 2));
    });
    const auto sandwich
        = std::ranges::any_of(indices, [&](const usize i) { return word.at(i) == word.at(i + 2); });
    return pair_twice and sandwich;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::count_if(lines(input), is_nice_p1);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::count_if(lines(input), is_nice_p2);
}

namespace tests {
inline constexpr auto input_p1           = R"(ugknbfddgicrmopn
aaa
jchzalrnumimnmhp
haegwjzuvuyypxyu
dvszwmarrgswjxmb
)";
inline constexpr auto input_p2           = R"(qjhvhtzxzqqjkmpb
xxyxx
uurcxstgmygtbstg
ieodomkazucvgmuy
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{238};
inline constexpr auto puzzle_expected_p2 = Result{69};
} // namespace tests

} // namespace aoc::y2015::day05
