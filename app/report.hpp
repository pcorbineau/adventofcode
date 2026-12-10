#pragma once

#include "solution.hpp"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <format>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>

using Milliseconds = std::chrono::duration<double, std::milli>;

// The answers and timing of one day; an empty `part1` means the input is missing
struct Outcome {
    Year         year;
    Day          day;
    std::string  part1;
    std::string  part2;
    Milliseconds elapsed;
};

// ANSI styles, all empty when the output is not a terminal
struct Style {
    std::string_view bold;
    std::string_view dim;
    std::string_view yellow;
    std::string_view red;
    std::string_view reset;
};

inline constexpr auto ansi_style = Style{
    .bold   = "\x1b[1m",
    .dim    = "\x1b[2m",
    .yellow = "\x1b[33m",
    .red    = "\x1b[31m",
    .reset  = "\x1b[0m",
};
inline constexpr auto plain_style = Style{};

// Answers wider than this go below the row instead of stretching the whole table
inline constexpr auto max_column_width = std::size_t{30};

[[nodiscard]] inline auto format_duration(const Milliseconds elapsed) -> std::string {
    const auto ms = elapsed.count();
    if (ms < 1.0) { return std::format("{:.1f} µs", ms * 1000.0); }
    if (ms < 1000.0) { return std::format("{:.2f} ms", ms); }
    return std::format("{:.2f} s ", ms / 1000.0);
}

// The last day of a year has a single puzzle: its part 2 is a placeholder
[[nodiscard]] inline auto is_free_star(const Outcome& outcome) -> bool {
    const auto last_day = outcome.year >= 2025 ? Day{12} : Day{25};
    return outcome.day == last_day and outcome.part2 == "0";
}

[[nodiscard]] inline auto split_lines(const std::string_view text)
    -> std::vector<std::string_view> {
    return text
         | std::views::split('\n')
         | std::views::transform([](auto&& line) { return std::string_view{line}; })
         | std::views::filter([](const std::string_view line) { return not line.empty(); })
         | std::ranges::to<std::vector>();
}

// Pixel screens ('#' lit, '.' dark) are drawn with blocks to make their letters readable
[[nodiscard]] inline auto is_screen(const std::string_view answer) -> bool {
    return answer.contains('\n') and std::ranges::all_of(answer, [](const char c) {
               return c == '#' or c == '.' or c == '\n';
           });
}

[[nodiscard]] inline auto draw_screen_line(const std::string_view line) -> std::string {
    auto drawn = std::string{};
    for (const char c : line.substr(0, line.find_last_of('#') + 1)) {
        drawn += c == '#' ? "█" : " ";
    }
    return drawn;
}

// Whether an answer fits in its table cell; others are printed below the row
[[nodiscard]] inline auto fits_cell(const std::string_view answer) -> bool {
    return not answer.contains('\n') and answer.size() <= max_column_width;
}

// The text of an answer in its table cell
[[nodiscard]] inline auto cell(
    const std::string_view answer,
    const int              part
) -> std::string {
    if (fits_cell(answer)) { return std::string{answer}; }
    return std::format("↓ part {}", part);
}

// Number of terminal columns of a cell (its only multi-byte characters are arrows)
[[nodiscard]] inline auto display_width(const std::string_view text) -> std::size_t {
    return static_cast<std::size_t>(std::ranges::count_if(text, [](const char c) {
        return (static_cast<unsigned char>(c) & 0xC0U) != 0x80U;
    }));
}

[[nodiscard]] inline auto
pad(const std::string_view text,
    const std::size_t      width) -> std::string {
    return std::format(
        "{}{}",
        text,
        std::string(width - std::min(width, display_width(text)), ' ')
    );
}

