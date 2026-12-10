#pragma once
#include <aoc/graph.hpp>
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day20.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2018::day20 {

using Room = Point<isize>;

struct Walk {
    Room                               room;
    std::vector<Room>                  branches; // rooms where the open groups start
    std::vector<std::pair<Room, Room>> doors;
};

[[nodiscard]] constexpr auto step(const char direction) -> Room {
    switch (direction) {
    case 'N': return {.x = 0, .y = -1};
    case 'S': return {.x = 0, .y = 1};
    case 'E': return {.x = 1, .y = 0};
    default:  return {.x = -1, .y = 0};
    }
}

// Doors from the start to every room
[[nodiscard]] constexpr auto distances(const std::string_view input) -> std::vector<i32> {
    const auto walk
        = std::ranges::fold_left(strip(input), Walk{}, [](Walk state, const char token) {
              switch (token) {
              case '(': state.branches.push_back(state.room); break;
              case '|':
                  if (not state.branches.empty()) { state.room = state.branches.back(); }
                  break;
              case ')':
                  if (not state.branches.empty()) {
                      state.room = state.branches.back();
                      state.branches.pop_back();
                  }
                  break;
              case 'N':
              case 'S':
              case 'E':
              case 'W': {
                  const auto next = state.room + step(token);
                  state.doors.emplace_back(state.room, next);
                  state.room = next;
                  break;
              }
              default: break;
              }
              return state;
          });
    auto rooms = walk.doors
               | std::views::transform([](const auto& door) {
                     return std::array{door.first, door.second};
                 })
               | std::views::join
               | std::ranges::to<std::vector>();
    rooms.push_back(Room{});
    std::ranges::sort(rooms);
    const auto [last, end] = std::ranges::unique(rooms);
    rooms.erase(last, end);
    const auto id = [&](const Room room) {
        return static_cast<usize>(std::ranges::lower_bound(rooms, room) - rooms.begin());
    };
    auto adjacency = std::vector<std::vector<usize>>(rooms.size());
    std::ranges::for_each(walk.doors, [&](const auto& door) {
        adjacency.at(id(door.first)).push_back(id(door.second));
        adjacency.at(id(door.second)).push_back(id(door.first));
    });
    return bfs_distances(
        rooms.size(),
        [&](const usize room) -> const std::vector<usize>& { return adjacency.at(room); },
        id(Room{})
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::max(distances(input));
}

[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const i32              doors = 1000
) -> Result {
    return std::ranges::count_if(distances(input), [doors](const i32 distance) {
        return distance >= doors;
    });
}

namespace tests {
inline constexpr auto input              = "^ENWWW(NEEE|SSE(EE|N))$\n";
inline constexpr auto expected_result_p1 = Result{10};
// Rooms at least 10 doors away: the south-east corner only
inline constexpr auto doors              = i32{10};
inline constexpr auto expected_result_p2 = Result{1};
inline constexpr auto input_18           = "^ENNWSWW(NEWS|)SSSEEN(WNSE|)EE(SWEN|)NNN$\n";
inline constexpr auto expected_18        = Result{18};
inline constexpr auto input_23           = "^ESSWWN(E|NNENN(EESS(WNSE|)SSS|WWWSSSSE(SW|NNNE)))$\n";
inline constexpr auto expected_23        = Result{23};
inline constexpr auto input_31
    = "^WSSEESWWWNW(S|NENNEEEENN(ESSSSW(NWSW|SSEN)|WSWWN(E|WWS(E|SS))))$\n";
inline constexpr auto expected_31 = Result{31};

inline constexpr auto puzzle_expected_p1 = Result{4186};
inline constexpr auto puzzle_expected_p2 = Result{8466};
} // namespace tests

} // namespace aoc::y2018::day20
