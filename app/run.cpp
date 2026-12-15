#include "run.hpp"

#include "report.hpp"
#include "runner.hpp"
#include "solutions.hpp"
#include "terminal.hpp"
#include "thread_pool.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <exception>
#include <format>
#include <map>
#include <mutex>
#include <ranges>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

namespace {

// A frame per 100ms while the pool works; ASCII so every code page renders it
inline constexpr auto spinner_frames = std::array<std::string_view, 4>{"|", "/", "-", "\\"};

auto print_line(const std::string_view text) -> void {
    terminal_write(text);
    terminal_write("\n");
}

auto draw_spinner(
    const std::size_t completed,
    const std::size_t total,
    const std::size_t frame
) -> void {
    terminal_write(
        std::format(
            "\r{} Solving {}/{} days",
            spinner_frames.at(frame % spinner_frames.size()),
            completed,
            total
        )
    );
}

// Returns the cursor to the start of the spinner line and erases it
auto clear_spinner() -> void { terminal_write("\r\x1b[2K"); }

auto list(const std::span<const Solution> selected) -> void {
    auto days = std::map<Year, std::vector<Day>>{};
    for (const auto& solution : selected) { days[solution.year].push_back(solution.day); }
    const auto calendars = days
                         | std::views::transform([](const auto& entry) {
                               return format_calendar(entry.first, entry.second, terminal_style());
                           })
                         | std::ranges::to<std::vector>();
    terminal_write(format_calendars(calendars, terminal_columns()));
}

auto solve_unchecked(const Solution& solution) -> Outcome {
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

auto solve(const Solution& solution) -> Outcome {
    try {
        return solve_unchecked(solution);
    } catch (const std::exception& error) {
        // Reported as the answer so the other days still run and print
        return Outcome{
            .year  = solution.year,
            .day   = solution.day,
            .part1 = std::format("error: {}", error.what()),
            .part2 = {},
            .time1 = {},
            .time2 = {},
        };
    }
}

struct YearBatch {
    Year        year;
    std::size_t first;
    std::size_t count;
};

// Solves the days on at most `threads` worker threads, printing each year as soon as all its days
// are done
auto solve_and_report(
    const std::span<const Solution> selected,
    const unsigned                  threads
) -> void {
    const auto& style = terminal_style();

    auto outcomes = std::vector<Outcome>(selected.size());
    auto batches  = std::vector<YearBatch>{};
    auto batch_of = std::vector<std::size_t>(selected.size());
    for (const auto year :
         selected | std::views::chunk_by([](const Solution& a, const Solution& b) {
             return a.year == b.year;
         })) {
        const auto first
            = batches.empty() ? std::size_t{0} : batches.back().first + batches.back().count;
        const auto count = static_cast<std::size_t>(std::ranges::distance(year));
        batches.push_back({.year = year.front().year, .first = first, .count = count});
        for (auto index = first; index < first + count; ++index) {
            batch_of.at(index) = batches.size() - 1;
        }
    }

    auto remaining = batches
                   | std::views::transform([](const YearBatch& batch) { return batch.count; })
                   | std::ranges::to<std::vector>();
    auto progress  = std::mutex{};
    auto finished  = std::condition_variable{};
    auto completed = std::atomic<std::size_t>{0};
    auto pool      = ThreadPool{std::min<std::size_t>(selected.size(), threads)};

    for (const auto index : std::views::iota(std::size_t{0}, selected.size())) {
        pool.submit([&, index, batch = batch_of.at(index)] {
            outcomes.at(index) = solve(selected.subspan(index).front());
            completed.fetch_add(1, std::memory_order_relaxed);
            {
                const auto lock      = std::scoped_lock{progress};
                remaining.at(batch) -= 1;
            }
            finished.notify_all();
        });
    }

    // Only an ANSI terminal gets the spinner; a redirected file must stay free of progress and
    // escapes
    const auto show_spinner = terminal_supports_ansi() and not selected.empty();
    auto       frame        = std::size_t{0};
    auto       spinning     = false;
    for (const auto index : std::views::iota(std::size_t{0}, batches.size())) {
        {
            auto lock = std::unique_lock{progress};
            while (not finished.wait_for(lock, std::chrono::milliseconds{100}, [&] {
                return remaining.at(index) == 0;
            })) {
                lock.unlock();
                if (show_spinner) {
                    draw_spinner(completed.load(std::memory_order_relaxed), selected.size(), frame);
                    ++frame;
                    spinning = true;
                }
                lock.lock();
            }
        }
        // Each year is printed from the start of a clean line
        if (spinning) { clear_spinner(); }
        const auto& batch = batches.at(index);
        terminal_write(
            format_year(batch.year, std::span{outcomes}.subspan(batch.first, batch.count), style)
        );
    }
    pool.wait();

    if (spinning) { clear_spinner(); }
    if (const auto summary = format_summary(outcomes, style)) { print_line(*summary); }
}

} // namespace

auto run(const std::span<const char* const> args) -> int {
    const auto options = parse_args(args);
    if (not options) {
        print_line(options.error());
        return 1;
    }
    const auto solutions = all_solutions();
    if (const auto unsolved = find_unsolved(solutions, options->queries)) {
        print_line(*unsolved);
        return 1;
    }

    const auto selected = select(solutions, options->queries);
    if (options->list) {
        list(selected);
    } else {
        solve_and_report(selected, options->threads);
    }
    return 0;
}
