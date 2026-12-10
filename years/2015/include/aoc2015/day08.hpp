#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day08.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>

namespace aoc::y2015::day08 {

struct Decoding {
    usize  skip;
    Result saved;
};

// Code characters minus memory characters of a string literal
[[nodiscard]] constexpr auto decoding_overhead(const std::string_view literal) -> Result {
    const auto body = literal.substr(1, literal.size() - 2);
    return 2
         + std::ranges::fold_left(
               std::views::iota(usize{0}, body.size()),
               Decoding{.skip = 0, .saved = 0},
               [&](const Decoding state, const usize i) {
                   if (state.skip > 0) {
                       return Decoding{.skip = state.skip - 1, .saved = state.saved};
                   }
                   if (body.at(i) != '\\') { return state; }
                   return body.at(i + 1) == 'x' ? Decoding{.skip = 3, .saved = state.saved + 3}
                                                : Decoding{.skip = 1, .saved = state.saved + 1};
               }
         ).saved;
}

[[nodiscard]] constexpr auto encoding_overhead(const std::string_view literal) -> Result {
    return 2 + std::ranges::count(literal, '"') + std::ranges::count(literal, '\\');
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(lines(input) | std::views::transform(decoding_overhead));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return sum(lines(input) | std::views::transform(encoding_overhead));
}

namespace tests {
inline constexpr auto input              = R"(""
"abc"
"aaa\"aaa"
"\x27"
)";
inline constexpr auto expected_result_p1 = Result{12};
inline constexpr auto expected_result_p2 = Result{19};

inline constexpr auto puzzle_expected_p1 = Result{1333};
inline constexpr auto puzzle_expected_p2 = Result{2046};
} // namespace tests

} // namespace aoc::y2015::day08
