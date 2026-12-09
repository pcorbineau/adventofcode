#pragma once
#include <aoc/core.hpp>
#include <aoc/point.hpp>
#include <aoc2019/inputs/day03.hpp>

#include <algorithm>
#include <limits>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2019::day03 {

struct Segment {
    Point<Result> start;
    Point<Result> end;
    Result        steps; // wire length before `start`
};

[[nodiscard]] constexpr auto abs(const Result value) noexcept -> Result {
    return value < 0 ? -value : value;
}

[[nodiscard]] constexpr auto direction(const char letter) noexcept -> Point<Result> {
    switch (letter) {
    case 'U': return {.x = 0, .y = -1};
    case 'D': return {.x = 0, .y = 1};
    case 'L': return {.x = -1, .y = 0};
    default:  return {.x = 1, .y = 0};
    }
}

[[nodiscard]] constexpr auto segments(const std::string_view wire) -> std::vector<Segment> {
    auto position = Point<Result>{.x = 0, .y = 0};
    auto steps    = Result{0};
    return split(wire, ',')
         | std::views::transform([&](const std::string_view move) {
               const auto length = parse_integer<Result>(move.substr(1));
               const auto delta  = direction(move.front());
               const auto start  = position;
               position  = start + Point<Result>{.x = delta.x * length, .y = delta.y * length};
               steps    += length;
               return Segment{.start = start, .end = position, .steps = steps - length};
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto between(
    const Result value,
    const Result first,
    const Result second
) noexcept -> bool {
    return std::min(first, second) <= value and value <= std::max(first, second);
}

// Crossing point of two perpendicular segments, but the origin
[[nodiscard]] constexpr auto crossing(
    const Segment& lhs,
    const Segment& rhs
) -> std::optional<Point<Result>> {
    const auto point = Point<Result>{
        .x = lhs.start.x == lhs.end.x ? lhs.start.x : rhs.start.x,
        .y = lhs.start.y == lhs.end.y ? lhs.start.y : rhs.start.y,
    };
    const auto on = [&](const Segment& segment) {
        return between(point.x, segment.start.x, segment.end.x)
           and between(point.y, segment.start.y, segment.end.y);
    };
    if (point == Point<Result>{.x = 0, .y = 0} or not on(lhs) or not on(rhs)) {
        return std::nullopt;
    }
    return point;
}

// Smallest `cost(point, steps)` over the wire crossings
template <typename Cost>
[[nodiscard]] constexpr auto best_crossing(
    const std::string_view input,
    Cost                   cost
) -> Result {
    const auto wires  = lines(input) | std::ranges::to<std::vector>();
    const auto first  = segments(wires.front());
    const auto second = segments(wires.back());
    const auto steps  = [](const Segment& segment, const Point<Result> point) {
        return segment.steps + abs(point.x - segment.start.x) + abs(point.y - segment.start.y);
    };
    return std::ranges::min(
        std::views::cartesian_product(first, second) | std::views::transform([&](const auto& pair) {
            const auto& [lhs, rhs] = pair;
            const auto point       = crossing(lhs, rhs);
            return point ? cost(*point, steps(lhs, *point) + steps(rhs, *point))
                         : std::numeric_limits<Result>::max();
        })
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return best_crossing(input, [](const Point<Result> point, const Result) {
        return abs(point.x) + abs(point.y);
    });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return best_crossing(input, [](const Point<Result>, const Result steps) { return steps; });
}

namespace tests {
inline constexpr auto input              = R"(R8,U5,L5,D3
U7,R6,D4,L4
)";
inline constexpr auto expected_result_p1 = Result{6};
inline constexpr auto expected_result_p2 = Result{30};

inline constexpr auto puzzle_expected_p1 = Result{207};
inline constexpr auto puzzle_expected_p2 = Result{21196};
} // namespace tests

} // namespace aoc::y2019::day03
