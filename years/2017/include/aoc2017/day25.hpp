#pragma once
#include <aoc/text.hpp>
#include <aoc2017/inputs/day25.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2017::day25 {

struct Action {
    u8    write;
    isize move;
    usize next;
};

using State = std::array<Action, 2>; // by current value

struct Blueprint {
    usize              start;
    usize              steps;
    std::vector<State> states;
};

// Character before the final '.' of a line
[[nodiscard]] constexpr auto last_word(const std::string_view line) -> char {
    return line.at(line.size() - 2);
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Blueprint {
    const auto rows   = lines(input) | std::ranges::to<std::vector>();
    const auto action = [&](const usize first) {
        return Action{
            .write = static_cast<u8>(last_word(rows.at(first)) - '0'),
            .move  = rows.at(first + 1).ends_with("right.") ? 1 : -1,
            .next  = static_cast<usize>(last_word(rows.at(first + 2)) - 'A'),
        };
    };
    // 2 header lines, then 9 lines per state
    return {
        .start = static_cast<usize>(last_word(rows.at(0)) - 'A'),
        .steps = parse_integer<usize>(
            rows.at(1).substr(rows.at(1).find("after ") + std::string_view{"after "}.size())
        ),
        .states = std::views::iota(usize{0}, (rows.size() - 2) / 9)
                | std::views::transform([&](const usize state) {
                      const auto first = 2 + (state * 9);
                      return State{action(first + 2), action(first + 6)};
                  })
                | std::ranges::to<std::vector>(),
    };
}

// Tape growing when the cursor leaves it
struct Tape {
    std::vector<u8> cells = std::vector<u8>(1);
    isize           cursor{};

    constexpr auto move(const isize step) -> void {
        cursor          += step;
        const auto size  = std::ssize(cells);
        if (cursor >= 0 and cursor < size) { return; }
        auto grown = std::vector<u8>(cells.size() * 3);
        std::ranges::copy(cells, grown.begin() + size);
        cells   = std::move(grown);
        cursor += size;
    }
};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto blueprint = parse_input(input);
    auto       tape      = Tape{};
    auto       state     = blueprint.start;
    std::ranges::for_each(std::views::iota(usize{0}, blueprint.steps), [&](usize) {
        auto&         cell   = tape.cells.at(static_cast<usize>(tape.cursor));
        const Action& action = blueprint.states.at(state).at(cell);
        cell                 = action.write;
        state                = action.next;
        tape.move(action.move);
    });
    return std::ranges::count(tape.cells, u8{1});
}

// Day 25 has no second puzzle: a fixed placeholder
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto input              = "Begin in state A.\n"
                                           "Perform a diagnostic checksum after 6 steps.\n"
                                           "\n"
                                           "In state A:\n"
                                           "  If the current value is 0:\n"
                                           "    - Write the value 1.\n"
                                           "    - Move one slot to the right.\n"
                                           "    - Continue with state B.\n"
                                           "  If the current value is 1:\n"
                                           "    - Write the value 0.\n"
                                           "    - Move one slot to the left.\n"
                                           "    - Continue with state B.\n"
                                           "\n"
                                           "In state B:\n"
                                           "  If the current value is 0:\n"
                                           "    - Write the value 1.\n"
                                           "    - Move one slot to the left.\n"
                                           "    - Continue with state A.\n"
                                           "  If the current value is 1:\n"
                                           "    - Write the value 1.\n"
                                           "    - Move one slot to the right.\n"
                                           "    - Continue with state A.\n";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{0};

inline constexpr auto puzzle_expected_p1 = Result{2870};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2017::day25
