#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day07.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2018::day07 {

// Bit `i` stands for step 'A' + i
using Steps = u32;

[[nodiscard]] constexpr auto bit(const usize step) -> Steps { return Steps{1} << step; }

struct Instructions {
    Steps                 all;
    std::array<Steps, 26> requirements;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Instructions {
    return std::ranges::fold_left(
        lines(input),
        Instructions{},
        [](Instructions instructions, const std::string_view line) {
            constexpr auto before_at = std::string_view{"Step "}.size();
            constexpr auto after_at
                = std::string_view{"Step C must be finished before step "}.size();
            const auto before                    = static_cast<usize>(line.at(before_at) - 'A');
            const auto after                     = static_cast<usize>(line.at(after_at) - 'A');
            instructions.all                    |= bit(before) | bit(after);
            instructions.requirements.at(after) |= bit(before);
            return instructions;
        }
    );
}

struct Job {
    usize  step;
    Result end;
};

struct Assembly {
    std::string      order;
    Result           time;
    Steps            started;
    Steps            done;
    std::vector<Job> jobs;
};

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
// Steps done in order by `workers` workers, a step lasting `base` + its rank in the alphabet
[[nodiscard]] constexpr auto assemble(
    const std::string_view input,
    const usize            workers,
    const Result           base
) -> Assembly {
    const auto instructions = parse_input(input);
    auto       assembly     = Assembly{};
    repeat_until([&] {
        const auto available
            = std::views::iota(usize{0}, usize{26})
            | std::views::filter([&](const usize step) {
                  return (instructions.all & bit(step) & ~assembly.started) != 0
                     and (instructions.requirements.at(step) & ~assembly.done) == 0;
              })
            | std::views::take(workers - assembly.jobs.size())
            | std::ranges::to<std::vector>();
        std::ranges::for_each(available, [&](const usize step) {
            assembly.started |= bit(step);
            assembly.jobs.push_back(
                {.step = step, .end = assembly.time + base + static_cast<Result>(step) + 1}
            );
        });
        std::ranges::sort(assembly.jobs, {}, [](const Job& job) {
            return std::pair{job.end, job.step};
        });
        const auto job = assembly.jobs.front();
        assembly.jobs.erase(assembly.jobs.begin());
        assembly.time  = job.end;
        assembly.done |= bit(job.step);
        assembly.order.push_back(static_cast<char>('A' + job.step));
        return assembly.done == instructions.all;
    });
    return assembly;
}

// NOLINTEND(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return assemble(input, 1, 0).order;
}

[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const usize            workers = 5,
    const Result           base    = 60
) -> Result {
    return assemble(input, workers, base).time;
}

namespace tests {
inline constexpr auto input              = R"(Step C must be finished before step A can begin.
Step C must be finished before step F can begin.
Step A must be finished before step B can begin.
Step A must be finished before step D can begin.
Step B must be finished before step E can begin.
Step D must be finished before step E can begin.
Step F must be finished before step E can begin.
)";
inline constexpr auto workers            = usize{2};
inline constexpr auto base               = Result{0};
inline constexpr auto expected_result_p1 = std::string_view{"CABDFE"};
inline constexpr auto expected_result_p2 = Result{15};

inline constexpr auto puzzle_expected_p1 = std::string_view{"IOFSJQDUWAPXELNVYZMHTBCRGK"};
inline constexpr auto puzzle_expected_p2 = Result{931};
} // namespace tests

} // namespace aoc::y2018::day07
