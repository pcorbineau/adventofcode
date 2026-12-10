#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day04.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2018::day04 {

struct Guard {
    Result                 id;
    std::array<Result, 60> asleep; // nights asleep at each minute

    [[nodiscard]] constexpr auto total() const -> Result { return sum(asleep); }

    [[nodiscard]] constexpr auto best_minute() const -> Result {
        return static_cast<Result>(index_of(asleep, std::ranges::max(asleep)));
    }
};

struct Watch {
    std::vector<Guard> guards;
    usize              guard; // on duty
    usize              fell_asleep;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Guard> {
    auto records = lines(input) | std::ranges::to<std::vector>();
    std::ranges::sort(records);
    return std::ranges::fold_left(
               records,
               Watch{},
               [](Watch watch, const std::string_view record) {
                   constexpr auto minute_at = std::string_view{"[1518-11-01 00:"}.size();
                   const auto     minute    = parse_integer<usize>(record.substr(minute_at, 2));
                   if (record.contains('#')) {
                       const auto id = integers<Result>(record.substr(record.find('#'))).front();
                       watch.guard = index_of(watch.guards | std::views::transform(&Guard::id), id);
                       if (watch.guard == watch.guards.size()) {
                           watch.guards.push_back(Guard{.id = id, .asleep = {}});
                       }
                   } else if (record.contains("falls")) {
                       watch.fell_asleep = minute;
                   } else {
                       std::ranges::for_each(
                           watch.guards.at(watch.guard).asleep
                               | std::views::drop(watch.fell_asleep)
                               | std::views::take(minute - watch.fell_asleep),
                           [](Result& nights) { ++nights; }
                       );
                   }
                   return watch;
               }
    ).guards;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto guard = std::ranges::max(parse_input(input), {}, &Guard::total);
    return guard.id * guard.best_minute();
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto guard = std::ranges::max(parse_input(input), {}, [](const Guard& candidate) {
        return std::ranges::max(candidate.asleep);
    });
    return guard.id * guard.best_minute();
}

namespace tests {
inline constexpr auto input              = R"([1518-11-01 00:00] Guard #10 begins shift
[1518-11-01 00:05] falls asleep
[1518-11-01 00:25] wakes up
[1518-11-01 00:30] falls asleep
[1518-11-01 00:55] wakes up
[1518-11-01 23:58] Guard #99 begins shift
[1518-11-02 00:40] falls asleep
[1518-11-02 00:50] wakes up
[1518-11-03 00:05] Guard #10 begins shift
[1518-11-03 00:24] falls asleep
[1518-11-03 00:29] wakes up
[1518-11-04 00:02] Guard #99 begins shift
[1518-11-04 00:36] falls asleep
[1518-11-04 00:46] wakes up
[1518-11-05 00:03] Guard #99 begins shift
[1518-11-05 00:45] falls asleep
[1518-11-05 00:55] wakes up
)";
inline constexpr auto expected_result_p1 = Result{240};
inline constexpr auto expected_result_p2 = Result{4455};

inline constexpr auto puzzle_expected_p1 = Result{95199};
inline constexpr auto puzzle_expected_p2 = Result{7887};
} // namespace tests

} // namespace aoc::y2018::day04
