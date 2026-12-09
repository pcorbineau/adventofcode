#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2018/inputs/day08.hpp>

#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day08 {

struct Node {
    Result metadata_sum;
    Result value;
};

// NOLINTBEGIN(misc-no-recursion)
// Reads the node starting at `cursor`, moving it past the node
[[nodiscard]] constexpr auto read_node(
    const std::vector<Result>& numbers,
    usize&                     cursor
) -> Node {
    const auto child_count     = static_cast<usize>(numbers.at(cursor));
    const auto metadata_count  = static_cast<usize>(numbers.at(cursor + 1));
    cursor                    += 2;
    const auto children        = std::views::iota(usize{0}, child_count)
                        | std::views::transform([&](usize) { return read_node(numbers, cursor); })
                        | std::ranges::to<std::vector>();
    const auto metadata = numbers
                        | std::views::drop(cursor)
                        | std::views::take(metadata_count)
                        | std::ranges::to<std::vector>();
    cursor += metadata_count;
    if (children.empty()) { return {.metadata_sum = sum(metadata), .value = sum(metadata)}; }
    return {
        .metadata_sum = sum(children | std::views::transform(&Node::metadata_sum)) + sum(metadata),
        .value        = sum(metadata | std::views::transform([&](const Result entry) {
                         const auto index = static_cast<usize>(entry - 1);
                         return index < children.size() ? children.at(index).value : 0;
                     })),
    };
}

// NOLINTEND(misc-no-recursion)
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Node {
    auto cursor = usize{0};
    return read_node(integers<Result>(input), cursor);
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
