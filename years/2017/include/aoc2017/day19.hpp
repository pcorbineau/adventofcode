#pragma once
#include <aoc/iterate.hpp>
#include <aoc/point.hpp>
#include <aoc/text.hpp>
#include <aoc2017/inputs/day19.hpp>

#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2017::day19 {

struct Diagram {
    std::vector<std::string_view> rows;

    // ' ' outside of the diagram
    [[nodiscard]] constexpr auto at(const Point<isize> point) const -> char {
        if (point.y < 0 or point.y >= std::ssize(rows)) { return ' '; }
        const auto row = rows.at(static_cast<usize>(point.y));
        return point.x < 0 or point.x >= std::ssize(row) ? ' '
                                                         : row.at(static_cast<usize>(point.x));
    }
};

struct Packet {
    Point<isize> position;
    Point<isize> direction;
    std::string  letters;
    Result       steps;
};

// Follows the tubes from the top to their end
[[nodiscard]] constexpr auto follow(const std::string_view input) -> Packet {
    const auto diagram = Diagram{lines(input) | std::ranges::to<std::vector>()};
    auto       packet  = Packet{
               .position  = {.x = static_cast<isize>(diagram.rows.front().find('|')), .y = 0},
               .direction = {.x = 0, .y = 1},
               .letters   = {},
               .steps     = 0,
    };
    repeat_until([&] {
        const auto tile = diagram.at(packet.position);
        if (tile == ' ') { return true; }
        if (tile >= 'A' and tile <= 'Z') { packet.letters += tile; }
        if (tile == '+') {
            const auto left = quarter_turn(packet.direction);
            packet.direction
                = diagram.at(packet.position + left) == ' ' ? Point<isize>{} - left : left;
        }
        packet.position = packet.position + packet.direction;
        ++packet.steps;
        return false;
    });
    return packet;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> std::string {
    return follow(input).letters;
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return follow(input).steps;
}

namespace tests {
inline constexpr auto input              = "     |          \n"
                                           "     |  +--+    \n"
                                           "     A  |  C    \n"
                                           " F---|----E|--+ \n"
                                           "     |  |  |  D \n"
                                           "     +B-+  +--+ \n";
inline constexpr auto expected_result_p1 = "ABCDEF";
inline constexpr auto expected_result_p2 = Result{38};

inline constexpr auto puzzle_expected_p1 = "SXWAIBUZY";
inline constexpr auto puzzle_expected_p2 = Result{16676};
} // namespace tests

} // namespace aoc::y2017::day19
