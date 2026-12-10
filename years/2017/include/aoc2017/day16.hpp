#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day16.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2017::day16 {

inline constexpr auto program_count = usize{16};

struct Move {
    char  kind; // 's'pin, e'x'change or 'p'artner
    usize first;
    usize second;
    char  first_name;
    char  second_name;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Move> {
    return split(strip(input), ',')
         | std::views::transform([](const std::string_view move) {
               const auto slash = move.find('/');
               return Move{
                   .kind        = move.front(),
                   .first       = parse_integer<usize>(move.substr(1)),
                   .second      = slash == std::string_view::npos
                                    ? 0
                                    : parse_integer<usize>(move.substr(slash + 1)),
                   .first_name  = move.at(1),
                   .second_name = move.back(),
               };
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto dance(
    const std::vector<Move>& moves,
    std::string              programs
) -> std::string {
    std::ranges::for_each(moves, [&](const Move& move) {
        switch (move.kind) {
        case 's':
            std::ranges::rotate(programs, programs.end() - static_cast<isize>(move.first));
            break;
        case 'x': std::swap(programs.at(move.first), programs.at(move.second)); break;
        default:
            std::swap(
                programs.at(index_of(programs, move.first_name)),
                programs.at(index_of(programs, move.second_name))
            );
        }
    });
    return programs;
}

[[nodiscard]] constexpr auto line_up(const usize count) -> std::string {
    return std::views::iota(usize{0}, count)
         | std::views::transform([](const usize index) { return static_cast<char>('a' + index); })
         | std::ranges::to<std::string>();
}

[[nodiscard]] constexpr auto part1(
    const std::string_view input,
    const usize            count = program_count
) -> std::string {
    return dance(parse_input(input), line_up(count));
}

struct Show {
    usize programs = program_count;
    usize dances   = 1'000'000'000;
};

[[nodiscard]] constexpr auto part2(
    const std::string_view input,
    const Show             show = {}
) -> std::string {
    const auto dances = show.dances;
    const auto moves  = parse_input(input);
    const auto next   = [&](const std::string& programs) { return dance(moves, programs); };
    const auto start  = line_up(show.programs);
    const auto cycle  = find_cycle(start, next);
    const auto skipped
        = dances < cycle.start ? dances : cycle.start + ((dances - cycle.start) % cycle.length);
    return std::ranges::fold_left(
        std::views::iota(usize{0}, skipped),
        start,
        [&](const std::string& programs, const usize /*dance*/) { return next(programs); }
    );
}

namespace tests {
inline constexpr auto input              = "s1,x3/4,pe/b\n";
inline constexpr auto count              = usize{5};
inline constexpr auto expected_result_p1 = "baedc";
inline constexpr auto show               = Show{.programs = 5, .dances = 2};
inline constexpr auto expected_result_p2 = "ceadb";

inline constexpr auto puzzle_expected_p1 = "bijankplfgmeodhc";
inline constexpr auto puzzle_expected_p2 = "bpjahknliomefdgc";
} // namespace tests

} // namespace aoc::y2017::day16
