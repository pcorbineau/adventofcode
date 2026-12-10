#pragma once
#include <aoc/text.hpp>
#include <aoc2019/inputs/day08.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2019::day08 {

[[nodiscard]] constexpr auto layers(
    const std::string_view input,
    const usize            size
) {
    return strip(input) | std::views::chunk(size) | to_string_view;
}

// Ones times twos of the layer with the fewest zeros
[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            width  = 25,
    const usize            height = 6
) -> Result {
    const auto layer = std::ranges::min(layers(input, width * height), {}, [](const auto& pixels) {
        return std::ranges::count(pixels, '0');
    });
    return std::ranges::count(layer, '1') * std::ranges::count(layer, '2');
}

// Decoded image, one line per row, '#' for white
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const usize            width  = 25,
    const usize            height = 6
) -> std::string {
    const auto stack = layers(input, width * height) | std::ranges::to<std::vector>();
    const auto pixel = [&](const usize index) {
        const auto top = *std::ranges::find_if(stack, [&](const std::string_view layer) {
            return layer.at(index) != '2';
        });
        return top.at(index) == '1' ? '#' : '.';
    };
    return std::views::iota(usize{0}, width * height)
         | std::views::transform(pixel)
         | std::views::chunk(width)
         | std::views::join_with('\n')
         | std::ranges::to<std::string>();
}

namespace tests {
inline constexpr auto input_p1           = "123456789012";
inline constexpr auto width_p1           = usize{3};
inline constexpr auto height_p1          = usize{2};
inline constexpr auto input_p2           = "0222112222120000";
inline constexpr auto width_p2           = usize{2};
inline constexpr auto height_p2          = usize{2};
inline constexpr auto expected_result_p1 = Result{1};
inline constexpr auto expected_result_p2 = ".#\n#.";

inline constexpr auto puzzle_expected_p1 = Result{2480};
inline constexpr auto puzzle_expected_p2 = R"(####.#...####..#....#..#.
...#.#...##..#.#....#..#.
..#...#.#.###..#....####.
.#.....#..#..#.#....#..#.
#......#..#..#.#....#..#.
####...#..###..####.#..#.)";
} // namespace tests

} // namespace aoc::y2019::day08
