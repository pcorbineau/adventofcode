#pragma once
#include <aoc/grid.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day03.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2023::day03 {

struct Number {
    Result value;
    isize  row;
    isize  first;
    isize  last;

    [[nodiscard]] constexpr auto touches(const Point<isize> point) const noexcept -> bool {
        return point.y >= row - 1
           and point.y <= row + 1
           and point.x >= first - 1
           and point.x <= last + 1;
    }
};

[[nodiscard]] constexpr auto is_digit(const char c) noexcept -> bool {
    return c >= '0' and c <= '9';
}

[[nodiscard]] constexpr auto parse_numbers(const std::string_view input) -> std::vector<Number> {
    return lines(input)
         | std::views::enumerate
         | std::views::transform([](const auto& row) {
               const auto [y, line] = row;
               return line
                    | std::views::enumerate
                    | std::views::chunk_by([](const auto& lhs, const auto& rhs) {
                          return is_digit(std::get<1>(lhs)) == is_digit(std::get<1>(rhs));
                      })
                    | std::views::filter([](const auto& chunk) {
                          return is_digit(std::get<1>(*std::ranges::begin(chunk)));
                      })
                    | std::views::transform([y](const auto& chunk) {
                          return Number{
                              .value = std::ranges::fold_left(
                                  chunk,
                                  Result{0},
                                  [](const Result value, const auto& cell) {
                                      return (value * 10) + (std::get<1>(cell) - '0');
                                  }
                              ),
                              .row   = y,
                              .first = std::get<0>(*std::ranges::begin(chunk)),
                              .last  = std::get<0>(*std::ranges::begin(chunk))
                                    + std::ranges::distance(chunk)
                                    - 1,
                          };
                      })
                    | std::ranges::to<std::vector>();
           })
         | std::views::join
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto symbols(const Grid& grid) -> std::vector<Point<isize>> {
    return grid.points()
         | std::views::filter([&](const Point<isize> point) {
               const auto c = grid.at(point);
               return c != '.' and not is_digit(c);
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto marks = symbols(parse_grid(input));
    return sum(
        parse_numbers(input)
        | std::views::filter([&](const Number& number) {
              return std::ranges::any_of(marks, [&](const Point<isize> mark) {
                  return number.touches(mark);
              });
          })
        | std::views::transform(&Number::value)
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto grid    = parse_grid(input);
    const auto numbers = parse_numbers(input);
    return sum(
        symbols(grid)
        | std::views::filter([&](const Point<isize> mark) { return grid.at(mark) == '*'; })
        | std::views::transform([&](const Point<isize> gear) {
              const auto parts
                  = numbers
                  | std::views::filter([&](const Number& number) { return number.touches(gear); })
                  | std::views::transform(&Number::value)
                  | std::ranges::to<std::vector>();
              return parts.size() == 2 ? parts.front() * parts.back() : 0;
          })
    );
}

namespace tests {
inline constexpr auto input              = R"(467..114..
...*......
..35..633.
......#...
617*......
.....+.58.
..592.....
......755.
...$.*....
.664.598..
)";
inline constexpr auto expected_result_p1 = Result{4361};
inline constexpr auto expected_result_p2 = Result{467835};

inline constexpr auto puzzle_expected_p1 = Result{525911};
inline constexpr auto puzzle_expected_p2 = Result{75805607};
} // namespace tests

} // namespace aoc::y2023::day03
