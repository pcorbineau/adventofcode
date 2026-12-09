#pragma once
#include <aoc/core.hpp>
#include <aoc2017/inputs/day21.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2017::day21 {

using Square = std::vector<std::string>;

inline constexpr auto start = std::string_view{".#./..#/###"};

[[nodiscard]] constexpr auto parse_square(const std::string_view text) -> Square {
    return split(text, '/') | std::views::transform([](const std::string_view row) {
               return std::string{row};
           })
         | std::ranges::to<std::vector>();
}

// Bits of the lit pixels, row-major
[[nodiscard]] constexpr auto key(const Square& square) -> usize {
    return std::ranges::fold_left(square | std::views::join, usize{0},
                                  [](const usize bits, const char pixel) {
                                      return (bits * 2) + usize{pixel == '#'};
                                  });
}

[[nodiscard]] constexpr auto transposed(const Square& square) -> Square {
    return std::views::iota(usize{0}, square.size()) | std::views::transform([&](const usize col) {
               return square | std::views::transform([col](const std::string& row) {
                          return row.at(col);
                      })
                    | std::ranges::to<std::string>();
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto mirrored(Square square) -> Square {
    std::ranges::for_each(square, [](std::string& row) { std::ranges::reverse(row); });
    return square;
}

// Enhancement of every 2x2 (index 0) and 3x3 (index 1) square, by key
struct Rules {
    std::array<std::vector<Square>, 2> outputs{
        std::vector<Square>(usize{1} << 4U), std::vector<Square>(usize{1} << 9U)
    };

    [[nodiscard]] constexpr auto enhance(const Square& square) const -> const Square& {
        return outputs.at(square.size() - 2).at(key(square));
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Rules {
    auto rules = Rules{};
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        const auto arrow  = line.find(" => ");
        const auto output = parse_square(line.substr(arrow + 4));
        auto       square = parse_square(line.substr(0, arrow));
        // The 8 rotations and flips: alternately transpose and mirror
        std::ranges::for_each(std::views::iota(0, 8), [&](const int turn) {
            rules.outputs.at(square.size() - 2).at(key(square)) = output;
            square = turn % 2 == 0 ? transposed(square) : mirrored(square);
        });
    });
    return rules;
}

// The `block` x `block` square at block position (`row`, `col`) of `grid`
[[nodiscard]] constexpr auto block_of(
    const Square& grid,
    const usize   block,
    const usize   row,
    const usize   col
) -> Square {
    return std::views::iota(usize{0}, block) | std::views::transform([&](const usize line) {
               return grid.at((row * block) + line).substr(col * block, block);
           })
         | std::ranges::to<std::vector>();
}

// The grid after one iteration
[[nodiscard]] constexpr auto enhance(
    const Rules&  rules,
    const Square& grid
) -> Square {
    const auto block    = grid.size() % 2 == 0 ? usize{2} : usize{3};
    const auto blocks   = grid.size() / block;
    const auto enhanced = std::views::iota(usize{0}, blocks * blocks)
                        | std::views::transform([&](const usize index) {
                              return rules.enhance(
                                  block_of(grid, block, index / blocks, index % blocks)
                              );
                          })
                        | std::ranges::to<std::vector>();
    const auto out = block + 1;
    return std::views::iota(usize{0}, blocks * out) | std::views::transform([&](const usize line) {
               return std::views::iota(usize{0}, blocks)
                    | std::views::transform([&](const usize col) {
                          return enhanced.at(((line / out) * blocks) + col).at(line % out);
                      })
                    | std::views::join | std::ranges::to<std::string>();
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto square_of(const usize bits) -> Square {
    return std::views::iota(usize{0}, usize{3}) | std::views::transform([bits](const usize row) {
               return std::views::iota(usize{0}, usize{3})
                    | std::views::transform([bits, row](const usize col) {
                          return ((bits >> (8 - (row * 3) - col)) & 1U) == 1 ? '#' : '.';
                      })
                    | std::ranges::to<std::string>();
           })
         | std::ranges::to<std::vector>();
}

// A 3x3 square becomes nine independent 3x3 squares every 3 iterations:
// count the squares of each kind, then finish the last iterations directly
[[nodiscard]] constexpr auto lit_after(
    const std::string_view input,
    const usize            iterations
) -> Result {
    constexpr auto kinds   = usize{1} << 9U;
    const auto     rules   = parse_input(input);
    const auto     iterate = [&](const usize bits, const usize times) {
        return std::ranges::fold_left(std::views::iota(usize{0}, times), square_of(bits),
                                      [&](const Square& square, const usize /*iteration*/) {
                                          return enhance(rules, square);
                                      });
    };
    const auto present = [kinds](const std::vector<Result>& counts) {
        return std::views::iota(usize{0}, kinds)
             | std::views::filter([&counts](const usize bits) { return counts.at(bits) > 0; });
    };

    auto counts = std::vector<Result>(kinds, 0);
    ++counts.at(key(parse_square(start)));
    std::ranges::for_each(std::views::iota(usize{0}, iterations / 3), [&](const usize /*round*/) {
        auto next = std::vector<Result>(kinds, 0);
        std::ranges::for_each(present(counts), [&](const usize bits) {
            const auto grid = iterate(bits, 3);
            std::ranges::for_each(std::views::iota(usize{0}, usize{9}), [&](const usize index) {
                next.at(key(block_of(grid, 3, index / 3, index % 3))) += counts.at(bits);
            });
        });
        counts = std::move(next);
    });
    return sum(present(counts) | std::views::transform([&](const usize bits) {
                   const auto grid = iterate(bits, iterations % 3);
                   return counts.at(bits) * std::ranges::count(grid | std::views::join, '#');
               }));
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            iterations = 5
) -> Result {
    return lit_after(input, iterations);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return lit_after(input, 18);
}

namespace tests {
inline constexpr auto input              = "../.# => ##./#../...\n"
                                           ".#./..#/### => #..#/..../..../#..#\n";
inline constexpr auto iterations         = usize{2};
inline constexpr auto expected_result_p1 = Result{12};

inline constexpr auto puzzle_expected_p1 = Result{194};
inline constexpr auto puzzle_expected_p2 = Result{2536879};
} // namespace tests

} // namespace aoc::y2017::day21
