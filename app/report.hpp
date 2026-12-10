#pragma once

#include "solution.hpp"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <format>
#include <initializer_list>
#include <optional>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <vector>

using Milliseconds = std::chrono::duration<double, std::milli>;

// The answers and timings of one day; an empty `part1` means the input is missing
struct Outcome {
    Year         year;
    Day          day;
    std::string  part1;
    std::string  part2;
    Milliseconds time1;
    Milliseconds time2;

    [[nodiscard]] auto elapsed() const -> Milliseconds { return time1 + time2; }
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
// Advent of Code runs 25 days, 12 since 2025
[[nodiscard]] inline auto puzzle_days(const Year year) -> Day {
    return year >= 2025 ? Day{12} : Day{25};
}

[[nodiscard]] inline auto is_free_star(const Outcome& outcome) -> bool {
    return outcome.day == puzzle_days(outcome.year) and outcome.part2 == "0";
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
[[nodiscard]] inline auto answer_cell(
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
    const auto part1_cell = [](const Outcome& o) { return answer_cell(o.part1, 1); };
    const auto part2_cell = [](const Outcome& o) {
        return is_free_star(o) ? std::string{"★"} : answer_cell(o.part2, 2);
    };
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
    const auto rule_width = 3 + 2 + w1 + 10 + 2 + w2 + 10 + 10;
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
        "{}Day  {}{:>10}  {}{:>10}{:>10}{}\n",
        style.dim,
        pad("Part 1", w1),
        "Time",
        pad("Part 2", w2),
        "Time",
        "Total",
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
        total                += outcome.elapsed();
        const auto free_star  = is_free_star(outcome);
        std::format_to(
            std::back_inserter(out),
            " {:>2}  {}{}{:>10}{}  {}{}{:>10}{:>10}{}\n",
            outcome.day,
            pad(part1_cell(outcome), w1),
            style.dim,
            format_duration(outcome.time1),
            style.reset,
            free_star ? std::format("{}{}{}", style.yellow, pad("★", w2), style.reset)
                      : pad(part2_cell(outcome), w2),
            style.dim,
            free_star ? std::string{} : format_duration(outcome.time2),
            format_duration(outcome.elapsed()),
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
        outcomes | std::views::transform([](const Outcome& o) { return o.elapsed(); }),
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

// Calendar cells are 5 columns wide, framed by box-drawing borders
inline constexpr auto calendar_cell  = std::size_t{5};
inline constexpr auto calendar_width = ((calendar_cell + 1) * 7) + 1;

// A border line of the calendar grid, e.g. "├─────┼─────┤"
// The characters joining a border line: its two ends and its cell separators
struct Junctions {
    std::string_view left;
    std::string_view middle;
    std::string_view right;
};

[[nodiscard]] inline auto calendar_rule(
    const Junctions& junctions,
    const Style&     style
) -> std::string {
    auto cell = std::string{};
    for ([[maybe_unused]] const auto _ : std::views::iota(std::size_t{0}, calendar_cell)) {
        cell += "─";
    }
    auto cells = std::views::repeat(cell, 7)
               | std::views::join_with(junctions.middle)
               | std::ranges::to<std::string>();
    return std::format(
        "{}{}{}{}{}",
        style.dim,
        junctions.left,
        cells,
        junctions.right,
        style.reset
    );
}

// Renders a year's puzzle days as a framed calendar, solved days starred; every line is exactly
// `calendar_width` columns wide so that calendars can be laid side by side
[[nodiscard]] inline auto format_calendar(
    const Year                 year,
    const std::span<const Day> solved,
    const Style&               style
) -> std::vector<std::string> {
    using namespace std::chrono;

    const auto last  = puzzle_days(year);
    const auto first = weekday{sys_days{std::chrono::year{year} / December / 1}}.iso_encoding() - 1;
    const auto stars = std::format("{}/{} ★", solved.size(), last);
    const auto border = std::format("{}│{}", style.dim, style.reset);
    const auto row    = [&](const std::span<const std::string> cells) {
        return std::format(
            "{}{}{}",
            border,
            cells | std::views::join_with(border) | std::ranges::to<std::string>(),
            border
        );
    };

    auto lines = std::vector<std::string>{
        calendar_rule({.left = "┌", .middle = "─", .right = "┐"}, style),
        std::format(
            "{} {}{}{}{}{}{:>{}}{} {}",
            border,
            style.bold,
            style.yellow,
            year,
            style.reset,
            style.dim,
            stars,
            calendar_width - 2 - 2 - 4,
            style.reset,
            border
        ),
        calendar_rule({.left = "├", .middle = "┬", .right = "┤"}, style),
    };
    const auto names
        = std::to_array<std::string_view>({"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"});
    lines.push_back(
        row(names
            | std::views::transform([&](const std::string_view name) {
                  return std::format("{} {} {}", style.dim, name, style.reset);
              })
            | std::ranges::to<std::vector>())
    );
    lines.push_back(calendar_rule({.left = "├", .middle = "┼", .right = "┤"}, style));

    const auto day_cell = [&](const std::size_t slot) {
        if (slot < first or slot >= first + last) { return std::string(calendar_cell, ' '); }
        const auto day = slot - first + 1;
        if (std::ranges::contains(solved, day)) {
            return std::format("{:>3}{}★{} ", day, style.yellow, style.reset);
        }
        return std::format("{}{:>3}{}  ", style.dim, day, style.reset);
    };
    const auto weeks = (first + last + 6) / 7;
    std::ranges::transform(
        std::views::iota(std::size_t{0}, weeks),
        std::back_inserter(lines),
        [&](const std::size_t week) {
            return row(
                std::views::iota(week * 7, (week + 1) * 7)
                | std::views::transform(day_cell)
                | std::ranges::to<std::vector>()
            );
        }
    );
    lines.push_back(calendar_rule({.left = "└", .middle = "┴", .right = "┘"}, style));
    return lines;
}

inline constexpr auto max_calendars_per_row = std::size_t{3};

// Lays calendars side by side, up to `max_calendars_per_row` that fit in `columns`
[[nodiscard]] inline auto format_calendars(
    const std::span<const std::vector<std::string>> calendars,
    const std::size_t                               columns
) -> std::string {
    constexpr auto gap     = std::size_t{2};
    const auto     per_row = std::min(
        1 + ((columns - std::min(columns, calendar_width)) / (calendar_width + gap)),
        max_calendars_per_row
    );
    const auto spacer = std::string(gap, ' ');
    const auto blank  = std::string(calendar_width, ' ');
    auto       out    = std::string{};
    for (const auto row : calendars | std::views::chunk(per_row)) {
        const auto height
            = std::ranges::max(row | std::views::transform(&std::vector<std::string>::size));
        out += '\n';
        for (const auto line : std::views::iota(std::size_t{0}, height)) {
            auto text = row
                      | std::views::transform([&](const std::vector<std::string>& calendar) {
                            return line < calendar.size() ? std::string_view{calendar.at(line)}
                                                          : std::string_view{blank};
                        })
                      | std::views::join_with(std::string_view{spacer})
                      | std::ranges::to<std::string>();
            const auto end = text.find_last_not_of(' ');
            text.resize(end == std::string::npos ? 0 : end + 1);
            out += text;
            out += '\n';
        }
    }
    return out;
}
