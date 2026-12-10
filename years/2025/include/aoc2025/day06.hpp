#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2025/inputs/day06.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2025::day06 {

struct Position {
    usize row;
    usize column;
};

struct Worksheet {
    std::vector<std::string_view> rows; // numbers, then operators
    usize                         width;

    [[nodiscard]] constexpr auto at(const Position position) const -> char {
        const auto line = rows.at(position.row);
        return position.column < line.size() ? line.at(position.column) : ' ';
    }

    [[nodiscard]] constexpr auto number_rows() const {
        return std::views::iota(usize{0}, rows.size() - 1);
    }

    [[nodiscard]] constexpr auto is_blank(const usize column) const -> bool {
        return std::ranges::all_of(std::views::iota(usize{0}, rows.size()), [&](const usize row) {
            return at({.row = row, .column = column}) == ' ';
        });
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Worksheet {
    auto rows = lines(input) | std::ranges::to<std::vector>();
    return {
        .rows  = rows,
        .width = std::ranges::max(rows | std::views::transform(&std::string_view::size)),
    };
}

// Number made of the digits of `text`, ignoring spaces
[[nodiscard]] constexpr auto read_number(auto&& text) -> Result {
    return std::ranges::fold_left(
        std::forward<decltype(text)>(text)
            | std::views::filter([](const char c) { return c != ' '; }),
        Result{0},
        [](const Result number, const char digit) { return (number * 10) + (digit - '0'); }
    );
}

// Sum of the results of every problem, `numbers(sheet, columns)` reading its operands
[[nodiscard]] constexpr auto grand_total(
    const std::string_view input,
    auto                   numbers
) -> Result {
    const auto sheet = parse_input(input);
    return sum(
        std::views::iota(usize{0}, sheet.width)
        | std::views::chunk_by([&](const usize left, const usize right) {
              return sheet.is_blank(left) == sheet.is_blank(right);
          })
        | std::views::filter([&](const auto columns) {
              return not sheet.is_blank(columns.front());
          })
        | std::views::transform([&](const auto columns) {
              const auto operands = numbers(sheet, columns);
              return sheet.at({.row = sheet.rows.size() - 1, .column = columns.front()}) == '*'
                       ? product(operands)
                       : sum(operands);
          })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return grand_total(input, [](const Worksheet& sheet, const auto columns) {
        return sheet.number_rows() | std::views::transform([&sheet, columns](const usize row) {
                   return read_number(columns | std::views::transform([&sheet, row](const usize c) {
                                          return sheet.at({.row = row, .column = c});
                                      }));
               });
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return grand_total(input, [](const Worksheet& sheet, const auto columns) {
        return columns | std::views::transform([&sheet](const usize column) {
                   return read_number(
                       sheet.number_rows() | std::views::transform([&sheet, column](const usize r) {
                           return sheet.at({.row = r, .column = column});
                       })
                   );
               });
    });
}

namespace tests {
inline constexpr auto input              = "123 328  51 64 \n"
                                           " 45 64  387 23 \n"
                                           "  6 98  215 314\n"
                                           "*   +   *   +  \n";
inline constexpr auto expected_result_p1 = Result{4277556};
inline constexpr auto expected_result_p2 = Result{3263827};

inline constexpr auto puzzle_expected_p1 = Result{5060053676136};
inline constexpr auto puzzle_expected_p2 = Result{9695042567249};
} // namespace tests

} // namespace aoc::y2025::day06
