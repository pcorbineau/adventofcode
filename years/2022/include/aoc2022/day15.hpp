#pragma once
#include <aoc/text.hpp>
#include <aoc2022/inputs/day15.hpp>

#include <algorithm>
#include <array>
#include <limits>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day15 {

struct Sensor {
    Result x;
    Result y;
    Result range; // Manhattan distance to its beacon
    Result beacon_x;
    Result beacon_y;

    [[nodiscard]] constexpr auto covers(
        const Result px,
        const Result py
    ) const noexcept -> bool {
        return distance(x - px) + distance(y - py) <= range;
    }

    [[nodiscard]] static constexpr auto distance(const Result delta) noexcept -> Result {
        return delta < 0 ? -delta : delta;
    }
};

[[nodiscard]] constexpr auto parse_sensors(const std::string_view input) -> std::vector<Sensor> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               // "Sensor at x=2, y=18: closest beacon is at x=-2, y=15"
               const auto values = integers<Result>(line);
               return Sensor{
                   .x     = values.at(0),
                   .y     = values.at(1),
                   .range = Sensor::distance(values.at(0) - values.at(2))
                          + Sensor::distance(values.at(1) - values.at(3)),
                   .beacon_x = values.at(2),
                   .beacon_y = values.at(3),
               };
           })
         | std::ranges::to<std::vector>();
}

struct Interval {
    Result first;
    Result last;

    constexpr auto operator<=>(const Interval&) const = default;
};

// Positions of row `row` where no beacon can be
[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const Result           row = 2'000'000
) -> Result {
    const auto sensors   = parse_sensors(input);
    auto       intervals = sensors
                   | std::views::filter([row](const Sensor& sensor) {
                         return Sensor::distance(sensor.y - row) <= sensor.range;
                     })
                   | std::views::transform([row](const Sensor& sensor) {
                         const auto reach = sensor.range - Sensor::distance(sensor.y - row);
                         return Interval{.first = sensor.x - reach, .last = sensor.x + reach};
                     })
                   | std::ranges::to<std::vector>();
    std::ranges::sort(intervals);
    const auto covered = std::ranges::fold_left(
        intervals,
        Interval{.first = 0, .last = std::numeric_limits<Result>::min()},
        [](const Interval total, const Interval interval) {
            // first: covered count, last: rightmost covered position
            if (interval.last <= total.last) { return total; }
            return Interval{
                .first = total.first + interval.last - std::max(interval.first, total.last + 1) + 1,
                .last  = interval.last,
            };
        }
    );
    auto beacons
        = sensors
        | std::views::filter([row](const Sensor& sensor) { return sensor.beacon_y == row; })
        | std::views::transform(&Sensor::beacon_x)
        | std::ranges::to<std::vector>();
    std::ranges::sort(beacons);
    return covered.first
         - std::ranges::distance(beacons.begin(), std::ranges::unique(beacons).begin());
}

// The lone uncovered position lies where the borders just outside two sensors' ranges cross
[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const Result           limit = 4'000'000
) -> Result {
    const auto sensors = parse_sensors(input);
    const auto borders = [&](const auto offset) {
        return sensors
             | std::views::transform([&](const Sensor& sensor) {
                   return std::array{
                       offset(sensor) - sensor.range - 1,
                       offset(sensor) + sensor.range + 1,
                   };
               })
             | std::views::join
             | std::ranges::to<std::vector>();
    };
    const auto ascending  = borders([](const Sensor& sensor) { return sensor.y - sensor.x; });
    const auto descending = borders([](const Sensor& sensor) { return sensor.y + sensor.x; });
    const auto crossings  = std::views::cartesian_product(ascending, descending);
    const auto found      = std::ranges::find_if(crossings, [&](const auto& crossing) {
        const auto [up, down] = crossing;
        if ((down - up) % 2 != 0) { return false; }
        const auto x = (down - up) / 2;
        const auto y = (down + up) / 2;
        return x >= 0
           and y >= 0
           and x <= limit
           and y <= limit
           and std::ranges::none_of(sensors, [x, y](const Sensor& sensor) {
                   return sensor.covers(x, y);
               });
    });
    const auto [up, down] = *found;
    return (((down - up) / 2) * 4'000'000) + ((down + up) / 2);
}

namespace tests {
inline constexpr auto input              = R"(Sensor at x=2, y=18: closest beacon is at x=-2, y=15
Sensor at x=9, y=16: closest beacon is at x=10, y=16
Sensor at x=13, y=2: closest beacon is at x=15, y=3
Sensor at x=12, y=14: closest beacon is at x=10, y=16
Sensor at x=10, y=20: closest beacon is at x=10, y=16
Sensor at x=14, y=17: closest beacon is at x=10, y=16
Sensor at x=8, y=7: closest beacon is at x=2, y=10
Sensor at x=2, y=0: closest beacon is at x=2, y=10
Sensor at x=0, y=11: closest beacon is at x=2, y=10
Sensor at x=20, y=14: closest beacon is at x=25, y=17
Sensor at x=17, y=20: closest beacon is at x=21, y=22
Sensor at x=16, y=7: closest beacon is at x=15, y=3
Sensor at x=14, y=3: closest beacon is at x=15, y=3
Sensor at x=20, y=1: closest beacon is at x=15, y=3
)";
inline constexpr auto row                = Result{10};
inline constexpr auto limit              = Result{20};
inline constexpr auto expected_result_p1 = Result{26};
inline constexpr auto expected_result_p2 = Result{56000011};

inline constexpr auto puzzle_expected_p1 = Result{4919281};
inline constexpr auto puzzle_expected_p2 = Result{12630143363767};
} // namespace tests

} // namespace aoc::y2022::day15
