#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day14.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2018::day14 {

// Scores live in a preallocated buffer: the hot loop avoids push_back
struct Scoreboard {
    std::vector<u8> scores = std::vector<u8>(64);
    usize           size   = 2;
    usize           first  = 0;
    usize           second = 1;

    constexpr Scoreboard() {
        scores.at(0) = 3;
        scores.at(1) = 7;
    }

    // Adds the next recipes, returns the sum of their parents
    constexpr auto step() -> usize {
        if (size + 2 > scores.size()) { scores.resize(scores.size() * 2); }
        const usize first_score  = scores.at(first);
        const usize second_score = scores.at(second);
        const auto  total        = first_score + second_score;
        if (total >= 10) {
            scores.at(size) = 1;
            ++size;
        }
        scores.at(size) = static_cast<u8>(total % 10);
        ++size;
        first += 1 + first_score;
        if (first >= size) { first %= size; }
        second += 1 + second_score;
        if (second >= size) { second %= size; }
        return total;
    }
};

// Scores of the ten recipes after the first `input` ones
[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    const auto count = parse_integer<usize>(strip(input));
    auto       board = Scoreboard{};
    repeat_until([&] {
        std::ignore = board.step();
        return board.size >= count + 10;
    });
    return board.scores
         | std::views::drop(count)
         | std::views::take(10)
         | std::views::transform([](const u8 score) { return static_cast<char>('0' + score); })
         | std::ranges::to<std::string>();
}

// Number of recipes before the input digits appear
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto digits = strip(input);
    // Scores as hexadecimal digits: shifts and masks instead of divisions
    const auto target = std::ranges::fold_left(digits, u64{0}, [](const u64 acc, const char digit) {
        return (acc << 4U) | static_cast<u64>(digit - '0');
    });
    const auto mask   = (u64{1} << (4 * digits.size())) - 1;
    auto       window = u64{(3U << 4U) | 7U}; // initial scores 3 and 7
    auto       board  = Scoreboard{};
    auto       end    = usize{0};
    repeat_until([&] {
        const auto total = board.step();
        if (total >= 10) {
            window = ((window << 4U) | 1U) & mask;
            if (window == target) {
                end = board.size - 1;
                return true;
            }
        }
        window = ((window << 4U) | (total % 10)) & mask;
        end    = board.size;
        return window == target;
    });
    return static_cast<Result>(end - digits.size());
}

namespace tests {
inline constexpr auto input                 = "9\n";
inline constexpr auto expected_result_p1    = std::string_view{"5158916779"};
inline constexpr auto input_p2              = "59414\n";
inline constexpr auto expected_result_p2    = Result{2018};
inline constexpr auto input_leading_zero    = "01245\n";
inline constexpr auto expected_leading_zero = Result{5};

inline constexpr auto puzzle_expected_p1 = std::string_view{"6289129761"};
inline constexpr auto puzzle_expected_p2 = Result{20207075};
} // namespace tests

} // namespace aoc::y2018::day14
