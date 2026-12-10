#pragma once
#include <aoc/ocr.hpp>
#include <aoc/text.hpp>
#include <aoc2016/inputs/day08.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2016::day08 {

inline constexpr auto lit = '#';

using Screen = std::vector<std::string>;

[[nodiscard]] constexpr auto display(
    const std::string_view input,
    const usize            width,
    const usize            height
) -> Screen {
    auto screen = Screen(height, std::string(width, '.'));
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        const auto words = split(line, ' ') | std::ranges::to<std::vector>();
        if (words.at(0) == "rect") {
            const auto cross = words.at(1).find('x');
            const auto wide  = parse_integer<usize>(words.at(1).substr(0, cross));
            const auto tall  = parse_integer<usize>(words.at(1).substr(cross + 1));
            // cppcheck-suppress constParameterReference
            std::ranges::for_each(screen | std::views::take(tall), [&](std::string& row) {
                std::ranges::fill(row | std::views::take(wide), lit);
            });
            return;
        }
        // "rotate row y=0 by 4"
        const auto index = parse_integer<usize>(words.at(2).substr(std::string_view{"y="}.size()));
        const auto by    = parse_integer<usize>(words.at(4));
        if (words.at(1) == "row") {
            auto& row = screen.at(index);
            std::ranges::rotate(row, row.end() - static_cast<isize>(by % width));
            return;
        }
        auto column = screen
                    | std::views::transform([&](const std::string& row) { return row.at(index); })
                    | std::ranges::to<std::string>();
        std::ranges::rotate(column, column.end() - static_cast<isize>(by % height));
        std::ranges::for_each(std::views::iota(usize{0}, height), [&](const usize y) {
            screen.at(y).at(index) = column.at(y);
        });
    });
    return screen;
}

[[nodiscard]] constexpr auto lit_pixels(const Screen& screen) -> Result {
    return std::ranges::count(screen | std::views::join, lit);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return lit_pixels(display(input, 50, 6));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    return ocr(
        display(input, 50, 6) | std::views::join_with('\n') | std::ranges::to<std::string>()
    );
}

namespace tests {
inline constexpr auto input        = R"(rect 3x2
rotate column x=1 by 1
rotate row y=0 by 4
rotate column x=1 by 1
)";
inline constexpr auto width        = usize{7};
inline constexpr auto height       = usize{3};
// clang-format off
inline constexpr auto expected_display = std::to_array<std::string_view>({
    ".#..#.#",
    "#.#....",
    ".#.....",
});
// clang-format on
inline constexpr auto expected_lit = Result{6};

inline constexpr auto puzzle_expected_p1 = Result{121};
inline constexpr auto puzzle_expected_p2 = std::string_view{"RURUCEOEIL"};
} // namespace tests

} // namespace aoc::y2016::day08