// Renders the table of one year's outcomes
[[nodiscard]] inline auto format_year(
    const Year                     year,
    const std::span<const Outcome> outcomes,
    const Style&                   style
) -> std::string {
    const auto part1_cell = [](const Outcome& o) { return cell(o.part1, 1); };
    const auto part2_cell
        = [](const Outcome& o) { return is_free_star(o) ? std::string{"★"} : cell(o.part2, 2); };
    auto solved
        = outcomes | std::views::filter([](const Outcome& o) { return not o.part1.empty(); });
    const auto column_width = [&](const auto& cell_of) {
        return std::ranges::fold_left(
            solved | std::views::transform([&](const Outcome& o) {
                return display_width(cell_of(o));
            }),
            std::size_t{6},
            [](const std::size_t a, const std::size_t b) { return std::max(a, b); }
        );
    };
    const auto w1 = column_width(part1_cell);
    const auto w2 = column_width(part2_cell);

    auto       out        = std::string{};
    auto       total      = Milliseconds{};
    const auto rule_width = 3 + 2 + w1 + 2 + w2 + 2 + 10;
    std::format_to(
        std::back_inserter(out),
        "\n{}{} {}{}\n",
        style.bold,
        year,
        std::string(rule_width - 5, '-'),
        style.reset
    );
    std::format_to(
        std::back_inserter(out),
        "{}Day  {}  {}  {:>10}{}\n",
        style.dim,
        pad("Part 1", w1),
        pad("Part 2", w2),
        "Time",
        style.reset
    );
    for (const auto& outcome : outcomes) {
        if (outcome.part1.empty()) {
            std::format_to(
                std::back_inserter(out),
                " {:>2}  {}input missing: set AOC_SESSION and re-run CMake configure{}\n",
                outcome.day,
                style.red,
                style.reset
            );
            continue;
        }
        total += outcome.elapsed;
        std::format_to(
            std::back_inserter(out),
            " {:>2}  {}  {}  {}{:>10}{}\n",
            outcome.day,
            pad(part1_cell(outcome), w1),
            is_free_star(outcome) ? std::format("{}{}{}", style.yellow, pad("★", w2), style.reset)
                                  : pad(part2_cell(outcome), w2),
            style.dim,
            format_duration(outcome.elapsed),
            style.reset
        );
        const auto details = [&](const std::string_view answer, const std::string_view part) {
            if (fits_cell(answer)) { return; }
            std::format_to(std::back_inserter(out), "     {}{}:{}\n", style.dim, part, style.reset);
            const auto screen = is_screen(answer);
            for (const auto line : split_lines(answer)) {
                std::format_to(
                    std::back_inserter(out),
                    "       {}\n",
                    screen ? draw_screen_line(line) : std::string{line}
                );
            }
        };
        details(outcome.part1, "part 1");
        if (not is_free_star(outcome)) { details(outcome.part2, "part 2"); }
    }
    const auto count  = std::ranges::distance(solved);
    const auto footer = std::format("{} day{}", count, count == 1 ? "" : "s");
    std::format_to(
        std::back_inserter(out),
        "{}{}{:>{}}{}\n",
        style.dim,
        footer,
        format_duration(total),
        rule_width - footer.size(),
        style.reset
    );
    return out;
}

[[nodiscard]] inline auto format_summary(
    const std::span<const Outcome> outcomes,
    const Style&                   style
) -> std::optional<std::string> {
    const auto years
        = outcomes | std::views::transform(&Outcome::year) | std::ranges::to<std::vector>();
    if (std::ranges::adjacent_find(years, std::ranges::not_equal_to{}) == years.end()) {
        return std::nullopt;
    }
    auto       distinct = years;
    const auto unique   = std::ranges::unique(distinct);
    distinct.erase(unique.begin(), unique.end());
    const auto total = std::ranges::fold_left(
        outcomes | std::views::transform(&Outcome::elapsed),
        Milliseconds{},
        std::plus{}
    );
    return std::format(
        "\n{}{} years, {} days in {}{}",
        style.bold,
        distinct.size(),
        outcomes.size(),
        format_duration(total),
        style.reset
    );
}
