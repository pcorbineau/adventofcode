#include "report.hpp"
#include "runner.hpp"
#include "solutions.hpp"

#include <chrono>
#include <cstddef>
#include <cstdio>
#include <map>
#include <print>
#include <ranges>
#include <span>
#include <unistd.h>
#include <utility>
#include <vector>

namespace {

auto list(const std::span<const Solution> selected) -> void {
    auto days = std::map<Year, std::vector<Day>>{};
    for (const auto& solution : selected) { days[solution.year].push_back(solution.day); }
    for (const auto& [year, year_days] : days) {
        std::println("{}: {} days ({})", year, year_days.size(), year_days);
    }
}

auto solve(const Solution& solution) -> Outcome {
    using Clock = std::chrono::steady_clock;
    if (solution.input.empty()) {
        return Outcome{
            .year    = solution.year,
            .day     = solution.day,
            .part1   = {},
            .part2   = {},
            .elapsed = {},
        };
    }
    const auto start = Clock::now();
    auto       part1 = solution.part1(solution.input);
    auto       part2 = solution.part2(solution.input);
    return Outcome{
        .year    = solution.year,
        .day     = solution.day,
        .part1   = std::move(part1),
        .part2   = std::move(part2),
        .elapsed = Milliseconds{Clock::now() - start},
    };
}

// Prints each year as soon as all its days are solved
auto run(const std::span<const Solution> selected) -> void {
    const auto& style    = isatty(STDOUT_FILENO) != 0 ? ansi_style : plain_style;
    auto        outcomes = std::vector<Outcome>{};
    for (const auto year :
         selected | std::views::chunk_by([](const Solution& a, const Solution& b) {
             return a.year == b.year;
         })) {
        const auto first = outcomes.size();
        for (const auto& solution : year) { outcomes.push_back(solve(solution)); }
        std::print("{}", format_year(year.front().year, std::span{outcomes}.subspan(first), style));
        static_cast<void>(std::fflush(stdout));
    }
    if (const auto summary = format_summary(outcomes, style)) { std::println("{}", *summary); }
}

} // namespace

// NOLINTNEXTLINE(bugprone-exception-escape): an uncaught exception aborting is fine here
auto main(
    const int         argc,
    const char* const argv[]
) -> int {
    const auto options = parse_args({argv, static_cast<std::size_t>(argc)});
    if (not options) {
        std::println("{}", options.error());
        return 1;
    }
    const auto solutions = all_solutions();
    if (const auto unsolved = find_unsolved(solutions, options->queries)) {
        std::println("{}", *unsolved);
        return 1;
    }

    const auto selected = select(solutions, options->queries);
    if (options->list) {
        list(selected);
    } else {
        run(selected);
    }
    return 0;
}
