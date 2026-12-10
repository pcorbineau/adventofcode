#pragma once
#include <aoc/types.hpp>
#include <aoc2018/inputs/day08.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day08 {

struct Node {
    Result metadata_sum;
    Result value;
};

// A node being read; its children's values sit on the value stack from `base`
struct Frame {
    usize children;
    usize metadata_left;
    usize base;
    bool  header_done;
};

// Single pass over the input with an explicit stack (metadata counts are never 0)
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Node {
    auto       frames       = std::vector<Frame>{};
    auto       values       = std::vector<Result>{};
    auto       metadata_sum = Result{0};
    auto       value        = Result{0};
    auto       expect_child = true;
    const auto feed         = [&](const Result number) {
        if (expect_child) {
            frames.push_back({
                        .children      = static_cast<usize>(number),
                        .metadata_left = 0,
                        .base          = values.size(),
                        .header_done   = false,
            });
            expect_child = false;
            return;
        }
        auto& frame = frames.back();
        if (not frame.header_done) {
            frame.metadata_left = static_cast<usize>(number);
            frame.header_done   = true;
            expect_child        = frame.children > 0;
            return;
        }
        metadata_sum     += number;
        const auto index  = static_cast<usize>(number - 1);
        if (frame.children == 0) {
            value += number;
        } else if (index < frame.children) {
            value += values.at(frame.base + index);
        }
        if (--frame.metadata_left > 0) { return; }
        values.resize(frame.base);
        values.push_back(value);
        value = 0;
        frames.pop_back();
        expect_child
            = not frames.empty() and values.size() - frames.back().base < frames.back().children;
    };
    // Parsed by hand: `integers` exceeds the constexpr limits on the puzzle input
    auto number = Result{0};
    std::ranges::for_each(input, [&](const char c) {
        if (c >= '0' and c <= '9') {
            number = (number * 10) + (c - '0');
            return;
        }
        if (c == ' ' or c == '\n') {
            feed(number);
            number = 0;
        }
    });
    if (not input.ends_with('\n')) { feed(number); }
    return {.metadata_sum = metadata_sum, .value = values.back()};
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return parse_input(input).metadata_sum;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return parse_input(input).value;
}

namespace tests {
inline constexpr auto input              = "2 3 0 3 10 11 12 1 1 0 1 99 2 1 1 2\n";
inline constexpr auto expected_result_p1 = Result{138};
inline constexpr auto expected_result_p2 = Result{66};

inline constexpr auto puzzle_expected_p1 = Result{42472};
inline constexpr auto puzzle_expected_p2 = Result{21810};
} // namespace tests

} // namespace aoc::y2018::day08
