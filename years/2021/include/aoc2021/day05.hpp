#pragma once
#include <aoc/math.hpp>
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day05.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day05 {

[[nodiscard]] constexpr auto sign(const isize value) noexcept -> isize {
    return static_cast<isize>(value > 0) - static_cast<isize>(value < 0);
}

struct Segment {
    Point<isize> from;
    Point<isize> to;
};

[[nodiscard]] constexpr auto parse_segments(const std::string_view input) -> std::vector<Segment> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto values = line
                                 | std::views::split(std::string_view{" -> "})
                                 | to_string_view
                                 | std::views::transform([](const std::string_view point) {
                                       return split(point, ',');
                                   })
                                 | std::views::join
                                 | to_integer<isize>
                                 | std::ranges::to<std::vector>();
               // "0,9 -> 5,9"
               return Segment{
                   .from = {.x = values.at(0), .y = values.at(1)},
                   .to   = {.x = values.at(2), .y = values.at(3)},
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto count_overlaps(
    const std::string_view input,
    const bool             with_diagonals
) -> Result {
    const auto segments = parse_segments(input);
    const auto size
        = 1 + std::ranges::max(segments | std::views::transform([](const Segment& segment) {
                                   return std::max(
                                       {segment.from.x, segment.from.y, segment.to.x, segment.to.y}
                                   );
                               }));
    auto covers = std::vector<u8>(static_cast<usize>(size * size));
    std::ranges::for_each(
        segments | std::views::filter([&](const Segment& segment) {
            return with_diagonals
                or segment.from.x == segment.to.x
                or segment.from.y == segment.to.y;
        }),
        [&](const Segment& segment) {
            const auto delta = segment.to - segment.from;
            const auto step  = Point<isize>{.x = sign(delta.x), .y = sign(delta.y)};
            std::ranges::for_each(
                std::views::iota(isize{0}, 1 + std::max(absolute(delta.x), absolute(delta.y))),
                [&](const isize index) {
                    const auto point = Point<isize>{
                        .x = segment.from.x + (index * step.x),
                        .y = segment.from.y + (index * step.y),
                    };
                    ++covers.at(static_cast<usize>((point.y * size) + point.x));
                }
            );
        }
    );
    return std::ranges::count_if(covers, [](const u8 count) { return count >= 2; });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_overlaps(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_overlaps(input, true);
}

namespace tests {
inline constexpr auto input              = R"(0,9 -> 5,9
8,0 -> 0,8
9,4 -> 3,4
2,2 -> 2,1
7,0 -> 7,4
6,4 -> 2,0
0,9 -> 2,9
3,4 -> 1,4
0,0 -> 8,8
5,5 -> 8,2
)";
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = Result{12};

inline constexpr auto puzzle_expected_p1 = Result{5147};
inline constexpr auto puzzle_expected_p2 = Result{16925};
} // namespace tests

} // namespace aoc::y2021::day05
