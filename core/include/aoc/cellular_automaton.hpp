#pragma once

#include <aoc/types.hpp>

#include <span>
#include <vector>

namespace aoc {

// One generation of a cellular automaton on cells 0..cell_count-1, given as the
// indices of the live cells. A cell's neighbours are at `offsets` from it
// (live cells must stay away from the borders). `survives(alive, live_neighbours)`
// tells whether a cell is alive at the next generation.
template <typename SurvivesFn>
[[nodiscard]] constexpr auto life_step(
    const std::vector<usize>&    alive,
    const std::span<const isize> offsets,
    const usize                  cell_count,
    const SurvivesFn&            survives
) -> std::vector<usize> {
    auto counts = std::vector<u8>(cell_count, 0);
    auto state  = std::vector<bool>(cell_count, false);
    for (const auto cell : alive) {
        state.at(cell) = true;
        for (const auto offset : offsets) {
            ++counts.at(static_cast<usize>(static_cast<isize>(cell) + offset));
        }
    }
    auto next = std::vector<usize>{};
    for (usize cell = 0; cell < cell_count; ++cell) {
        if ((counts.at(cell) != 0 or state.at(cell))
            and survives(state.at(cell), counts.at(cell))) {
            next.push_back(cell);
        }
    }
    return next;
}

} // namespace aoc
