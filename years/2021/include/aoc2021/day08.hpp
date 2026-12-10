#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day08.hpp>

#include <algorithm>
#include <bit>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day08 {

// One bit per lit segment wire
[[nodiscard]] constexpr auto mask(const std::string_view pattern) -> u8 {
    return std::ranges::fold_left(pattern, u8{0}, [](const u8 bits, const char wire) {
        return static_cast<u8>(bits | (1U << static_cast<u8>(wire - 'a')));
    });
}

[[nodiscard]] constexpr auto patterns(const std::string_view words) -> std::vector<u8> {
    return split(words, ' ') | std::views::transform(mask) | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto with_size(
    const std::vector<u8>& signals,
    const int              size
) -> u8 {
    return *std::ranges::find_if(signals, [size](const u8 signal) {
        return std::popcount(signal) == size;
    });
}

// A digit is identified by its size and its overlaps with the digits 1 and 4
[[nodiscard]] constexpr auto decode(const std::string_view line) -> Result {
    const auto bar     = line.find('|');
    const auto signals = patterns(line.substr(0, bar));
    const auto one     = with_size(signals, 2);
    const auto four    = with_size(signals, 4);
    return std::ranges::fold_left(
        patterns(line.substr(bar + 1)),
        Result{0},
        [&](const Result value, const u8 digit) {
            const auto with_one  = std::popcount(static_cast<u8>(digit & one));
            const auto with_four = std::popcount(static_cast<u8>(digit & four));
            const auto decoded   = [&] -> Result {
                switch (std::popcount(digit)) {
                case 2: return 1;
                case 3: return 7;
                case 4: return 4;
                case 5:
                    if (with_four == 2) { return 2; }
                    return with_one == 2 ? 3 : 5;
                case 6:
                    if (with_four == 4) { return 9; }
                    return with_one == 2 ? 0 : 6;
                default: return 8;
                }
            }();
            return (value * 10) + decoded;
        }
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(lines(input) | std::views::transform([](const std::string_view line) {
                   return std::ranges::count_if(
                       patterns(line.substr(line.find('|') + 1)),
                       [](const u8 digit) {
                           const auto size = std::popcount(digit);
                           return size == 2 or size == 3 or size == 4 or size == 7;
                       }
                   );
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(lines(input) | std::views::transform(decode));
}

namespace tests {
inline constexpr auto input
    = R"(be cfbegad cbdgef fgaecd cgeb fdcge agebfd fecdb fabcd edb | fdgacbe cefdb cefbgd gcbe
edbfga begcd cbg gc gcadebf fbgde acbgfd abcde gfcbed gfec | fcgedb cgb dgebacf gc
fgaebd cg bdaec gdafb agbcfd gdcbef bgcad gfac gcb cdgabef | cg cg fdcagb cbg
fbegcd cbd adcefb dageb afcb bc aefdc ecdab fgdeca fcdbega | efabcd cedba gadfec cb
aecbfdg fbg gf bafeg dbefa fcge gcbea fcaegb dgceab fcbdga | gecf egdcabf bgf bfgea
fgeab ca afcebg bdacfeg cfaedg gcfdb baec bfadeg bafgc acf | gebdcfa ecba ca fadegcb
dbcfg fgd bdegcaf fgec aegbdf ecdfab fbedc dacgb gdcebf gf | cefg dcbef fcge gbcadfe
bdfegc cbegaf gecbf dfcage bdacg ed bedf ced adcbefg gebcd | ed bcgafe cdgba cbgef
egadfb cdbfeg cegd fecab cgb gbdefca cg fgcdab egfdb bfceg | gbdfcae bgc cg cgb
gcafb gcf dcaebfg ecagb gf abcdeg gaef cafbge fdbac fegbdc | fgae cfgab fg bagce
)";
inline constexpr auto expected_result_p1 = Result{26};
inline constexpr auto expected_result_p2 = Result{61229};

inline constexpr auto puzzle_expected_p1 = Result{274};
inline constexpr auto puzzle_expected_p2 = Result{1012089};
} // namespace tests

} // namespace aoc::y2021::day08
