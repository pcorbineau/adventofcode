#pragma once
#include <aoc/point.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day06.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2018::day06 {

using Coordinate = Point<isize>;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Coordinate> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto values = integers<isize>(line);
               return Coordinate{.x = values.at(0), .y = values.at(1)};
           })
         | std::ranges::to<std::vector>();
}

// Inclusive bounding box of the coordinates
struct Box {
    Coordinate min;
    Coordinate max;

    [[nodiscard]] constexpr auto points() const {
        return std::views::cartesian_product(
                   std::views::iota(min.y, max.y + 1),
                   std::views::iota(min.x, max.x + 1)
               )
             | std::views::transform([](const auto& point) {
                   return Coordinate{.x = std::get<1>(point), .y = std::get<0>(point)};
               });
    }

    [[nodiscard]] constexpr auto on_border(const Coordinate point) const -> bool {
        return point.x == min.x or point.y == min.y or point.x == max.x or point.y == max.y;
    }
};

[[nodiscard]] constexpr auto bounding_box(const std::vector<Coordinate>& coordinates) -> Box {
    const auto [min_x, max_x]
        = std::ranges::minmax(coordinates | std::views::transform(&Coordinate::x));
    const auto [min_y, max_y]
        = std::ranges::minmax(coordinates | std::views::transform(&Coordinate::y));
    return {.min = {.x = min_x, .y = min_y}, .max = {.x = max_x, .y = max_y}};
}

// Largest finite area of the points closest to a single coordinate
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto coordinates = parse_input(input);
    const auto box         = bounding_box(coordinates);
    // Area of each coordinate, the last one counting the ties; -1 once infinite
    auto       areas       = std::vector<Result>(coordinates.size() + 1);
    std::ranges::for_each(box.points(), [&](const Coordinate point) {
        const auto distances = coordinates
                             | std::views::transform([point](const Coordinate coordinate) {
                                   return manhattan(point - coordinate);
                               })
                             | std::ranges::to<std::vector>();
        const auto closest = std::ranges::min(distances);
        const auto owner   = std::ranges::count(distances, closest) == 1
                               ? index_of(distances, closest)
                               : coordinates.size();
        auto&      area    = areas.at(owner);
        area               = box.on_border(point) ? -1 : area + (area < 0 ? 0 : 1);
    });
    areas.pop_back();
    return std::ranges::max(areas);
}

// Size of the region within `limit` total distance of every coordinate
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const isize            limit = 10000
) -> Result {
    const auto coordinates = parse_input(input);
    // Total distance is separable: x and y contribute independently
    const auto totals      = [&](const auto axis, const isize from, const isize to) {
        return std::views::iota(from, to + 1)
             | std::views::transform([&](const isize value) {
                   return sum<isize>(
                       coordinates | std::views::transform([&](const Coordinate coordinate) {
                           const auto offset = std::invoke(axis, coordinate) - value;
                           return offset < 0 ? -offset : offset;
                       })
                   );
               })
             | std::views::filter([limit](const isize total) { return total < limit; })
             | std::ranges::to<std::vector>();
    };
    const auto box    = bounding_box(coordinates);
    const auto margin = limit / std::ssize(coordinates);
    const auto xs     = totals(&Coordinate::x, box.min.x - margin, box.max.x + margin);
    const auto ys     = totals(&Coordinate::y, box.min.y - margin, box.max.y + margin);
    return static_cast<Result>(
        std::ranges::count_if(std::views::cartesian_product(xs, ys), [limit](const auto& pair) {
            return std::get<0>(pair) + std::get<1>(pair) < limit;
        })
    );
}

namespace tests {
inline constexpr auto input              = R"(1, 1
1, 6
8, 3
3, 4
5, 5
8, 9
)";
inline constexpr auto limit              = isize{32};
inline constexpr auto expected_result_p1 = Result{17};
inline constexpr auto expected_result_p2 = Result{16};

inline constexpr auto puzzle_expected_p1 = Result{3276};
inline constexpr auto puzzle_expected_p2 = Result{38380};
} // namespace tests

} // namespace aoc::y2018::day06
