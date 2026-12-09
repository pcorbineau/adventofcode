#pragma once

#include <aoc2025/days.hpp>
#include <aoc2025/types.hpp>

#include <array>
#include <charconv>
#include <expected>
#include <format>
#include <fstream>
#include <iterator>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>

using Day = aoc2025::u8;

enum class RunnerError : aoc2025::u8 { Usage, InvalidDay, InputNotFound };

template <typename T>
using Result = std::expected<T, RunnerError>;

[[nodiscard]] constexpr auto describe(const RunnerError error) noexcept -> std::string_view {
    switch (error) {
    case RunnerError::Usage:         return "Usage: aoc2025 <day>";
    case RunnerError::InvalidDay:    return "Invalid day. Day must be between 1 and 25.";
    case RunnerError::InputNotFound: return "Failed to open input file.";
    }
    std::unreachable();
}

[[nodiscard]] inline auto parse_args(const std::span<const char* const> args) -> Result<Day> {
    if (args.size() != 2) { return std::unexpected{RunnerError::Usage}; }
    const auto arg = std::string_view{args.back()};
    auto       day = Day{};
    const auto [ptr, ec]
        = std::from_chars(std::to_address(arg.begin()), std::to_address(arg.end()), day);
    if (ec != std::errc{} or ptr != std::to_address(arg.end()) or day < 1 or day > 25) {
        return std::unexpected{RunnerError::InvalidDay};
    }

    return day;
}

[[nodiscard]] inline auto loading_input_file(const Day day) -> Result<std::string> {
    const auto input_file = std::format(AOC_INPUTS_DIR "/{:02}.txt", day);

    std::ifstream file(input_file);
    if (not file.is_open()) { return std::unexpected{RunnerError::InputNotFound}; }
    return std::string{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
}

enum class Part : aoc2025::u8 { One = 1, Two = 2 };

// Days without AOC_DAY
template <Day N>
struct Solver {
    auto operator()(
        [[maybe_unused]] Part             part,
        [[maybe_unused]] std::string_view input
    ) const -> std::string {
        return std::string{"unimplemented"};
    }
};

// AOC_DAY(1, day01) maps day 1 to aoc2025::day01::part1/part2 (a macro to
// splice the namespace name)
// NOLINTNEXTLINE(cppcoreguidelines-macro-usage)
#define AOC_DAY(N, NS)                                                                             \
    template <>                                                                                    \
    struct Solver<N> {                                                                             \
        auto operator()(                                                                           \
            Part             part,                                                                 \
            std::string_view input                                                                 \
        ) const -> std::string {                                                                   \
            return part == Part::One ? std::format("{}", aoc2025::NS::part1(input))                \
                                     : std::format("{}", aoc2025::NS::part2(input));               \
        }                                                                                          \
    };

using SolverFn = std::string (*)(
    Part,
    std::string_view
);

// Template, so instantiated in main after every AOC_DAY
template <aoc2025::usize Count = 25>
constexpr auto solvers = []<aoc2025::usize... Is>(std::index_sequence<Is...>) consteval {
    return std::array<SolverFn, sizeof...(Is)>{
        +[](Part part, std::string_view input) -> std::string {
            return Solver<static_cast<Day>(Is) + 1>{}(part, input);
        }...
    };
}(std::make_index_sequence<Count>{});
