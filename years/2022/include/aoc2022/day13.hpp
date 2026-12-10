#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day13.hpp>

#include <algorithm>
#include <compare>
#include <ranges>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

namespace aoc::y2022::day13 {

// Comma separated fields of `str` outside of any bracket pair
// ("1,[2,3],4" -> {"1", "[2,3]", "4"})
[[nodiscard]] constexpr auto split_top_level(const std::string_view str)
    -> std::vector<std::string_view> {
    struct Scan {
        std::vector<std::string_view> fields;
        usize                         depth;
        usize                         start;
    };
    auto scan = std::ranges::fold_left(
        std::views::iota(usize{0}, str.size()),
        Scan{.fields = {}, .depth = 0, .start = 0},
        [&](Scan acc, const usize index) {
            const auto chr = str.at(index);
            if (chr == '[') { ++acc.depth; }
            if (chr == ']') { --acc.depth; }
            if (chr == ',' and acc.depth == 0) {
                acc.fields.push_back(str.substr(acc.start, index - acc.start));
                acc.start = index + 1;
            }
            return acc;
        }
    );
    if (scan.start < str.size()) { scan.fields.push_back(str.substr(scan.start)); }
    return std::move(scan.fields);
}

// Elements of a list, or the integer itself wrapped in a list
[[nodiscard]] constexpr auto elements(const std::string_view packet)
    -> std::vector<std::string_view> {
    if (packet.front() != '[') { return {packet}; }
    return split_top_level(packet.substr(1, packet.size() - 2));
}

// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto compare(
    const std::string_view left,
    const std::string_view right
) -> std::strong_ordering {
    if (left.front() != '[' and right.front() != '[') {
        return parse_integer<i32>(left) <=> parse_integer<i32>(right);
    }
    const auto lhs = elements(left);
    const auto rhs = elements(right);
    const auto first
        = std::ranges::mismatch(lhs, rhs, [](const std::string_view a, const std::string_view b) {
              return std::is_eq(compare(a, b));
          });
    if (first.in1 != lhs.end() and first.in2 != rhs.end()) {
        return compare(*first.in1, *first.in2);
    }
    return lhs.size() <=> rhs.size();
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(
        paragraphs(input)
        | std::views::enumerate
        | std::views::filter([](const auto& pair) {
              const auto packets = lines(std::get<1>(pair)) | std::ranges::to<std::vector>();
              return std::is_lt(compare(packets.at(0), packets.at(1)));
          })
        | std::views::transform([](const auto& pair) { return std::get<0>(pair) + 1; })
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    // 1-based position of `divider` once sorted, `before` other dividers preceding it
    const auto position = [&](const std::string_view divider, const Result before) {
        return before
             + 1
             + static_cast<Result>(
                   std::ranges::count_if(lines(input), [&](const std::string_view packet) {
                       return std::is_lt(compare(packet, divider));
                   })
             );
    };
    return position("[[2]]", 0) * position("[[6]]", 1);
}

namespace tests {
inline constexpr auto input              = R"([1,1,3,1,1]
[1,1,5,1,1]

[[1],[2,3,4]]
[[1],4]

[9]
[[8,7,6]]

[[4,4],4,4]
[[4,4],4,4,4]

[7,7,7,7]
[7,7,7]

[]
[3]

[[[]]]
[[]]

[1,[2,[3,[4,[5,6,7]]]],8,9]
[1,[2,[3,[4,[5,6,0]]]],8,9]
)";
inline constexpr auto expected_result_p1 = Result{13};
inline constexpr auto expected_result_p2 = Result{140};

inline constexpr auto puzzle_expected_p1 = Result{4734};
inline constexpr auto puzzle_expected_p2 = Result{21836};
} // namespace tests

} // namespace aoc::y2022::day13
