#pragma once

#include <aoc/types.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <utility>

namespace aoc {

// Capital letters drawn with '#' on 5x6 cells (4 columns plus a blank spacer for most)
inline constexpr auto letter_width  = usize{5};
inline constexpr auto letter_height = usize{6};

// clang-format off
inline constexpr auto letter_glyphs = std::to_array<std::pair<char, std::string_view>>({
    {'A', ".##.." "#..#." "#..#." "####." "#..#." "#..#."},
    {'B', "###.." "#..#." "###.." "#..#." "#..#." "###.."},
    {'C', ".##.." "#..#." "#...." "#...." "#..#." ".##.."},
    {'E', "####." "#...." "###.." "#...." "#...." "####."},
    {'F', "####." "#...." "###.." "#...." "#...." "#...."},
    {'G', ".##.." "#..#." "#...." "#.##." "#..#." ".###."},
    {'H', "#..#." "#..#." "####." "#..#." "#..#." "#..#."},
    {'I', ".###." "..#.." "..#.." "..#.." "..#.." ".###."},
    {'J', "..##." "...#." "...#." "...#." "#..#." ".##.."},
    {'K', "#..#." "#.#.." "##..." "#.#.." "#.#.." "#..#."},
    {'L', "#...." "#...." "#...." "#...." "#...." "####."},
    {'O', ".##.." "#..#." "#..#." "#..#." "#..#." ".##.."},
    {'P', "###.." "#..#." "#..#." "###.." "#...." "#...."},
    {'R', "###.." "#..#." "#..#." "###.." "#.#.." "#..#."},
    {'S', ".###." "#...." "#...." ".##.." "...#." "###.."},
    {'U', "#..#." "#..#." "#..#." "#..#." "#..#." ".##.."},
    {'Y', "#...#" "#...#" ".#.#." "..#.." "..#.." "..#.."},
    {'Z', "####." "...#." "..#.." ".#..." "#...." "####."},
});
// clang-format on

// Text drawn with '#' on `rows` (any other character is blank), '?' for unknown glyphs
[[nodiscard]] constexpr auto read_letters(const std::span<const std::string> rows) -> std::string {
    const auto letters = rows.front().size() / letter_width;
    return std::views::iota(usize{0}, letters)
         | std::views::transform([&](const usize letter) {
               const auto cell
                   = rows
                   | std::views::take(letter_height)
                   | std::views::transform([&](const std::string& row) {
                         return std::string_view{row}.substr(letter * letter_width, letter_width);
                     })
                   | std::views::join
                   | std::views::transform([](const char pixel) {
                         return pixel == '#' ? '#' : '.';
                     })
                   | std::ranges::to<std::string>();
               const auto* const glyph = std::ranges::find(
                   letter_glyphs,
                   cell,
                   &std::pair<char, std::string_view>::second
               );
               return glyph == letter_glyphs.end() ? '?' : glyph->first;
           })
         | std::ranges::to<std::string>();
}

} // namespace aoc
