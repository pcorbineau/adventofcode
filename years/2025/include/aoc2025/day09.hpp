#pragma once
#include <aoc2025/core.hpp>
#include <aoc2025/inputs/day09.hpp>
#include <aoc2025/point.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc2025::day09 {

using Tile = Point<Result>;

// Axis-aligned box, bounds included
struct Rectangle {
    Tile low;
    Tile high;

    [[nodiscard]] constexpr auto area() const noexcept -> Result {
        return (high.x - low.x + 1) * (high.y - low.y + 1);
    }
};

[[nodiscard]] constexpr auto bounding(
    const Tile first,
    const Tile second
) -> Rectangle {
    return {
        .low  = {.x = std::min(first.x, second.x), .y = std::min(first.y, second.y)},
        .high = {.x = std::max(first.x, second.x), .y = std::max(first.y, second.y)},
    };
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Tile> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto comma = line.find(',');
               return Tile{
                   .x = parse_integer<Result>(line.substr(0, comma)),
                   .y = parse_integer<Result>(line.substr(comma + 1)),
               };
           })
         | std::ranges::to<std::vector>();
}

// Rectangles with red tiles at two opposite corners
[[nodiscard]] constexpr auto rectangles(const std::vector<Tile>& red) -> std::vector<Rectangle> {
    return std::views::iota(usize{0}, red.size())
         | std::views::transform([&](const usize first) {
               return red
                    | std::views::drop(first + 1)
                    | std::views::transform([&red, first](const Tile second) {
                          return bounding(red.at(first), second);
                      });
           })
         | std::views::join
         | std::ranges::to<std::vector>();
}

// Sides of the loop of red tiles
[[nodiscard]] constexpr auto loop_sides(const std::vector<Tile>& red) -> std::vector<Rectangle> {
    return std::views::iota(usize{0}, red.size())
         | std::views::transform([&](const usize index) {
               return bounding(red.at(index), red.at((index + 1) % red.size()));
           })
         | std::ranges::to<std::vector>();
}

// No side of the loop goes through the inside of `rectangle`
[[nodiscard]] constexpr auto is_inside_loop(
    const Rectangle&              rectangle,
    const std::vector<Rectangle>& sides
) -> bool {
    return std::ranges::none_of(sides, [&](const Rectangle& side) {
        return side.high.x > rectangle.low.x
           and side.low.x < rectangle.high.x
           and side.high.y > rectangle.low.y
           and side.low.y < rectangle.high.y;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::max(
        rectangles(parse_input(input)) | std::views::transform(&Rectangle::area)
    );
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto red        = parse_input(input);
    const auto sides      = loop_sides(red);
    auto       candidates = rectangles(red);
    std::ranges::sort(candidates, std::ranges::greater{}, &Rectangle::area);
    const auto largest = std::ranges::find_if(candidates, [&](const Rectangle& rectangle) {
        return is_inside_loop(rectangle, sides);
    });
    return largest->area();
}

namespace tests {
inline constexpr auto input              = R"(7,1
11,1
11,7
9,7
9,5
2,5
2,3
7,3
)";
inline constexpr auto expected_result_p1 = Result{50};
inline constexpr auto expected_result_p2 = Result{24};

inline constexpr auto puzzle_expected_p1 = Result{4781546175};
inline constexpr auto puzzle_expected_p2 = Result{1573359081};
} // namespace tests

} // namespace aoc2025::day09
