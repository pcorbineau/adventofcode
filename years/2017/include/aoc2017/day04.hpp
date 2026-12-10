#pragma once
#include <aoc/text.hpp>
#include <aoc2017/inputs/day04.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2017::day04 {

// Passphrases whose words are pairwise distinct once mapped by `key`
[[nodiscard]] constexpr auto count_valid(
    const std::string_view input,
    auto                   key
) -> Result {
    return std::ranges::count_if(lines(input), [&](const std::string_view line) {
        auto words = split(line, ' ') | std::views::transform(key) | std::ranges::to<std::vector>();
        std::ranges::sort(words);
        return std::ranges::adjacent_find(words) == words.end();
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_valid(input, [](const std::string_view word) { return std::string{word}; });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_valid(input, [](const std::string_view word) {
        auto letters = std::string{word};
        std::ranges::sort(letters);
        return letters;
    });
}

namespace tests {
inline constexpr auto input_p1           = "aa bb cc dd ee\n"
                                           "aa bb cc dd aa\n"
                                           "aa bb cc dd aaa\n";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto input_p2           = "abcde fghij\n"
                                           "abcde xyz ecdab\n"
                                           "a ab abc abd abf abj\n"
                                           "iiii oiii ooii oooi oooo\n"
                                           "oiii ioii iioi iiio\n";
inline constexpr auto expected_result_p2 = Result{3};

inline constexpr auto puzzle_expected_p1 = Result{455};
inline constexpr auto puzzle_expected_p2 = Result{186};
} // namespace tests

} // namespace aoc::y2017::day04
