#pragma once
#include <aoc/iterate.hpp>
#include <aoc/math.hpp>
#include <aoc/text.hpp>
#include <aoc/u64_map.hpp>
#include <aoc2021/inputs/day23.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2021::day23 {

inline constexpr auto stops      = std::array<isize, 7>{0, 1, 3, 5, 7, 9, 10};
inline constexpr auto room_count = usize{4};
inline constexpr auto max_depth  = usize{4};

// Cells: the 7 hallway stops, then each room from top to bottom. 0 is empty, 1..4 is A..D
using Cells                      = std::array<usize, stops.size() + (room_count * max_depth)>;
inline constexpr auto step_costs = std::array<Result, 4>{1, 10, 100, 1000};

[[nodiscard]] constexpr auto entrance(const usize room) noexcept -> isize {
    return 2 + (2 * static_cast<isize>(room));
}

[[nodiscard]] constexpr auto encode(const Cells& cells) -> usize {
    return std::ranges::fold_left(cells, usize{0}, [](const usize code, const usize cell) {
        return (code * 5) + cell;
    });
}

[[nodiscard]] constexpr auto decode(const usize code) -> Cells {
    auto cells = Cells{};
    auto rest  = code;
    std::ranges::for_each(cells | std::views::reverse, [&](usize& cell) {
        cell  = rest % 5;
        rest /= 5;
    });
    return cells;
}

struct Burrow {
    usize depth;

    [[nodiscard]] constexpr auto cell(
        const usize room,
        const usize level
    ) const noexcept -> usize {
        return stops.size() + (room * depth) + level;
    }

    // No amphipod on the hallway strictly between `from` and the entrance of `room`
    [[nodiscard]] static constexpr auto hallway_clear(
        const Cells& cells,
        const isize  from,
        const usize  room
    ) -> bool {
        const auto low  = std::min(from, entrance(room));
        const auto high = std::max(from, entrance(room));
        return std::ranges::none_of(
            std::views::iota(usize{0}, stops.size()),
            [&](const usize stop) {
                return stops.at(stop) > low and stops.at(stop) < high and cells.at(stop) != 0;
            }
        );
    }

    template <typename Relax>
    constexpr auto leave_rooms(
        const Cells& cells,
        const Relax& relax
    ) const -> void {
        std::ranges::for_each(std::views::iota(usize{0}, room_count), [&](const usize room) {
            const auto levels = std::views::iota(usize{0}, depth);
            const auto top    = std::ranges::find_if(levels, [&](const usize level) {
                return cells.at(cell(room, level)) != 0;
            });
            if (top == levels.end()) { return; }
            const auto settled
                = std::ranges::all_of(std::views::iota(*top, depth), [&](const usize level) {
                      return cells.at(cell(room, level)) == room + 1;
                  });
            if (settled) { return; }
            const auto from = cell(room, *top);
            const auto move = [&](const usize stop) {
                const auto steps
                    = static_cast<Result>(*top) + 1 + absolute(stops.at(stop) - entrance(room));
                auto next = cells;
                std::swap(next.at(stop), next.at(from));
                relax(encode(next), steps * step_costs.at(cells.at(from) - 1));
            };
            // Walk away from the entrance on each side until blocked
            const auto free
                = std::views::take_while([&](const usize stop) { return cells.at(stop) == 0; });
            std::ranges::for_each(
                std::views::iota(usize{0}, room + 2) | std::views::reverse | free,
                move
            );
            std::ranges::for_each(std::views::iota(room + 2, stops.size()) | free, move);
        });
    }

    // Returns whether some amphipod can go home
    template <typename Relax>
    [[nodiscard]] constexpr auto enter_rooms(
        const Cells& cells,
        const Relax& relax
    ) const -> bool {
        auto moved = false;
        std::ranges::for_each(
            std::views::iota(usize{0}, stops.size())
                | std::views::filter([&](const usize stop) { return cells.at(stop) != 0; }),
            [&](const usize stop) {
                const auto room   = cells.at(stop) - 1;
                const auto levels = std::views::iota(usize{0}, depth);
                const auto ready  = std::ranges::all_of(levels, [&](const usize level) {
                    const auto occupant = cells.at(cell(room, level));
                    return occupant == 0 or occupant == room + 1;
                });
                if (not ready or not hallway_clear(cells, stops.at(stop), room)) { return; }
                const auto level
                    = static_cast<usize>(std::ranges::count_if(
                          levels,
                          [&](const usize index) { return cells.at(cell(room, index)) == 0; }
                      ))
                    - 1;
                const auto steps
                    = static_cast<Result>(level) + 1 + absolute(stops.at(stop) - entrance(room));
                auto next = cells;
                std::swap(next.at(stop), next.at(cell(room, level)));
                relax(encode(next), steps * step_costs.at(room));
                moved = true;
            }
        );
        return moved;
    }
};

[[nodiscard]] constexpr auto least_energy(const std::vector<std::string_view>& rows) -> Result {
    const auto burrow = Burrow{.depth = rows.size()};
    auto       start  = Cells{};
    auto       target = Cells{};
    std::ranges::for_each(
        std::views::cartesian_product(
            std::views::iota(usize{0}, room_count),
            std::views::iota(usize{0}, burrow.depth)
        ),
        [&](const auto entry) {
            const auto [room, level] = entry;
            start.at(burrow.cell(room, level))
                = static_cast<usize>(rows.at(level).at(3 + (2 * room)) - 'A') + 1;
            target.at(burrow.cell(room, level)) = room + 1;
        }
    );
    const auto goal = encode(target);
    // Dijkstra over encoded burrows
    using Entry     = std::pair<Result, u64>;
    auto best       = U64Map<Result>{};
    auto heap       = std::vector<Entry>{{0, encode(start)}};
    auto least      = Result{-1};
    best.set(encode(start), 0);
    const auto relax = [&](const Result energy) {
        return [&, energy](const u64 next, const Result cost) {
            const auto known = best.find(next);
            if (not known.has_value() or energy + cost < *known) {
                best.set(next, energy + cost);
                heap.emplace_back(energy + cost, next);
                std::ranges::push_heap(heap, std::greater{});
            }
        };
    };
    repeat_until([&] {
        std::ranges::pop_heap(heap, std::greater{});
        const auto [spent, code] = heap.back();
        heap.pop_back();
        const auto energy = *best.find(code);
        if (code == goal) {
            least = energy;
            return true;
        }
        if (spent == energy) {
            const auto cells = decode(code);
            // Going home as soon as possible never costs more
            if (not burrow.enter_rooms(cells, relax(energy))) {
                burrow.leave_rooms(cells, relax(energy));
            }
        }
        return heap.empty();
    });
    return least;
}

[[nodiscard]] constexpr auto room_rows(const std::string_view input)
    -> std::vector<std::string_view> {
    return lines(input)
         | std::views::drop(2)
         | std::views::take(2)
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return least_energy(room_rows(input));
}

// The folded part of the diagram sits between the two known rows
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto rows = room_rows(input);
    return least_energy({rows.front(), "  #D#C#B#A#", "  #D#B#A#C#", rows.back()});
}

namespace tests {
inline constexpr auto input              = R"(#############
#...........#
###B#C#B#D###
  #A#D#C#A#
  #########
)";
inline constexpr auto expected_result_p1 = Result{12521};
inline constexpr auto expected_result_p2 = Result{44169};

inline constexpr auto puzzle_expected_p1 = Result{18195};
inline constexpr auto puzzle_expected_p2 = Result{50265};
} // namespace tests

} // namespace aoc::y2021::day23
