#pragma once

#include "solution.hpp"

#include <algorithm>
#include <charconv>
#include <expected>
#include <format>
#include <memory>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

inline constexpr auto usage = R"(Usage: aoc [-j <threads>] [--list] [<year> [<day>...]]...

  aoc                  run every day of every year
  aoc 2025             run every day of 2025
  aoc 2025 1 3         run days 1 and 3 of 2025
  aoc 2024 2025 5      run every day of 2024 and day 5 of 2025
  aoc --list [<year>]  list the solved days instead of running them
  -j, --threads <n>    solve days on n threads (default: every hardware thread);
                       use -j 1 for comparable timings)";

inline constexpr auto first_year = Year{2015};
inline constexpr auto last_day   = Day{25};

// A year and some of its days, every day when `days` is empty
struct Query {
    Year             year;
    std::vector<Day> days;
};

struct Options {
    bool               list    = false;
    unsigned           threads = std::max(1U, std::thread::hardware_concurrency());
    std::vector<Query> queries;
};

[[nodiscard]] inline auto parse_number(const std::string_view arg) -> std::optional<unsigned> {
    auto              value = unsigned{};
    const auto* const end   = std::to_address(arg.end());
    const auto [ptr, ec]    = std::from_chars(std::to_address(arg.begin()), end, value);
    if (ec != std::errc{} or ptr != end) { return std::nullopt; }
    return value;
}

[[nodiscard]] inline auto parse_args(const std::span<const char* const> args) -> std::expected<
    Options,
    std::string> {
    auto options = Options{};
    if (args.empty()) { return options; }
    for (auto arg = args.begin() + 1; arg != args.end(); ++arg) {
        const auto text = std::string_view{*arg};
        if (text == "-h" or text == "--help") { return std::unexpected{std::string{usage}}; }
        if (text == "-l" or text == "--list") {
            options.list = true;
            continue;
        }
        if (text == "-j" or text == "--threads") {
            if (++arg == args.end()) {
                return std::unexpected{
                    std::format("Missing thread count after '{}'.\n\n{}", text, usage)
                };
            }
            const auto threads = parse_number(*arg);
            if (not threads or *threads == 0) {
                return std::unexpected{
                    std::format("Invalid thread count '{}'.\n\n{}", *arg, usage)
                };
            }
            options.threads = *threads;
            continue;
        }
        const auto number = parse_number(text);
        if (not number or *number == 0 or (*number > last_day and *number < first_year)) {
            return std::unexpected{std::format("Invalid argument '{}'.\n\n{}", text, usage)};
        }
        if (*number >= first_year) {
            options.queries.push_back(Query{.year = static_cast<Year>(*number), .days = {}});
        } else if (options.queries.empty()) {
            return std::unexpected{std::format("Day {} given before any year.\n\n{}", text, usage)};
        } else {
            options.queries.back().days.push_back(static_cast<Day>(*number));
        }
    }
    return options;
}

[[nodiscard]] inline auto matches(
    const Query&    query,
    const Solution& solution
) -> bool {
    return query.year == solution.year
       and (query.days.empty() or std::ranges::contains(query.days, solution.day));
}

// The solutions picked by `queries`, in year then day order; every solution when empty
[[nodiscard]] inline auto select(
    const std::span<const Solution> solutions,
    const std::span<const Query>    queries
) -> std::vector<Solution> {
    return solutions
         | std::views::filter([&](const Solution& solution) {
               return queries.empty() or std::ranges::any_of(queries, [&](const Query& query) {
                          return matches(query, solution);
                      });
           })
         | std::ranges::to<std::vector>();
}

// Describes the first requested year or day that has no solution
[[nodiscard]] inline auto find_unsolved(
    const std::span<const Solution> solutions,
    const std::span<const Query>    queries
) -> std::optional<std::string> {
    // Day 0: any day of the year
    const auto solved = [&](const std::pair<Year, Day> request) {
        return std::ranges::any_of(solutions, [&](const Solution& solution) {
            return solution.year == request.first
               and (request.second == 0 or solution.day == request.second);
        });
    };
    const auto years = queries | std::views::transform([](const Query& query) {
                           return std::pair{query.year, Day{0}};
                       });
    auto       days  = queries
              | std::views::transform([](const Query& query) {
                    return query.days | std::views::transform([year = query.year](const Day day) {
                               return std::pair{year, day};
                           });
                })
              | std::views::join;
    if (const auto year = std::ranges::find_if_not(years, solved); year != years.end()) {
        return std::format("No solution for {}.", (*year).first);
    }
    if (const auto day = std::ranges::find_if_not(days, solved); day != days.end()) {
        return std::format("No solution for {} day {}.", (*day).first, (*day).second);
    }
    return std::nullopt;
}
