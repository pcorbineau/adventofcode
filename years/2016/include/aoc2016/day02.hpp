#pragma once
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2016/inputs/day02.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <span>
#include <string>
#include <string_view>

namespace aoc::y2016::day02 {

inline constexpr auto square_keypad = std::to_array<std::string_view>({"123", "456", "789"});

// clang-format off
inline constexpr auto diamond_keypad = std::to_array<std::string_view>({
    "  1  ",
    " 234 ",
    "56789",
    " ABC ",
    "  D  ",
});
// clang-format on

[[nodiscard]] constexpr auto key_at(
    const std::span<const std::string_view> keypad,
    const Point<isize>                      point
) -> char {
    const auto inside = point.y >= 0
                    and point.y < std::ssize(keypad)
                    and point.x >= 0
                    and point.x < std::ssize(keypad.front());
    return inside
             ? keypad.subspan(static_cast<usize>(point.y)).front().at(static_cast<usize>(point.x))
             : ' ';
}

[[nodiscard]] constexpr auto offset(const char move) -> Point<isize> {
    switch (move) {
    case 'U': return {.x = 0, .y = -1};
    case 'D': return {.x = 0, .y = 1};
    case 'L': return {.x = -1, .y = 0};
    default:  return {.x = 1, .y = 0};
    }
}

[[nodiscard]] constexpr auto code(
    const std::string_view                  input,
    const std::span<const std::string_view> keypad
) -> std::string {
    const auto row = std::ranges::find_if(keypad, [](const std::string_view keys) {
        return keys.contains('5');
    });
    auto       key = Point<isize>{
              .x = static_cast<isize>(row->find('5')),
              .y = std::ranges::distance(keypad.begin(), row),
    };
    return lines(input)
         | std::views::transform([&](const std::string_view moves) {
               key = std::ranges::fold_left(
                   moves,
                   key,
                   [&](const Point<isize> from, const char move) {
                       const auto to = from + offset(move);
                       return key_at(keypad, to) == ' ' ? from : to;
                   }
               );
               return key_at(keypad, key);
           })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return code(input, square_keypad);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return code(input, diamond_keypad);
}

namespace tests {
inline constexpr auto input              = R"(ULL
RRDDD
LURDL
UUUUD
)";
inline constexpr auto expected_result_p1 = std::string_view{"1985"};
inline constexpr auto expected_result_p2 = std::string_view{"5DB3"};

inline constexpr auto puzzle_expected_p1 = std::string_view{"69642"};
inline constexpr auto puzzle_expected_p2 = std::string_view{"8CB23"};
} // namespace tests

} // namespace aoc::y2016::day02
