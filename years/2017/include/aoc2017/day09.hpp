#pragma once
#include <aoc/core.hpp>
#include <aoc2017/inputs/day09.hpp>

#include <algorithm>
#include <string_view>

namespace aoc::y2017::day09 {

struct Stream {
    Result depth;
    Result score;
    Result garbage;
    bool   in_garbage;
    bool   cancelled;
};

[[nodiscard]] constexpr auto read(
    const Stream stream,
    const char   c
) -> Stream {
    auto next = stream;
    if (stream.cancelled) {
        next.cancelled = false;
    } else if (c == '!') {
        next.cancelled = true;
    } else if (stream.in_garbage) {
        next.in_garbage  = c != '>';
        next.garbage    += Result{c != '>'};
    } else if (c == '<') {
        next.in_garbage = true;
    } else if (c == '{') {
        ++next.depth;
        next.score += next.depth;
    } else if (c == '}') {
        --next.depth;
    }
    return next;
}

[[nodiscard]] constexpr auto process(const std::string_view input) -> Stream {
    return std::ranges::fold_left(strip(input), Stream{}, read);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return process(input).score;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return process(input).garbage;
}

namespace tests {
inline constexpr auto input_p1           = "{{<a!>},{<a!>},{<a!>},{<ab>}}\n";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto input_p2           = "<{o\"i!a,<{i<a>\n";
inline constexpr auto expected_result_p2 = Result{10};

inline constexpr auto puzzle_expected_p1 = Result{17390};
inline constexpr auto puzzle_expected_p2 = Result{7825};
} // namespace tests

} // namespace aoc::y2017::day09
