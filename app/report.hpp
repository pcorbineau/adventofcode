#pragma once

#include "solution.hpp"

#include <aoc/ranges.hpp>

#include <algorithm>
#include <array>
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
    Year         year{};
    Day          day{};
    std::string  part1;
    std::string  part2;
    Milliseconds time1{};
    Milliseconds time2{};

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
        // UTF-8 continuation bytes are 10xxxxxx
        return (static_cast<unsigned char>(c) & 0b1100'0000U) != 0b1000'0000U;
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

// The lines showing an answer too large for its cell, empty when it fits
[[nodiscard]] inline auto detail_lines(
    const Day              day,
    const int              part,
    const std::string_view answer
) -> std::vector<std::string> {
    if (fits_cell(answer)) { return {}; }
    const auto screen = is_screen(answer);
    auto       lines  = std::vector{std::format("Day {} part {}:", day, part)};
    std::ranges::transform(
        split_lines(answer),
        std::back_inserter(lines),
        [&](const std::string_view line) {
            return std::format("  {}", screen ? draw_screen_line(line) : std::string{line});
        }
    );
    return lines;
}

// Right-aligns `text` to `width` columns
[[nodiscard]] inline auto pad_left(
    const std::string_view text,
    const std::size_t      width
) -> std::string {
    return std::format(
        "{}{}",
        std::string(width - std::min(width, display_width(text)), ' '),
        text
    );
}

// The characters joining a border line: its two ends and its cell separators
struct Junctions {
    std::string_view left;
    std::string_view middle;
    std::string_view right;
};

// A border line over cells of `widths` columns, e.g. "├─────┼─────┤"
[[nodiscard]] inline auto rule(
    const std::span<const std::size_t> widths,
    const Junctions&                   junctions,
    const Style&                       style
) -> std::string {
    const auto line = [](const std::size_t width) {
        return std::views::repeat(std::string_view{"─"}, width)
             | std::views::join
             | std::ranges::to<std::string>();
    };
    return std::format(
        "{}{}{}{}{}",
        style.dim,
        junctions.left,
        widths
            | std::views::transform(line)
            | std::views::join_with(junctions.middle)
            | std::ranges::to<std::string>(),
        junctions.right,
        style.reset
    );
}

// A row of cells, already padded to their column widths, between vertical borders
[[nodiscard]] inline auto grid_row(
    const std::span<const std::string> cells,
    const Style&                       style
) -> std::string {
    const auto border = std::format("{}│{}", style.dim, style.reset);
    return std::format(
        "{}{}{}",
        border,
        cells | std::views::join_with(std::string_view{border}) | std::ranges::to<std::string>(),
        border
    );
}

// Renders the table of one year's outcomes; answers that do not fit a cell (pixel screens, long
// lists) span the whole table below their row
[[nodiscard]] inline auto format_year(
    const Year                     year,
    const std::span<const Outcome> outcomes,
    const Style&                   style
) -> std::string {
    constexpr auto time_width = std::size_t{9};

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
    const auto w1     = column_width(part1_cell);
    const auto w2     = column_width(part2_cell);
    // Cell contents plus one space of margin on each side
    const auto widths = std::to_array<std::size_t>(
        {3 + 2, w1 + 2, time_width + 2, w2 + 2, time_width + 2, time_width + 2}
    );
    const auto inner = aoc::sum<std::size_t>(widths) + widths.size() - 1;

    const auto cell = [](const std::string_view styled, const std::string_view prefix) {
        return std::format(" {}{} ", prefix, styled);
    };
    const auto styled
        = [](const std::string_view text, const std::string_view on, const Style& st) {
              return std::format("{}{}{}", on, text, st.reset);
          };
    const auto span_line = [&](const std::string_view text) {
        return grid_row(std::array{std::format(" {}", pad(text, inner - 1))}, style);
    };

    // Rows are either grid rows or full-width spans; borders change at each transition
    auto       lines   = std::vector<std::string>{};
    auto       in_span = true;
    const auto push    = [&](std::string line, const bool span) {
        if (span != in_span) {
            lines.push_back(rule(
                widths,
                span ? Junctions{.left = "├", .middle = "┴", .right = "┤"}
                        : Junctions{.left = "├", .middle = "┬", .right = "┤"},
                style
            ));
            in_span = span;
        }
        lines.push_back(std::move(line));
    };

    lines.push_back(rule(std::array{inner}, {.left = "┌", .middle = "─", .right = "┐"}, style));
    lines.push_back(grid_row(
        std::array{
            std::format(" {}{}{}{}", style.bold, style.yellow, year, style.reset)
                + std::string(inner - 1 - 4, ' '),
        },
        style
    ));
    const auto header = [&](const std::string_view text,
                            const std::size_t      width,
                            const bool             right) {
        return cell(styled(right ? pad_left(text, width) : pad(text, width), style.dim, style), "");
    };
    push(
        grid_row(
            std::array{
                header("Day", 3, true),
                header("Part 1", w1, false),
                header("Time", time_width, true),
                header("Part 2", w2, false),
                header("Time", time_width, true),
                header("Total", time_width, true),
            },
            style
        ),
        false
    );
    lines.push_back(rule(widths, {.left = "├", .middle = "┼", .right = "┤"}, style));

    auto time1 = Milliseconds{};
    auto time2 = Milliseconds{};
    for (const auto& outcome : outcomes) {
        if (outcome.part1.empty()) {
            push(
                span_line(
                    std::format(
                        "Day {}: input missing, set AOC_SESSION and re-run CMake configure",
                        outcome.day
                    )
                ),
                true
            );
            continue;
        }
        const auto free_star  = is_free_star(outcome);
        time1                += outcome.time1;
        time2                += outcome.time2;
        const auto duration   = [&](const Milliseconds ms) {
            return cell(styled(pad_left(format_duration(ms), time_width), style.dim, style), "");
        };
        push(
            grid_row(
                std::array{
                    cell(pad_left(std::format("{}", outcome.day), 3), ""),
                    cell(pad(part1_cell(outcome), w1), ""),
                    duration(outcome.time1),
                    free_star ? cell(styled(pad("★", w2), style.yellow, style), "")
                              : cell(pad(part2_cell(outcome), w2), ""),
                    free_star ? cell(std::string(time_width, ' '), "") : duration(outcome.time2),
                    duration(outcome.elapsed()),
                },
                style
            ),
            false
        );
        auto details = detail_lines(outcome.day, 1, outcome.part1);
        if (not free_star) {
            std::ranges::copy(
                detail_lines(outcome.day, 2, outcome.part2),
                std::back_inserter(details)
            );
        }
        std::ranges::for_each(details, [&](const std::string& line) {
            push(span_line(line), true);
        });
    }

    const auto count = std::ranges::distance(solved);
    lines.push_back(
        rule(widths, {.left = "├", .middle = in_span ? "┬" : "┼", .right = "┤"}, style)
    );
    const auto total = [&](const Milliseconds ms) {
        return cell(styled(pad_left(format_duration(ms), time_width), style.bold, style), "");
    };
    lines.push_back(grid_row(
        std::array{
            cell(std::string(3, ' '), ""),
            cell(
                styled(
                    pad(std::format("{} day{}", count, count == 1 ? "" : "s"), w1),
                    style.bold,
                    style
                ),
                ""
            ),
            total(time1),
            cell(std::string(w2, ' '), ""),
            total(time2),
            total(time1 + time2),
        },
        style
    ));
    lines.push_back(rule(widths, {.left = "└", .middle = "┴", .right = "┘"}, style));

    auto out = std::string{"\n"};
    for (const auto& line : lines) {
        out += line;
        out += '\n';
    }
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
    const auto total = aoc::sum<Milliseconds>(
        outcomes | std::views::transform([](const Outcome& o) { return o.elapsed(); })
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

inline constexpr auto calendar_columns = std::array<std::size_t, 7>{
    calendar_cell,
    calendar_cell,
    calendar_cell,
    calendar_cell,
    calendar_cell,
    calendar_cell,
    calendar_cell,
};

// Renders a year's puzzle days as a framed calendar, solved days starred; every line is exactly
// `calendar_width` columns wide so that calendars can be laid side by side
[[nodiscard]] inline auto format_calendar(
    const Year                 year,
    const std::span<const Day> solved,
    const Style&               style
) -> std::vector<std::string> {
    namespace chrono = std::chrono;

    const auto last  = puzzle_days(year);
    const auto first = chrono::weekday{chrono::sys_days{chrono::year{year} / chrono::December / 1}}
                           .iso_encoding()
                     - 1;
    const auto stars  = std::format("{}/{} ★", solved.size(), last);
    const auto border = std::format("{}│{}", style.dim, style.reset);
    const auto row
        = [&](const std::span<const std::string> cells) { return grid_row(cells, style); };

    auto lines = std::vector<std::string>{
        rule(calendar_columns, {.left = "┌", .middle = "─", .right = "┐"}, style),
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
        rule(calendar_columns, {.left = "├", .middle = "┬", .right = "┤"}, style),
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
    lines.push_back(rule(calendar_columns, {.left = "├", .middle = "┼", .right = "┤"}, style));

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
    lines.push_back(rule(calendar_columns, {.left = "└", .middle = "┴", .right = "┘"}, style));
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
