#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day17.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2022::day17 {

using Row  = u8;               // bit 6 is the leftmost column
using Rock = std::vector<Row>; // bottom row first

// clang-format off
inline constexpr auto rock_shapes = std::to_array<std::array<Row, 4>>({
    {0b0011110, 0, 0, 0},
    {0b0001000, 0b0011100, 0b0001000, 0},
    {0b0011100, 0b0000100, 0b0000100, 0},
    {0b0010000, 0b0010000, 0b0010000, 0b0010000},
    {0b0011000, 0b0011000, 0, 0},
});
// clang-format on

// Rows compared to recognise a state already seen
inline constexpr auto surface_depth = usize{32};

struct Chamber {
    std::string_view jets;
    std::vector<Row> tower;
    usize            jet{0};
    Result           dropped{0};

    [[nodiscard]] constexpr auto collides(
        const Rock& rock,
        const usize bottom
    ) const -> bool {
        return std::ranges::any_of(std::views::iota(usize{0}, rock.size()), [&](const usize row) {
            return bottom + row < tower.size() and (tower.at(bottom + row) & rock.at(row)) != 0;
        });
    }

    constexpr auto drop() -> void {
        auto rock = rock_shapes.at(static_cast<usize>(dropped % 5))
                  | std::views::take_while([](const Row row) { return row != 0; })
                  | std::ranges::to<Rock>();
        usize bottom = tower.size() + 3;
        repeat_until([&] {
            const auto left   = jets.at(jet) == '<';
            jet               = (jet + 1) % jets.size();
            const auto edge   = left ? Row{0b1000000} : Row{0b0000001};
            const auto pushed = rock
                              | std::views::transform([left](const Row row) {
                                    return static_cast<Row>(left ? row << 1U : row >> 1U);
                                })
                              | std::ranges::to<Rock>();
            if (std::ranges::none_of(rock, [edge](const Row row) { return (row & edge) != 0; })
                and not collides(pushed, bottom)) {
                rock = pushed;
            }
            if (bottom == 0 or collides(rock, bottom - 1)) { return true; }
            --bottom;
            return false;
        });
        tower.resize(std::max(tower.size(), bottom + rock.size()));
        std::ranges::for_each(std::views::iota(usize{0}, rock.size()), [&](const usize row) {
            tower.at(bottom + row) |= rock.at(row);
        });
        ++dropped;
    }
};

struct Snapshot {
    Result           dropped;
    Result           height;
    std::vector<Row> surface;
};

// Tower height after `count` rocks, skipping the repeated cycles
[[nodiscard]] constexpr auto tower_height(
    const std::string_view input,
    const Result           count
) -> Result {
    auto chamber = Chamber{.jets = strip(input), .tower = {}};
    auto seen    = std::vector<std::optional<Snapshot>>(5 * chamber.jets.size());
    auto skipped = Result{0};
    repeat_until([&] {
        if (chamber.dropped == count) { return true; }
        chamber.drop();
        if (skipped != 0 or chamber.tower.size() < surface_depth) { return false; }
        const auto height  = static_cast<Result>(chamber.tower.size());
        auto       surface = chamber.tower
                     | std::views::drop(chamber.tower.size() - surface_depth)
                     | std::ranges::to<std::vector>();
        auto& slot = seen.at(
            (static_cast<usize>(chamber.dropped % 5) * chamber.jets.size()) + chamber.jet
        );
        if (slot.has_value() and slot->surface == surface) {
            const auto period  = chamber.dropped - slot->dropped;
            const auto cycles  = (count - chamber.dropped) / period;
            chamber.dropped   += cycles * period;
            skipped            = cycles * (height - slot->height);
        } else {
            slot = Snapshot{
                .dropped = chamber.dropped,
                .height  = height,
                .surface = std::move(surface),
            };
        }
        return false;
    });
    return static_cast<Result>(chamber.tower.size()) + skipped;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return tower_height(input, 2022);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return tower_height(input, 1'000'000'000'000);
}

namespace tests {
inline constexpr auto input              = R"(>>><<><>><<<>><>>><<<>>><<<><<<>><>><<>>
)";
inline constexpr auto expected_result_p1 = Result{3068};
inline constexpr auto expected_result_p2 = Result{1514285714288};

inline constexpr auto puzzle_expected_p1 = Result{3171};
inline constexpr auto puzzle_expected_p2 = Result{1586627906921};
} // namespace tests

} // namespace aoc::y2022::day17
