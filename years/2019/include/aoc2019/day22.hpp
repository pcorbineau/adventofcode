#pragma once
#include <aoc/text.hpp>
#include <aoc2019/inputs/day22.hpp>

#include <algorithm>
#include <string_view>

namespace aoc::y2019::day22 {

// Card position after a shuffle: x -> a * x + b (mod size)
struct Linear {
    Result a;
    Result b;
};

// NOLINTBEGIN(misc-no-recursion)
// Without overflow: sizes stay below 2^62
[[nodiscard]] constexpr auto mul_mod(
    const Result lhs,
    const Result rhs,
    const Result modulus
) -> Result {
    if (rhs == 0) { return 0; }
    const auto half  = mul_mod(lhs, rhs / 2, modulus);
    const auto twice = (half + half) % modulus;
    return rhs % 2 == 0 ? twice : (twice + lhs) % modulus;
}
// NOLINTEND(misc-no-recursion)

// `second` applied after `first`
[[nodiscard]] constexpr auto compose(
    const Linear first,
    const Linear second,
    const Result size
) -> Linear {
    return {
        .a = mul_mod(second.a, first.a, size),
        .b = (mul_mod(second.a, first.b, size) + second.b) % size,
    };
}

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto power(
    const Linear shuffle,
    const Result times,
    const Result size
) -> Linear {
    if (times == 0) { return {.a = 1, .b = 0}; }
    const auto half   = power(shuffle, times / 2, size);
    const auto square = compose(half, half, size);
    return times % 2 == 0 ? square : compose(square, shuffle, size);
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto parse_input(
    const std::string_view input,
    const Result           size
) -> Linear {
    return std::ranges::fold_left(
        lines(input),
        Linear{.a = 1, .b = 0},
        [&](const Linear shuffle, const std::string_view line) {
            const auto value = parse_integer<Result>(line.substr(line.find_last_of(' ') + 1));
            auto       step  = Linear{.a = size - 1, .b = size - 1}; // deal into new stack
            if (line.starts_with("cut")) { step = {.a = 1, .b = (size - value) % size}; }
            if (line.starts_with("deal with increment")) { step = {.a = value % size, .b = 0}; }
            return compose(shuffle, step, size);
        }
    );
}

// Position of `card` after one shuffle
[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const Result           size = 10007,
    const Result           card = 2019
) -> Result {
    const auto shuffle = parse_input(input, size);
    return (mul_mod(shuffle.a, card, size) + shuffle.b) % size;
}

// Card at `position` after `times` shuffles of a deck of prime `size`
// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const Result           size     = 119315717514047,
    const Result           times    = 101741582076661,
    const Result           position = 2020
) -> Result {
    // NOLINTEND(bugprone-easily-swappable-parameters)
    const auto shuffle = power(parse_input(input, size), times, size);
    // Fermat: a^(size - 2) is the inverse of a
    const auto inverse = power({.a = shuffle.a, .b = 0}, size - 2, size).a;
    return mul_mod((position - shuffle.b + size) % size, inverse, size);
}

namespace tests {
inline constexpr auto input              = R"(deal with increment 7
deal into new stack
deal into new stack
)";
// Result: 0 3 6 9 2 5 8 1 4 7
inline constexpr auto size_p1            = Result{10};
inline constexpr auto card               = Result{3};
inline constexpr auto size_p2            = Result{11};
inline constexpr auto times              = Result{2};
inline constexpr auto position           = Result{1};
inline constexpr auto expected_result_p1 = Result{1};
inline constexpr auto expected_result_p2 = Result{9};

inline constexpr auto puzzle_expected_p1 = Result{2558};
inline constexpr auto puzzle_expected_p2 = Result{63967243502561};
} // namespace tests

} // namespace aoc::y2019::day22
