#pragma once
#include <aoc/core.hpp>
#include <aoc/disjoint_sets.hpp>
#include <aoc2017/day10.hpp>
#include <aoc2017/inputs/day14.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2017::day14 {

inline constexpr auto side = usize{128};

// Decimal digits of a row number, below 1000
[[nodiscard]] constexpr auto to_decimal(const usize row) -> std::string {
    const auto digits
        = std::array{row / 100, (row / 10) % 10, row % 10}
        | std::views::transform([](const usize digit) { return static_cast<char>('0' + digit); })
        | std::ranges::to<std::string>();
    return digits.substr(std::min(digits.find_first_not_of('0'), digits.size() - 1));
}

// Used squares, row-major
[[nodiscard]] constexpr auto disk(const std::string_view input) -> std::vector<bool> {
    const auto key = std::string{strip(input)} + '-';
    return std::views::iota(usize{0}, side)
         | std::views::transform([&](const usize row) {
               return day10::knot_hash(key + to_decimal(row));
           })
         | std::views::join
         | std::views::transform([](const u8 byte) {
               return std::views::iota(0U, 8U) | std::views::transform([byte](const unsigned bit) {
                          return ((static_cast<unsigned>(byte) >> (7U - bit)) & 1U) == 1U;
                      });
           })
         | std::views::join
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::count(disk(input), true);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto used    = disk(input);
    auto       regions = DisjointSets{used.size()};
    // Every used square joins its used right and bottom neighbours
    std::ranges::for_each(
        std::views::iota(usize{0}, used.size())
            | std::views::filter([&](const usize square) { return used.at(square); }),
        [&](const usize square) {
            if ((square % side) + 1 < side and used.at(square + 1)) {
                regions.unite(square, square + 1);
            }
            if (square + side < used.size() and used.at(square + side)) {
                regions.unite(square, square + side);
            }
        }
    );
    return static_cast<Result>(regions.count()) - std::ranges::count(used, false);
}

namespace tests {
inline constexpr auto input              = "flqrgnkx\n";
inline constexpr auto expected_result_p1 = Result{8108};
inline constexpr auto expected_result_p2 = Result{1242};

inline constexpr auto puzzle_expected_p1 = Result{8190};
inline constexpr auto puzzle_expected_p2 = Result{1134};
} // namespace tests

} // namespace aoc::y2017::day14
