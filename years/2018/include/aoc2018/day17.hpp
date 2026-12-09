#pragma once
#include <aoc/core.hpp>
#include <aoc/integers.hpp>
#include <aoc2018/inputs/day17.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2018::day17 {

// Vertical or horizontal line of clay
struct Vein {
    isize x_min;
    isize x_max;
    isize y_min;
    isize y_max;
};

// '#' clay, '|' flowing water, '~' settled water
struct Ground {
    isize       left;
    isize       width;
    isize       top;
    isize       bottom;
    std::string cells;

    [[nodiscard]] constexpr auto
    at(const isize x,
       const isize y) -> char& {
        return cells.at(static_cast<usize>((y * width) + x - left));
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Ground {
    const auto veins = lines(input)
                     | std::views::transform([](const std::string_view line) {
                           const auto values = integers<isize>(line);
                           return line.starts_with('x')
                                    ? Vein{.x_min = values.at(0), .x_max = values.at(0), .y_min = values.at(1), .y_max = values.at(2)}
                                    : Vein{.x_min = values.at(1), .x_max = values.at(2), .y_min = values.at(0), .y_max = values.at(0)};
                       })
                     | std::ranges::to<std::vector>();
    const auto left   = std::ranges::min(veins | std::views::transform(&Vein::x_min)) - 1;
    const auto right  = std::ranges::max(veins | std::views::transform(&Vein::x_max)) + 1;
    const auto bottom = std::ranges::max(veins | std::views::transform(&Vein::y_max));
    auto       ground = Ground{
              .left   = left,
              .width  = right - left + 1,
              .top    = std::ranges::min(veins | std::views::transform(&Vein::y_min)),
              .bottom = bottom,
              .cells  = std::string(static_cast<usize>((right - left + 1) * (bottom + 1)), '.'),
    };
    std::ranges::for_each(veins, [&](const Vein& vein) {
        std::ranges::for_each(
            std::views::cartesian_product(
                std::views::iota(vein.x_min, vein.x_max + 1),
                std::views::iota(vein.y_min, vein.y_max + 1)
            ),
            [&](const auto& cell) { ground.at(std::get<0>(cell), std::get<1>(cell)) = '#'; }
        );
    });
    return ground;
}

[[nodiscard]] constexpr auto is_solid(const char cell) -> bool {
    return cell == '#' or cell == '~';
}

// NOLINTBEGIN(misc-no-recursion,bugprone-easily-swappable-parameters)
// Last x reached spreading from `x` in `direction` on row `y`
[[nodiscard]] constexpr auto spread_end(
    Ground&     ground,
    const isize x,
    const isize y,
    const isize direction
) -> isize {
    return (*std::ranges::find_if(
                std::views::iota(isize{0}),
                [&](const isize step) {
                    const auto at = x + (step * direction);
                    return ground.at(at + direction, y) == '#'
                        or not is_solid(ground.at(at, y + 1));
                }
            )
            * direction)
         + x;
}

constexpr auto flow(
    Ground& ground,
    isize   x,
    isize   y
) -> void;

// Water spreading on row y from x, over clay or settled water
constexpr auto spread(
    Ground&     ground,
    const isize x,
    const isize y
) -> void {
    const auto first   = spread_end(ground, x, y, -1);
    const auto last    = spread_end(ground, x, y, 1);
    const auto settled = ground.at(first - 1, y) == '#' and ground.at(last + 1, y) == '#';
    std::ranges::for_each(std::views::iota(first, last + 1), [&](const isize at) {
        ground.at(at, y) = settled ? '~' : '|';
    });
    if (settled) { return; }
    // Falls over the open ends, then spreads again if they filled up
    const auto filled = std::ranges::any_of(std::array{first, last}, [&](const isize end) {
        if (is_solid(ground.at(end, y + 1)) or ground.at(end, y + 1) == '|') { return false; }
        flow(ground, end, y + 1);
        return is_solid(ground.at(end, y + 1));
    });
    if (filled) { spread(ground, x, y); }
}

// Water falling into (x, y)
constexpr auto flow(
    Ground&     ground,
    const isize x,
    const isize y
) -> void {
    ground.at(x, y) = '|';
    if (y == ground.bottom) { return; }
    if (ground.at(x, y + 1) == '.') { flow(ground, x, y + 1); }
    if (is_solid(ground.at(x, y + 1))) { spread(ground, x, y); }
}

// NOLINTEND(misc-no-recursion,bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto fill(const std::string_view input) -> Ground {
    auto ground = parse_input(input);
    flow(ground, 500, 0);
    return ground;
}

[[nodiscard]] constexpr auto count_water(
    const Ground&          ground,
    const std::string_view kinds
) -> Result {
    return std::ranges::count_if(
        ground.cells | std::views::drop(ground.top * ground.width),
        [kinds](const char cell) { return kinds.contains(cell); }
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_water(fill(input), "|~");
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_water(fill(input), "~");
}

namespace tests {
inline constexpr auto input              = R"(x=495, y=2..7
y=7, x=495..501
x=501, y=3..7
x=498, y=2..4
x=506, y=1..2
x=498, y=10..13
x=504, y=10..13
y=13, x=498..504
)";
inline constexpr auto expected_result_p1 = Result{57};
inline constexpr auto expected_result_p2 = Result{29};

inline constexpr auto puzzle_expected_p1 = Result{33004};
inline constexpr auto puzzle_expected_p2 = Result{23294};
} // namespace tests

} // namespace aoc::y2018::day17
