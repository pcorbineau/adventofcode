#pragma once
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day14.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day14 {

// Sand never spreads farther than its fall height from x = 500
inline constexpr auto cave_width = isize{1000};
inline constexpr auto source     = Point<isize>{.x = 500, .y = 0};

inline constexpr auto falls = std::to_array<Point<isize>>({
    {.x = 0, .y = 1},
    {.x = -1, .y = 1},
    {.x = 1, .y = 1},
});

struct Cave {
    isize             lowest_rock{0};
    std::vector<bool> blocked;

    [[nodiscard]] constexpr auto at(const Point<isize> point) -> std::vector<bool>::reference {
        return blocked.at(static_cast<usize>((point.y * cave_width) + point.x));
    }
};

[[nodiscard]] constexpr auto sign(const isize value) noexcept -> isize {
    return static_cast<isize>(value > 0) - static_cast<isize>(value < 0);
}

[[nodiscard]] constexpr auto parse_cave(const std::string_view input) -> Cave {
    const auto paths = lines(input)
                     | std::views::transform([](const std::string_view line) {
                           return integers<isize>(line)
                                | std::views::chunk(2)
                                | std::views::transform([](const auto pair) {
                                      return Point<isize>{.x = pair.front(), .y = pair.back()};
                                  })
                                | std::ranges::to<std::vector>();
                       })
                     | std::ranges::to<std::vector>();
    auto cave = Cave{};
    cave.lowest_rock
        = std::ranges::max(paths | std::views::join | std::views::transform(&Point<isize>::y));
    cave.blocked.resize(static_cast<usize>((cave.lowest_rock + 2) * cave_width));
    std::ranges::for_each(
        paths | std::views::transform(std::views::pairwise) | std::views::join,
        [&](const auto segment) {
            const auto [from, to] = segment;
            const auto step  = Point<isize>{.x = sign(to.x - from.x), .y = sign(to.y - from.y)};
            auto       point = from;
            cave.at(point)   = true;
            repeat_until([&] {
                if (point == to) { return true; }
                point          = point + step;
                cave.at(point) = true;
                return false;
            });
        }
    );
    return cave;
}

// Units of sand at rest, each one dropped from where the previous one left the fall path
[[nodiscard]] constexpr auto rested_sand(
    const std::string_view input,
    const bool             has_floor
) -> Result {
    auto       cave    = parse_cave(input);
    const auto floor_y = cave.lowest_rock + 2;
    auto       path    = std::vector<Point<isize>>{source};
    auto       rested  = Result{0};
    repeat_until([&] {
        const auto sand = path.back();
        if (not has_floor and sand.y > cave.lowest_rock) { return true; }
        // NOLINTNEXTLINE(readability-qualified-auto): the iterator is a class on MSVC
        const auto fall = std::ranges::find_if(falls, [&](const Point<isize> offset) {
            const auto next = sand + offset;
            return next.y < floor_y and not cave.at(next);
        });
        if (fall != falls.end()) {
            path.push_back(sand + *fall);
            return false;
        }
        cave.at(sand) = true;
        ++rested;
        path.pop_back();
        return path.empty();
    });
    return rested;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return rested_sand(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return rested_sand(input, true);
}

namespace tests {
inline constexpr auto input              = R"(498,4 -> 498,6 -> 496,6
503,4 -> 502,4 -> 502,9 -> 494,9
)";
inline constexpr auto expected_result_p1 = Result{24};
inline constexpr auto expected_result_p2 = Result{93};

inline constexpr auto puzzle_expected_p1 = Result{1078};
inline constexpr auto puzzle_expected_p2 = Result{30157};
} // namespace tests

} // namespace aoc::y2022::day14
