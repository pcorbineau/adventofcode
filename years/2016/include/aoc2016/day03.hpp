#pragma once
#include <aoc/core.hpp>
#include <aoc2016/inputs/day03.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2016::day03 {

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<i64> {
    return lines(input) | std::views::transform([](const std::string_view line) {
               return split(line, ' ') | to_integer<i64>;
           })
         | std::views::join | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto is_triangle(std::array<i64, 3> sides) -> bool {
    std::ranges::sort(sides);
    return sides[0] + sides[1] > sides[2];
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::count_if(parse_input(input) | std::views::chunk(3), [](const auto sides) {
        return is_triangle({sides[0], sides[1], sides[2]});
    });
}

// Each group of three rows holds three triangles, one per column
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::count_if(
        parse_input(input) | std::views::chunk(9)
            | std::views::transform([](const auto rows) {
                  return std::views::iota(0, 3) | std::views::transform([rows](const int column) {
                             return std::array{rows[column], rows[column + 3], rows[column + 6]};
                         });
              })
            | std::views::join,
        is_triangle
    );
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

inline constexpr auto puzzle_expected_p1 = Result{0};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2016::day03
