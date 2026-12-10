#pragma once
#include <aoc/text.hpp>
#include <aoc2024/inputs/day03.hpp>

#include <algorithm>
#include <optional>
#include <ranges>
#include <string_view>

namespace aoc::y2024::day03 {

struct Number {
    Result value;
    usize  length;
};

// 1 to 3 digits at the start of `text`
[[nodiscard]] constexpr auto parse_number(const std::string_view text) -> std::optional<Number> {
    const auto length = static_cast<usize>(
        std::ranges::distance(text | std::views::take(3) | std::views::take_while([](const char c) {
                                  return c >= '0' and c <= '9';
                              }))
    );
    if (length == 0) { return std::nullopt; }
    return Number{.value = parse_integer<Result>(text.substr(0, length)), .length = length};
}

// Product of a valid `mul(X,Y)` at the start of `text`
[[nodiscard]] constexpr auto parse_mul(std::string_view text) -> std::optional<Result> {
    constexpr auto prefix = std::string_view{"mul("};
    if (not text.starts_with(prefix)) { return std::nullopt; }
    text           = text.substr(prefix.size());
    const auto lhs = parse_number(text);
    if (not lhs or not text.substr(lhs->length).starts_with(',')) { return std::nullopt; }
    text           = text.substr(lhs->length + 1);
    const auto rhs = parse_number(text);
    if (not rhs or not text.substr(rhs->length).starts_with(')')) { return std::nullopt; }
    return lhs->value * rhs->value;
}

[[nodiscard]] constexpr auto
run(const std::string_view input,
    const bool             conditionals) -> Result {
    struct State {
        bool   enabled;
        Result total;
    };
    return std::ranges::fold_left(
               std::views::iota(usize{0}, input.size()),
               State{.enabled = true, .total = 0},
               [&](State state, const usize index) {
                   const auto text = input.substr(index);
                   if (conditionals and text.starts_with("do()")) { state.enabled = true; }
                   if (conditionals and text.starts_with("don't()")) { state.enabled = false; }
                   if (state.enabled) { state.total += parse_mul(text).value_or(0); }
                   return state;
               }
    ).total;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return run(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return run(input, true);
}

namespace tests {
inline constexpr auto input_p1
    = "xmul(2,4)%&mul[3,7]!@^do_not_mul(5,5)+mul(32,64]then(mul(11,8)mul(8,5))";
inline constexpr auto input_p2
    = "xmul(2,4)&mul[3,7]!^don't()_mul(5,5)+mul(32,64](mul(11,8)undo()?mul(8,5))";
inline constexpr auto expected_result_p1 = Result{161};
inline constexpr auto expected_result_p2 = Result{48};

inline constexpr auto puzzle_expected_p1 = Result{161085926};
inline constexpr auto puzzle_expected_p2 = Result{82045421};
} // namespace tests

} // namespace aoc::y2024::day03
