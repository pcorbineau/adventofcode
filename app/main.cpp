#include "runner.hpp"
#include "solutions.hpp"

#include <chrono>
#include <cstddef>
#include <map>
#include <print>
#include <span>
#include <vector>

namespace {

auto list(const std::span<const Solution> selected) -> void {
    auto days = std::map<Year, std::vector<Day>>{};
    for (const auto& solution : selected) { days[solution.year].push_back(solution.day); }
    for (const auto& [year, year_days] : days) {
        std::println("{}: {} days ({})", year, year_days.size(), year_days);
    }
}

auto run(const std::span<const Solution> selected) -> void {
    using Clock        = std::chrono::steady_clock;
    using Milliseconds = std::chrono::duration<double, std::milli>;

    auto total = Milliseconds{};
    for (const auto& solution : selected) {
        if (solution.input.empty()) {
            std::println(
                "{} day {:02} | input missing: set AOC_SESSION and re-run CMake configure",
                solution.year,
                solution.day
            );
            continue;
        }
        const auto start    = Clock::now();
        const auto part1    = solution.part1(solution.input);
        const auto part2    = solution.part2(solution.input);
        const auto elapsed  = Milliseconds{Clock::now() - start};
        total              += elapsed;
        std::println(
            "{} day {:02} | part 1: {:<20} | part 2: {:<20} | {:9.3f} ms",
            solution.year,
            solution.day,
            part1,
            part2,
            elapsed.count()
        );
    }
    std::println("{} days in {:.3f} ms", selected.size(), total.count());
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
