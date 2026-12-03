#pragma once

#include <aoc2026/days.hpp>
#include <aoc2026/types.hpp>

#include <array>
#include <cstring>
#include <format>
#include <fstream>
#include <print>
#include <string>
#include <string_view>
#include <utility>

using Day = aoc2026::u8;

inline auto parse_args(
    const int         argc,
    const char* const argv[]
) -> Day {
    if (argc != 2) {
        std::println("Usage: {} <day>", argv[0]);
        std::exit(1);
    }
    Day day{};
    std::from_chars(argv[1], argv[1] + std::strlen(argv[1]), day);
    if (day < 1 or day > 25) {
        std::println("Invalid day: {}. Day must be between 1 and 25.", day);
        std::exit(1);
    }

    return day;
}

inline auto loading_input_file(const Day day) -> std::string {
    const auto input_file = std::format(AOC_INPUTS_DIR "/{:02}.txt", day);

    std::ifstream file(input_file);
    if (!file.is_open()) {
        std::println("Failed to open input file: {}", input_file);
        std::exit(1);
    }
    return std::string{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
}

enum class Part { One = 1, Two = 2 };

// Primary template: any day without a dedicated specialization is
// unimplemented.
template <Day N>
struct Solver {
    auto operator()(
        Part,
        std::string_view
    ) const -> std::string {
        return "unimplemented";
    }
};

// Registers a day: AOC_DAY(1, day01) maps day 1 to aoc2026::day01::part1/part2.
#define AOC_DAY(N, NS)                                                                             \
    template <>                                                                                    \
    struct Solver<N> {                                                                             \
        auto operator()(                                                                           \
            Part             part,                                                                 \
            std::string_view input                                                                 \
        ) const -> std::string {                                                                   \
            return part == Part::One ? std::format("{}", aoc2026::NS::part1(input))                \
                                     : std::format("{}", aoc2026::NS::part2(input));               \
        }                                                                                          \
    };

using SolverFn = auto (*)(
    Part,
    std::string_view
) -> std::string;

// Variable template so it is only instantiated where it is used (in main),
// after every AOC_DAY specialization has been declared.
template <aoc2026::usize Count = 25>
constexpr auto solvers = []<aoc2026::usize... Is>(std::index_sequence<Is...>) {
    return std::array<SolverFn, sizeof...(Is)>{
        +[](Part part, std::string_view input) -> std::string {
            return Solver<static_cast<Day>(Is) + 1>{}(part, input);
        }...
    };
}(std::make_index_sequence<Count>{});
