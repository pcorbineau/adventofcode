#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day24.hpp>

#include <algorithm>
#include <bitset>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day24 {

// Each row of the valley (walls excluded) as bits, bit i = column i
using Row = std::bitset<128>;

class Valley {
  public:
    constexpr explicit Valley(const std::string_view input) {
        const auto scan      = lines(input) | std::ranges::to<std::vector>();
        width_               = scan.front().size() - 2;
        height_              = scan.size() - 2;
        const auto blizzards = [&](const char kind) {
            return std::views::iota(usize{1}, scan.size() - 1)
                 | std::views::transform([&](const usize y) {
                       auto row = Row{};
                       std::ranges::for_each(
                           std::views::iota(usize{0}, width_),
                           [&](const usize x) { row.set(x, scan.at(y).at(x + 1) == kind); }
                       );
                       return row;
                   })
                 | std::ranges::to<std::vector>();
        };
        rights_ = blizzards('>');
        lefts_  = blizzards('<');
        downs_  = blizzards('v');
        ups_    = blizzards('^');
        std::ranges::for_each(std::views::iota(usize{0}, width_), [this](const usize x) {
            inside_.set(x);
        });
    }

    // Minute of arrival when leaving at `start`, from the entrance (top left) or the exit (bottom
    // right)
    [[nodiscard]] constexpr auto cross(
        const Result start,
        const bool   from_entrance
    ) const -> Result {
        const auto first  = from_entrance ? usize{0} : height_ - 1;
        const auto column = from_entrance ? usize{0} : width_ - 1;
        const auto last   = height_ - 1 - first;
        const auto goal   = width_ - 1 - column;
        auto       reach  = std::vector<Row>(height_);
        auto       time   = start;
        repeat_until([&] {
            ++time;
            const auto previous = reach;
            std::ranges::for_each(std::views::iota(usize{0}, height_), [&](const usize y) {
                auto row = previous.at(y) | (previous.at(y) << 1) | (previous.at(y) >> 1);
                if (y > 0) { row |= previous.at(y - 1); }
                if (y + 1 < height_) { row |= previous.at(y + 1); }
                // Waiting at the start of the valley is always possible
                if (y == first) { row.set(column); }
                reach.at(y) = row & inside_ & ~blocked(y, time);
            });
            return previous.at(last).test(goal);
        });
        return time;
    }

  private:
    usize            width_;
    usize            height_;
    Row              inside_;
    std::vector<Row> rights_;
    std::vector<Row> lefts_;
    std::vector<Row> downs_;
    std::vector<Row> ups_;

    [[nodiscard]] constexpr auto rotate(
        const Row&  row,
        const usize shift,
        const bool  toward_right
    ) const -> Row {
        const auto by = shift % width_;
        if (by == 0) { return row; }
        return (toward_right ? (row << by) | (row >> (width_ - by))
                             : (row >> by) | (row << (width_ - by)))
             & inside_;
    }

    // NOLINTBEGIN(bugprone-easily-swappable-parameters)
    [[nodiscard]] constexpr auto blocked(
        const usize  y,
        const Result time
    ) const -> Row {
        const auto t = static_cast<usize>(time);
        return rotate(rights_.at(y), t, true)
             | rotate(lefts_.at(y), t, false)
             | downs_.at((y + height_ - (t % height_)) % height_)
             | ups_.at((y + t) % height_);
    }
    // NOLINTEND(bugprone-easily-swappable-parameters)
};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return Valley{input}.cross(0, true);
}

// There, back for the snacks, and there again
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto valley = Valley{input};
    return valley.cross(valley.cross(valley.cross(0, true), false), true);
}

namespace tests {
inline constexpr auto input              = R"(#.######
#>>.<^<#
#.<..<<#
#>v.><>#
#<^v^^>#
######.#
)";
inline constexpr auto expected_result_p1 = Result{18};
inline constexpr auto expected_result_p2 = Result{54};

inline constexpr auto puzzle_expected_p1 = Result{308};
inline constexpr auto puzzle_expected_p2 = Result{908};
} // namespace tests

} // namespace aoc::y2022::day24
