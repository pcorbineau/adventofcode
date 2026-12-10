#pragma once
#include <aoc/text.hpp>
#include <aoc2021/inputs/day20.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day20 {

struct Image {
    isize           size;
    std::vector<u8> pixels;     // size x size, row-major, 1 when lit
    u8              background; // every pixel outside
};

// The image grows by one pixel on each side
[[nodiscard]] constexpr auto enhance(
    const std::vector<u8>& algorithm,
    const Image&           image
) -> Image {
    const auto size = image.size + 2;
    const auto lit  = [&](const isize x, const isize y) -> usize {
        return x < 0 or y < 0 or x >= image.size or y >= image.size
                  ? image.background
                  : image.pixels.at(static_cast<usize>((y * image.size) + x));
    };
    return {
        .size   = size,
        .pixels = std::views::iota(isize{0}, size * size)
                | std::views::transform([&](const isize index) {
                      const auto x    = (index % size) - 1;
                      const auto y    = (index / size) - 1;
                      const auto code = std::ranges::fold_left(
                          std::views::iota(isize{0}, isize{9}),
                          usize{0},
                          [&](const usize bits, const isize cell) {
                              return (bits * 2) + lit(x + (cell % 3) - 1, y + (cell / 3) - 1);
                          }
                      );
                      return algorithm.at(code);
                  })
                | std::ranges::to<std::vector>(),
        // Index of a 3x3 square all lit (9 bits set) or all dark
        .background = algorithm.at(image.background == 1 ? (1U << 9U) - 1 : 0),
    };
}

[[nodiscard]] constexpr auto lit_after(
    const std::string_view input,
    const i32              steps
) -> Result {
    const auto blocks = paragraphs(input) | std::ranges::to<std::vector>();
    const auto is_lit
        = std::views::transform([](const char pixel) { return static_cast<u8>(pixel == '#'); });
    const auto algorithm
        = lines(blocks.at(0)) | std::views::join | is_lit | std::ranges::to<std::vector>();
    const auto rows  = lines(blocks.at(1)) | std::ranges::to<std::vector>();
    const auto image = std::ranges::fold_left(
        std::views::iota(0, steps),
        Image{
            .size       = std::ssize(rows),
            .pixels     = rows | std::views::join | is_lit | std::ranges::to<std::vector>(),
            .background = 0,
        },
        [&](const Image& current, const i32) { return enhance(algorithm, current); }
    );
    return std::ranges::count(image.pixels, 1);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return lit_after(input, 2);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return lit_after(input, 50);
}

namespace tests {
// clang-format off
inline constexpr auto input = R"(..#.#..#####.#.#.#.###.##.....###.##.#..###.####..#####..#....#..#..##..##
#..######.###...####..#..#####..##..#.#####...##.#.#..#.##..#.#......#.###
.######.###.####...#.##.##..#..#..#####.....#.#....###..#.##......#.....#.
.#..#..##..#...##.######.####.####.#.#...#.......#..#.#.#...####.##.#.....
.#..#...##.#.##..#...##.#.##..###.#......#.#.......#.#.#.####.###.##...#..
...####.#..#..#.##.#....##..#.####....##...##..#...#......#.#.......#.....
..##..####..#...#.#.#...##..#.#..###..#####........#..####......#..#

#..#.
#....
##..#
..#..
..###
)";
// clang-format on
inline constexpr auto expected_result_p1 = Result{35};
inline constexpr auto expected_result_p2 = Result{3351};

inline constexpr auto puzzle_expected_p1 = Result{5765};
inline constexpr auto puzzle_expected_p2 = Result{18509};
} // namespace tests

} // namespace aoc::y2021::day20
