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
#include <vector>

inline constexpr auto usage = R"(Usage: aoc [--list] [<year> [<day>...]]...

  aoc                  run every day of every year
  aoc 2025             run every day of 2025
  aoc 2025 1 3         run days 1 and 3 of 2025
  aoc 2024 2025 5      run every day of 2024 and day 5 of 2025
  aoc --list [<year>]  list the solved days instead of running them)";

inline constexpr auto first_year = Year{2015};
inline constexpr auto last_day   = Day{25};

// A year and some of its days, every day when `days` is empty
struct Query {
    Year             year;
    std::vector<Day> days;
};

struct Options {
    bool               list = false;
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
    for (const std::string_view arg : args | std::views::drop(1)) {
        if (arg == "-h" or arg == "--help") { return std::unexpected{std::string{usage}}; }
        if (arg == "-l" or arg == "--list") {
            options.list = true;
            continue;
        }
        const auto number = parse_number(arg);
        if (not number or *number == 0 or (*number > last_day and *number < first_year)) {
            return std::unexpected{std::format("Invalid argument '{}'.\n\n{}", arg, usage)};
        }
        if (*number >= first_year) {
            options.queries.push_back(Query{.year = static_cast<Year>(*number), .days = {}});
        } else if (options.queries.empty()) {
            return std::unexpected{std::format("Day {} given before any year.\n\n{}", arg, usage)};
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
    const auto solved = [&](const Year year, const auto day) {
        return std::ranges::any_of(solutions, [&](const Solution& solution) {
            return solution.year == year and (day == 0 or solution.day == day);
        });
    };
    for (const auto& query : queries) {
        if (not solved(query.year, 0)) { return std::format("No solution for {}.", query.year); }
        for (const auto day : query.days) {
            if (not solved(query.year, day)) {
                return std::format("No solution for {} day {}.", query.year, day);
            }
        }
    }
    return std::nullopt;
}
