#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day10.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2021::day10 {

inline constexpr auto openers = std::string_view{"([{<"};
inline constexpr auto closers = std::string_view{")]}>"};

struct Check {
    std::string open;      // still open chunks, innermost last
    char        illegal{}; // first illegal closer, if corrupted
};

[[nodiscard]] constexpr auto check(const std::string_view line) -> Check {
    return std::ranges::fold_left(line, Check{}, [](Check state, const char symbol) {
        if (state.illegal != 0) { return state; }
        if (openers.contains(symbol)) {
            state.open.push_back(symbol);
        } else if (index_of(openers, state.open.back()) == index_of(closers, symbol)) {
            state.open.pop_back();
        } else {
            state.illegal = symbol;
        }
        return state;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    constexpr auto points = std::array<Result, 4>{3, 57, 1197, 25137};
    return sum(
        lines(input)
        | std::views::transform(check)
        | std::views::filter([](const Check& result) { return result.illegal != 0; })
        | std::views::transform([&](const Check& result) {
              return points.at(index_of(closers, result.illegal));
          })
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto scores
        = lines(input)
        | std::views::transform(check)
        | std::views::filter([](const Check& result) { return result.illegal == 0; })
        | std::views::transform([](const Check& result) {
              return std::ranges::fold_left(
                  result.open | std::views::reverse,
                  Result{0},
                  [](const Result score, const char symbol) {
                      return (score * 5) + static_cast<Result>(index_of(openers, symbol)) + 1;
                  }
              );
          })
        | std::ranges::to<std::vector>();
    std::ranges::nth_element(scores, scores.begin() + (std::ssize(scores) / 2));
    return scores.at(scores.size() / 2);
}

namespace tests {
inline constexpr auto input              = R"([({(<(())[]>[[{[]{<()<>>
[(()[<>])]({[<{<<[]>>(
{([(<{}[<>[]}>{[]{[(<()>
(((({<>}<{<{<>}{[]{[]{}
[[<[([]))<([[{}[[()]]]
[{[{({}]{}}([{[{{{}}([]
{<[[]]>}<{[{[{[]{()[[[]
[<(<(<(<{}))><([]([]()
<{([([[(<>()){}]>(<<{{
<{([{{}}[<[[[<>{}]]]>[]]
)";
inline constexpr auto expected_result_p1 = Result{26397};
inline constexpr auto expected_result_p2 = Result{288957};

inline constexpr auto puzzle_expected_p1 = Result{358737};
inline constexpr auto puzzle_expected_p2 = Result{4329504793};
} // namespace tests

} // namespace aoc::y2021::day10
