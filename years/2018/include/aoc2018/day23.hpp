#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2018/inputs/day23.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2018::day23 {

using Position = std::array<Result, 3>;

struct Nanobot {
    Position position;
    Result   radius;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Nanobot> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto values = integers<Result>(line);
               return Nanobot{
                   .position = {values.at(0), values.at(1), values.at(2)},
                   .radius   = values.at(3),
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto absolute(const Result value) -> Result {
    return value < 0 ? -value : value;
}

[[nodiscard]] constexpr auto distance(
    const Position& lhs,
    const Position& rhs
) -> Result {
    return sum(
        std::views::zip_transform(
            [](const Result a, const Result b) { return absolute(a - b); },
            lhs,
            rhs
        )
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto bots      = parse_input(input);
    const auto strongest = std::ranges::max(bots, {}, &Nanobot::radius);
    return std::ranges::count_if(bots, [&](const Nanobot& bot) {
        return distance(bot.position, strongest.position) <= strongest.radius;
    });
}

// Cube of positions from `corner`, `size` wide on each axis
struct Cube {
    isize    bots;   // in range of some position of the cube
    Result   origin; // distance from the origin to the cube
    Result   size;
    Position corner;

    // Most promising first: most bots, then closest, then smallest
    [[nodiscard]] constexpr auto priority() const { return std::tuple{bots, -origin, -size}; }
};

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
// Distance from `point` to the nearest position of the cube
[[nodiscard]] constexpr auto distance_to(
    const Position& point,
    const Position& corner,
    const Result    size
) -> Result {
    return sum(
        std::views::zip_transform(
            [size](const Result value, const Result low) {
                return std::max({Result{0}, low - value, value - (low + size - 1)});
            },
            point,
            corner
        )
    );
}

// NOLINTEND(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto make_cube(
    const std::vector<Nanobot>& bots,
    const Position&             corner,
    const Result                size
) -> Cube {
    return {
        .bots = std::ranges::count_if(
            bots,
            [&](const Nanobot& bot) {
                return distance_to(bot.position, corner, size) <= bot.radius;
            }
        ),
        .origin = distance_to(Position{}, corner, size),
        .size   = size,
        .corner = corner,
    };
}

// Distance to the origin of the closest position in range of the most nanobots: best-first
// search splitting cubes in eight, a cube's bot count bounding those of its positions
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto bots  = parse_input(input);
    const auto reach = std::ranges::max(
        bots | std::views::transform([](const Nanobot& bot) {
            return std::ranges::max(bot.position | std::views::transform(absolute)) + bot.radius;
        })
    );
    auto size = Result{1};
    repeat_until([&] {
        size *= 2;
        return size > reach;
    });
    const auto by_priority
        = [](const Cube& lhs, const Cube& rhs) { return lhs.priority() < rhs.priority(); };
    auto heap = std::vector{make_cube(bots, {-size, -size, -size}, 2 * size)};
    auto best = Cube{};
    repeat_until([&] {
        std::ranges::pop_heap(heap, by_priority);
        best = heap.back();
        heap.pop_back();
        if (best.size == 1) { return true; }
        const auto half = best.size / 2;
        std::ranges::for_each(std::views::iota(0U, 8U), [&](const u32 octant) {
            const auto [x, y, z] = best.corner;
            heap.push_back(make_cube(
                bots,
                {
                    x + (static_cast<Result>(octant & 1U) * half),
                    y + (static_cast<Result>((octant >> 1U) & 1U) * half),
                    z + (static_cast<Result>(octant >> 2U) * half),
                },
                half
            ));
            std::ranges::push_heap(heap, by_priority);
        });
        return false;
    });
    return best.origin;
}

namespace tests {
inline constexpr auto input              = R"(pos=<0,0,0>, r=4
pos=<1,0,0>, r=1
pos=<4,0,0>, r=3
pos=<0,2,0>, r=1
pos=<0,5,0>, r=3
pos=<0,0,3>, r=1
pos=<1,1,1>, r=1
pos=<1,1,2>, r=1
pos=<1,3,1>, r=1
)";
inline constexpr auto expected_result_p1 = Result{7};
inline constexpr auto input_p2           = R"(pos=<10,12,12>, r=2
pos=<12,14,12>, r=2
pos=<16,12,12>, r=4
pos=<14,14,14>, r=6
pos=<50,50,50>, r=200
pos=<10,10,10>, r=5
)";
inline constexpr auto expected_result_p2 = Result{36};

inline constexpr auto puzzle_expected_p1 = Result{510};
inline constexpr auto puzzle_expected_p2 = Result{108889300};
} // namespace tests

} // namespace aoc::y2018::day23
