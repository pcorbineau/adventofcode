#pragma once
#include <aoc/graph.hpp>
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day15.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2018::day15 {

struct Unit {
    char  kind; // 'E' or 'G'
    usize cell; // row-major index
    isize hit_points;
};

struct Cave {
    usize             width;
    std::string       cells; // units drawn on the map
    std::vector<Unit> units;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Cave {
    const auto rows  = lines(input) | std::ranges::to<std::vector>();
    auto       cells = rows | std::views::join | std::ranges::to<std::string>();
    return {
        .width = rows.front().size(),
        .cells = cells,
        .units = std::views::iota(usize{0}, cells.size())
               | std::views::filter([&](const usize cell) {
                     return cells.at(cell) == 'E' or cells.at(cell) == 'G';
                 })
               | std::views::transform([&](const usize cell) {
                     return Unit{.kind = cells.at(cell), .cell = cell, .hit_points = 200};
                 })
               | std::ranges::to<std::vector>(),
    };
}

// Adjacent cells in reading order
[[nodiscard]] constexpr auto adjacent(
    const Cave& cave,
    const usize cell
)
    -> std::array<
        usize,
        4> {
    return {cell - cave.width, cell - 1, cell + 1, cell + cave.width};
}

[[nodiscard]] constexpr auto open_adjacent(
    const Cave& cave,
    const usize cell
) {
    return adjacent(cave, cell)
         | std::views::filter([&cave](const usize next) { return cave.cells.at(next) == '.'; });
}

[[nodiscard]] constexpr auto enemy_of(const char kind) -> char { return kind == 'E' ? 'G' : 'E'; }

// Moves `unit` one step towards the nearest cell in range of an enemy
constexpr auto move(
    Cave& cave,
    Unit& unit
) -> void {
    const auto enemy = enemy_of(unit.kind);
    if (std::ranges::any_of(adjacent(cave, unit.cell), [&](const usize next) {
            return cave.cells.at(next) == enemy;
        })) {
        return;
    }
    auto in_range = std::vector<bool>(cave.cells.size());
    std::ranges::for_each(
        cave.units | std::views::filter([&](const Unit& other) {
            return other.kind == enemy and other.hit_points > 0;
        }),
        [&](const Unit& other) {
            std::ranges::for_each(open_adjacent(cave, other.cell), [&](const usize cell) {
                in_range.at(cell) = true;
            });
        }
    );
    // Breadth-first search labelling each cell with its first step: seeded in reading order,
    // each layer stays sorted by first step, so a cell keeps its first step in reading order
    auto first_steps = std::vector<usize>(cave.cells.size(), cave.cells.size());
    auto distances   = std::vector<i32>(cave.cells.size(), unreached);
    auto queue       = open_adjacent(cave, unit.cell) | std::ranges::to<std::vector>();
    std::ranges::for_each(queue, [&](const usize cell) {
        first_steps.at(cell) = cell;
        distances.at(cell)   = 1;
    });
    auto head   = usize{0};
    auto target = std::optional<usize>{};
    repeat_until([&] {
        if (head == queue.size()) { return true; }
        const auto cell = queue.at(head++);
        if (target.has_value() and distances.at(cell) > distances.at(*target)) { return true; }
        if (in_range.at(cell) and (not target.has_value() or cell < *target)) { target = cell; }
        std::ranges::for_each(open_adjacent(cave, cell), [&](const usize next) {
            if (distances.at(next) != unreached) { return; }
            distances.at(next)   = distances.at(cell) + 1;
            first_steps.at(next) = first_steps.at(cell);
            queue.push_back(next);
        });
        return false;
    });
    if (not target.has_value()) { return; }
    const auto step          = first_steps.at(*target);
    cave.cells.at(unit.cell) = '.';
    cave.cells.at(step)      = unit.kind;
    unit.cell                = step;
}

// Hits the weakest adjacent enemy
constexpr auto attack(
    Cave&       cave,
    const Unit& unit,
    const isize power
) -> void {
    auto targets = cave.units | std::views::filter([&](const Unit& other) {
                       return other.kind == enemy_of(unit.kind)
                          and other.hit_points > 0
                          and std::ranges::contains(adjacent(cave, unit.cell), other.cell);
                   });
    if (std::ranges::empty(targets)) { return; }
    const auto target  = std::ranges::min(targets, {}, [](const Unit& other) {
        return std::pair{other.hit_points, other.cell};
    });
    auto&      victim  = *std::ranges::find_if(cave.units, [&](const Unit& other) {
        return other.cell == target.cell and other.hit_points > 0;
    });
    victim.hit_points -= power;
    if (victim.hit_points <= 0) { cave.cells.at(victim.cell) = '.'; }
}

// Outcome of the combat, or nothing once an elf dies when `elves_must_survive`
[[nodiscard]] constexpr auto combat(
    Cave        cave,
    const isize elf_power,
    const bool  elves_must_survive
) -> std::optional<Result> {
    const auto alive  = [](const Unit& unit) { return unit.hit_points > 0; };
    const auto elves  = std::ranges::count(cave.units, 'E', &Unit::kind);
    auto       rounds = Result{0};
    auto       over   = false;
    repeat_until([&] {
        std::ranges::sort(cave.units, {}, &Unit::cell);
        std::ranges::for_each(
            std::views::iota(usize{0}, cave.units.size()),
            [&](const usize index) {
                auto& unit = cave.units.at(index);
                if (over or not alive(unit)) { return; }
                over = std::ranges::none_of(cave.units, [&](const Unit& other) {
                    return other.kind == enemy_of(unit.kind) and alive(other);
                });
                if (over) { return; }
                move(cave, unit);
                attack(cave, unit, unit.kind == 'E' ? elf_power : 3);
            }
        );
        std::erase_if(cave.units, [&](const Unit& unit) { return not alive(unit); });
        if (not over) { ++rounds; }
        return over
            or (elves_must_survive and std::ranges::count(cave.units, 'E', &Unit::kind) < elves);
    });
    if (elves_must_survive and std::ranges::count(cave.units, 'E', &Unit::kind) < elves) {
        return std::nullopt;
    }
    return rounds * sum(cave.units | std::views::transform(&Unit::hit_points));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return combat(parse_input(input), 3, false).value_or(0);
}

// Outcome with the lowest elf attack power keeping every elf alive
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto cave = parse_input(input);
    auto       outcomes
        = std::views::iota(isize{4})
        | std::views::transform([&](const isize power) { return combat(cave, power, true); })
        | std::views::filter([](const auto& outcome) { return outcome.has_value(); });
    return (*std::ranges::begin(outcomes)).value_or(0);
}

namespace tests {
inline constexpr auto input              = R"(#######
#.G...#
#...EG#
#.#.#G#
#..G#E#
#.....#
#######
)";
inline constexpr auto expected_result_p1 = Result{27730};
inline constexpr auto expected_result_p2 = Result{4988};

inline constexpr auto puzzle_expected_p1 = Result{228730};
inline constexpr auto puzzle_expected_p2 = Result{33621};
} // namespace tests

} // namespace aoc::y2018::day15
