#include "report.hpp"
#include "runner.hpp"
#include "solutions.hpp"

#include <sys/ioctl.h>

#include <chrono>
#include <cstddef>
#include <cstdio>
#include <limits>
#include <map>
#include <print>
#include <ranges>
#include <span>
#include <unistd.h>
#include <utility>
#include <vector>

namespace {

[[nodiscard]] auto terminal_style() -> const Style& {
    return isatty(STDOUT_FILENO) != 0 ? ansi_style : plain_style;
}

// The terminal width, unlimited when the output is not a terminal
[[nodiscard]] auto terminal_columns() -> std::size_t {
    auto size = winsize{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg): ioctl is the only way to query it
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 and size.ws_col > 0) { return size.ws_col; }
    return std::numeric_limits<std::size_t>::max();
}

auto list(const std::span<const Solution> selected) -> void {
    auto days = std::map<Year, std::vector<Day>>{};
    for (const auto& solution : selected) { days[solution.year].push_back(solution.day); }
    const auto calendars = days
                         | std::views::transform([](const auto& entry) {
                               return format_calendar(entry.first, entry.second, terminal_style());
                           })
                         | std::ranges::to<std::vector>();
    std::print("{}", format_calendars(calendars, terminal_columns()));
}

auto solve(const Solution& solution) -> Outcome {
    using Clock = std::chrono::steady_clock;
    if (solution.input.empty()) {
        return Outcome{
            .year  = solution.year,
            .day   = solution.day,
            .part1 = {},
            .part2 = {},
            .time1 = {},
            .time2 = {},
        };
    }
    const auto start = Clock::now();
    auto       part1 = solution.part1(solution.input);
    const auto split = Clock::now();
    auto       part2 = solution.part2(solution.input);
    return Outcome{
        .year  = solution.year,
        .day   = solution.day,
        .part1 = std::move(part1),
        .part2 = std::move(part2),
        .time1 = Milliseconds{split - start},
        .time2 = Milliseconds{Clock::now() - split},
    };
}

// Prints each year as soon as all its days are solved
auto run(const std::span<const Solution> selected) -> void {
    const auto& style    = terminal_style();
    auto        outcomes = std::vector<Outcome>{};
    for (const auto year :
         selected | std::views::chunk_by([](const Solution& a, const Solution& b) {
             return a.year == b.year;
         })) {
        const auto first = outcomes.size();
        std::ranges::transform(year, std::back_inserter(outcomes), solve);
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
