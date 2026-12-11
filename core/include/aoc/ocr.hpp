#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

namespace aoc {

// 4x6 capital letters drawn by some puzzles, '#' lit, one string per letter, rows concatenated
// clang-format off
inline constexpr auto ocr_font = std::to_array<std::pair<char, std::string_view>>({
    {'A', ".##.#..##..######..##..#"}, {'B', "###.#..####.#..##..####."},
    {'C', ".##.#..##...#...#..#.##."}, {'E', "#####...###.#...#...####"},
    {'F', "#####...###.#...#...#..."}, {'G', ".##.#..##...#.###..#.###"},
    {'H', "#..##..######..##..##..#"}, {'I', ".###..#...#...#...#..###"},
    {'J', "..##...#...#...##..#.##."}, {'K', "#..##.#.##..#.#.#.#.#..#"},
    {'L', "#...#...#...#...#...####"}, {'O', ".##.#..##..##..##..#.##."},
    {'P', "###.#..##..####.#...#..."}, {'R', "###.#..##..####.#.#.#..#"},
    {'S', ".####...#....##....####."}, {'U', "#..##..##..##..##..#.##."},
    {'Y', "#...#....#.#..#...#...#."}, {'Z', "####...#..#..#..#...####"},
});
// clang-format on

// Reads the letters of a 6 rows screen ('#' lit, rows separated by '\n', letters 5 columns
// apart); unknown letters become '?'
[[nodiscard]] constexpr auto ocr(const std::string_view screen) -> std::string {
    constexpr auto letter_width = usize{5};
    constexpr auto rows         = usize{6};
    const auto     width        = screen.find('\n');
    const auto     pixel        = [&](const usize letter, const usize cell) {
        const auto index = ((cell / 4) * (width + 1)) + (letter * letter_width) + (cell % 4);
        return screen.at(index) == '#' ? '#' : '.';
    };
    return std::views::iota(usize{0}, (width + 1) / letter_width)
         | std::views::transform([&](const usize letter) {
               const auto glyph
                   = std::views::iota(usize{0}, rows * 4)
                   | std::views::transform([&](const usize cell) { return pixel(letter, cell); })
                   | std::ranges::to<std::string>();
               // NOLINTNEXTLINE(readability-qualified-auto): the iterator is a class on MSVC
               const auto found
                   = std::ranges::find(ocr_font, glyph, &std::pair<char, std::string_view>::second);
               return found == ocr_font.end() ? '?' : found->first;
           })
         | std::ranges::to<std::string>();
}

} // namespace aoc
