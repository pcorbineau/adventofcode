#pragma once
#include <aoc/text.hpp>
#include <aoc2016/inputs/day03.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2016::day03 {

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<i64> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               return split(line, ' ') | to_integer<i64>;
           })
         | std::views::join
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto is_triangle(
    std::array<
        i64,
        3> sides
) -> bool {
    std::ranges::sort(sides);
    return sides.at(0) + sides.at(1) > sides.at(2);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto sides = parse_input(input);
    return static_cast<Result>(std::ranges::count_if(
        std::views::iota(usize{0}, sides.size() / 3),
        [&](const usize triangle) {
            return is_triangle(
                {sides.at(3 * triangle), sides.at((3 * triangle) + 1), sides.at((3 * triangle) + 2)}
            );
        }
    ));
}

// Each group of three rows holds three triangles, one per column
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto sides = parse_input(input);
    return static_cast<Result>(std::ranges::count_if(
        std::views::iota(usize{0}, sides.size() / 3),
        [&](const usize triangle) {
            const auto first = (9 * (triangle / 3)) + (triangle % 3);
            return is_triangle({sides.at(first), sides.at(first + 3), sides.at(first + 6)});
        }
    ));
}

namespace tests {
inline constexpr auto input              = R"(101 301 501
102 302 502
103 303 503
201 401 601
202 402 602
203 403 603
)";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{6};

inline constexpr auto puzzle_expected_p1 = Result{1050};
inline constexpr auto puzzle_expected_p2 = Result{1921};
} // namespace tests

} // namespace aoc::y2016::day03
