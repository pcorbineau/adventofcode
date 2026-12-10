#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2019/inputs/day25.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019::day25 {

inline constexpr auto checkpoint = std::string_view{"Security Checkpoint"};
inline constexpr auto floor      = std::string_view{"Pressure-Sensitive Floor"};

// Items that end the game or trap the droid
inline constexpr auto dangerous = std::to_array<std::string_view>(
    {"infinite loop", "giant electromagnet", "molten lava", "photons", "escape pod"}
);

struct Room {
    std::string              name;
    std::vector<std::string> doors;
    std::vector<std::string> items;
};

// Lines listed after `header`, as "- value"
[[nodiscard]] constexpr auto listed(
    const std::string_view text,
    const std::string_view header
) -> std::vector<std::string> {
    const auto start = text.find(header);
    if (start == std::string_view::npos) { return {}; }
    return lines(text.substr(start + header.size()))
         | std::views::take_while([](const std::string_view line) {
               return line.starts_with("- ");
           })
         | std::views::transform([](const std::string_view line) {
               return std::string{line.substr(2)};
           })
         | std::ranges::to<std::vector>();
}

// First room described in `text`
[[nodiscard]] constexpr auto parse_room(const std::string_view text) -> Room {
    const auto start = text.find("== ") + 3;
    return {
        .name  = std::string{text.substr(start, text.find(" ==", start) - start)},
        .doors = listed(text, "Doors here lead:"),
        .items = listed(text, "Items here:"),
    };
}

// The airlock password, 0 when not given
[[nodiscard]] constexpr auto password(const std::string_view text) -> Result {
    constexpr auto prefix = std::string_view{"typing "};
    const auto     start  = text.find(prefix);
    return start == std::string_view::npos
             ? 0
             : parse_integer<Result>(text.substr(start + prefix.size()));
}

[[nodiscard]] constexpr auto opposite(const std::string_view direction) -> std::string {
    constexpr auto pairs = std::to_array<std::pair<std::string_view, std::string_view>>(
        {{"north", "south"}, {"south", "north"}, {"east", "west"}, {"west", "east"}}
    );
    return std::string{
        std::ranges::find(pairs, direction, &std::pair<std::string_view, std::string_view>::first)
            ->second
    };
}

// Sends `command` and returns the text printed until the next prompt
[[nodiscard]] constexpr auto send(
    Intcode&               droid,
    const std::string_view command
) -> std::string {
    droid.push_text(command);
    auto text = std::string{};
    repeat_until([&] {
        if (droid.run() != Intcode::State::output) { return true; }
        text += static_cast<char>(droid.output());
        return false;
    });
    return text;
}

struct Ship {
    std::vector<std::vector<std::string>> item_paths; // from the start to each safe item
    std::vector<std::string>              items;
    std::vector<std::string>              to_checkpoint;
    std::string                           to_floor;
};

// Explores every room breadth first with copies of the droid
[[nodiscard]] constexpr auto explore(const std::vector<i64>& program) -> Ship {
    struct Visit {
        Intcode                  droid;
        std::vector<std::string> path;
        Room                     room;
    };

    auto       droid = Intcode{program};
    const auto room  = parse_room(send(droid, ""));
    auto       seen  = std::vector{room.name};
    auto       queue = std::vector{Visit{.droid = droid, .path = {}, .room = room}};
    auto       ship  = Ship{};
    auto       head  = usize{0};
    repeat_until([&] {
        const auto visit = queue.at(head++);
        std::ranges::for_each(visit.room.items, [&](const std::string& item) {
            if (std::ranges::contains(dangerous, item)) { return; }
            ship.items.push_back(item);
            ship.item_paths.push_back(visit.path);
        });
        if (visit.room.name == checkpoint) { ship.to_checkpoint = visit.path; }
        std::ranges::for_each(visit.room.doors, [&](const std::string& door) {
            auto       next = visit.droid;
            const auto text = send(next, door + "\n");
            auto       path = visit.path;
            path.push_back(door);
            if (parse_room(text).name == floor) {
                ship.to_floor = door;
                return;
            }
            auto next_room = parse_room(text);
            if (std::ranges::contains(seen, next_room.name)) { return; }
            seen.push_back(next_room.name);
            queue.push_back(
                {.droid = std::move(next), .path = std::move(path), .room = std::move(next_room)}
            );
        });
        return head == queue.size();
    });
    return ship;
}

// Password for the main airlock: collects the safe items, then tries
// every subset of them on the pressure-sensitive floor
[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto program = parse_program(input);
    const auto ship    = explore(program);
    auto       droid   = Intcode{program};
    const auto walk    = [&](const std::vector<std::string>& path) {
        std::ranges::for_each(path, [&](const std::string& door) {
            std::ignore = send(droid, door + "\n");
        });
    };
    std::ignore = send(droid, "");
    std::ranges::for_each(std::views::iota(usize{0}, ship.items.size()), [&](const usize index) {
        const auto& path = ship.item_paths.at(index);
        walk(path);
        std::ignore = send(droid, "take " + ship.items.at(index) + "\n");
        walk(
            path
            | std::views::reverse
            | std::views::transform(opposite)
            | std::ranges::to<std::vector>()
        );
    });
    walk(ship.to_checkpoint);
    const auto subsets = std::views::iota(usize{0}, usize{1} << ship.items.size());
    const auto toggle  = [&](const usize subset, const std::string_view action) {
        std::ranges::for_each(
            std::views::iota(usize{0}, ship.items.size()),
            [&](const usize index) {
                if ((subset & (usize{1} << index)) == 0) {
                    std::ignore = send(droid, std::string{action} + ship.items.at(index) + "\n");
                }
            }
        );
    };
    auto result = Result{0};
    // The boolean only decides whether to stop early: `result` holds the answer
    static_cast<void>(std::ranges::any_of(subsets, [&](const usize subset) {
        toggle(subset, "drop ");
        result = password(send(droid, ship.to_floor + "\n"));
        toggle(subset, "take ");
        return result != 0;
    }));
    return result;
}

// Day 25 has no second puzzle: its star is given for the 49 others
[[nodiscard]] constexpr auto part2(const std::string_view /*input*/) -> Result { return 0; }

namespace tests {
inline constexpr auto room               = R"(

== Hull Breach ==
You got in through a hole in the floor here.

Doors here lead:
- north
- east

Items here:
- mug

Command?
)";
inline constexpr auto expected_room_name = "Hull Breach";
inline constexpr auto expected_doors     = 2;
inline constexpr auto expected_item      = "mug";
inline constexpr auto win = "Analysis complete! You may proceed.\" ... typing 2622472 on the "
                            "keypad at the main airlock.\"";
inline constexpr auto expected_password = Result{2622472};

inline constexpr auto puzzle_expected_p1 = Result{11534338};
inline constexpr auto puzzle_expected_p2 = Result{0};
} // namespace tests

} // namespace aoc::y2019::day25
