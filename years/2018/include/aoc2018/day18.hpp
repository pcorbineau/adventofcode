#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day18.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2018::day18 {

// Area surrounded by a border of open ground, row-major
struct Area {
    usize       width;
    std::string acres;

    constexpr auto operator==(const Area&) const -> bool = default;

    [[nodiscard]] constexpr auto resource_value() const -> Result {
        return std::ranges::count(acres, '|') * std::ranges::count(acres, '#');
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Area {
    const auto rows   = lines(input) | std::ranges::to<std::vector>();
    const auto width  = rows.front().size() + 2;
    const auto border = std::string(width, '.');
    return {
        .width = width,
        .acres = border
               + (rows
                  | std::views::transform([](const std::string_view row) {
                        return "." + std::string{row} + ".";
                    })
                  | std::views::join
                  | std::ranges::to<std::string>())
               + border,
    };
}

// Number of `kind` acres in the 3x3 block around each acre (rows of sums, then sums of rows)
[[nodiscard]] constexpr auto block_counts(
    const Area& area,
    const char  kind
) -> std::vector<u8> {
    const auto size = area.acres.size();
    auto       rows = std::vector<u8>(size);
    std::ranges::for_each(std::views::iota(usize{1}, size - 1), [&](const usize i) {
        rows.at(i) = static_cast<u8>(
            (area.acres.at(i - 1) == kind ? 1 : 0)
            + (area.acres.at(i) == kind ? 1 : 0)
            + (area.acres.at(i + 1) == kind ? 1 : 0)
        );
    });
    auto blocks = std::vector<u8>(size);
    std::ranges::for_each(std::views::iota(area.width, size - area.width), [&](const usize i) {
        blocks.at(i)
            = static_cast<u8>(rows.at(i - area.width) + rows.at(i) + rows.at(i + area.width));
    });
    return blocks;
}

[[nodiscard]] constexpr auto next_minute(const Area& area) -> Area {
    const auto trees       = block_counts(area, '|');
    const auto lumberyards = block_counts(area, '#');
    auto       next        = area;
    std::ranges::for_each(std::views::iota(usize{0}, area.acres.size()), [&](const usize i) {
        const auto column = i % area.width;
        if (i < area.width
            or i >= area.acres.size() - area.width
            or column == 0
            or column == area.width - 1) {
            return;
        }
        // Block counts include the acre itself
        switch (area.acres.at(i)) {
        case '.': next.acres.at(i) = trees.at(i) >= 3 ? '|' : '.'; break;
        case '|': next.acres.at(i) = lumberyards.at(i) >= 3 ? '#' : '|'; break;
        default:  next.acres.at(i) = lumberyards.at(i) >= 2 and trees.at(i) >= 1 ? '#' : '.'; break;
        }
    });
    return next;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto area = parse_input(input);
    std::ranges::for_each(std::views::iota(0, 10), [&](int) { area = next_minute(area); });
    return area.resource_value();
}

// The area ends up cycling
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    constexpr auto minutes = usize{1'000'000'000};
    auto           history = std::vector{parse_input(input)};
    auto           start   = usize{0};
    repeat_until([&] {
        history.push_back(next_minute(history.back()));
        start = index_of(history, history.back());
        return start + 1 < history.size();
    });
    const auto period = history.size() - 1 - start;
    return history.at(start + ((minutes - start) % period)).resource_value();
}

namespace tests {
inline constexpr auto input              = R"(.#.#...|#.
.....#|##|
.|..|...#.
..|#.....#
#.#|||#|#|
...#.||...
.|....|...
||...#|.#|
|.||||..|.
...#.|..|.
)";
inline constexpr auto expected_result_p1 = Result{1147};

inline constexpr auto puzzle_expected_p1 = Result{466312};
inline constexpr auto puzzle_expected_p2 = Result{176782};
} // namespace tests

} // namespace aoc::y2018::day18
