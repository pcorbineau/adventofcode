#pragma once
#include <aoc/iterate.hpp>
#include <aoc/md5.hpp>
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2016/inputs/day17.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2016::day17 {

inline constexpr auto vault = Point<i64>{.x = 3, .y = 3};

struct Door {
    char       direction;
    Point<i64> offset;
};

// Same order as the hash digits telling which doors are open
inline constexpr auto doors = std::to_array<Door>({
    {.direction = 'U', .offset = {.x = 0, .y = -1}},
    {.direction = 'D', .offset = {.x = 0, .y = 1}},
    {.direction = 'L', .offset = {.x = -1, .y = 0}},
    {.direction = 'R', .offset = {.x = 1, .y = 0}},
});

struct State {
    Point<i64>  position;
    std::string path;
};

struct Routes {
    std::string shortest;
    Result      longest;
};

// Breadth-first over every path: the first reaching the vault is the shortest, the last the longest
[[nodiscard]] constexpr auto routes(const std::string_view input) -> Routes {
    const auto passcode = std::string{strip(input)};
    auto       frontier = std::vector<State>{{.position = {.x = 0, .y = 0}, .path = ""}};
    auto       found    = Routes{.shortest = "", .longest = 0};
    repeat_until([&] {
        frontier = frontier
                 | std::views::transform([&](const State& state) {
                       const auto digest = md5(passcode + state.path);
                       return std::views::iota(usize{0}, doors.size())
                            | std::views::filter([&, digest](const usize door) {
                                  const auto next = state.position + doors.at(door).offset;
                                  return hex_digit(digest, door) > 'a'
                                     and next.x >= 0
                                     and next.y >= 0
                                     and next.x <= vault.x
                                     and next.y <= vault.y;
                              })
                            | std::views::transform([&](const usize door) {
                                  return State{
                                      .position = state.position + doors.at(door).offset,
                                      .path     = state.path + doors.at(door).direction,
                                  };
                              })
                            | std::ranges::to<std::vector>();
                   })
                 | std::views::join
                 | std::ranges::to<std::vector>();
        const auto arrived = std::ranges::find(frontier, vault, &State::position);
        if (arrived != frontier.end()) {
            if (found.shortest.empty()) { found.shortest = arrived->path; }
            found.longest = std::ssize(arrived->path);
        }
        std::erase_if(frontier, [](const State& state) { return state.position == vault; });
        return frontier.empty();
    });
    return found;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return routes(input).shortest;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return routes(input).longest;
}

namespace tests {
inline constexpr auto input              = "ihgpwlah";
inline constexpr auto expected_result_p1 = std::string_view{"DDRRRD"};
inline constexpr auto expected_result_p2 = Result{370};

inline constexpr auto puzzle_expected_p1 = std::string_view{"DUDDRLRRRD"};
inline constexpr auto puzzle_expected_p2 = Result{578};
} // namespace tests

} // namespace aoc::y2016::day17
