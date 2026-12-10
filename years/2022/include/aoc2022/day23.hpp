#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day23.hpp>

#include <algorithm>
#include <array>
#include <bitset>
#include <functional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2022::day23 {

// Each row of the grove as bits (bit i = column i) so that a round handles whole rows at once
inline constexpr auto columns = usize{256};
using Row                     = std::bitset<columns>;

// Rules in their initial order
inline constexpr auto north = usize{0};
inline constexpr auto south = usize{1};
inline constexpr auto west  = usize{2};
inline constexpr auto east  = usize{3};

class Grove {
  public:
    constexpr explicit Grove(const std::string_view input) {
        const auto scan   = lines(input) | std::ranges::to<std::vector>();
        // Room left around the scan for the elves to spread
        const auto margin = std::max(scan.size(), usize{12});
        rows_.resize(scan.size() + (2 * margin));
        std::ranges::for_each(std::views::iota(usize{0}, scan.size()), [&](const usize y) {
            std::ranges::for_each(
                std::views::iota(usize{0}, scan.at(y).size()),
                [&](const usize x) {
                    rows_.at(y + margin).set(x + margin, scan.at(y).at(x) == '#');
                }
            );
        });
    }

    // Plays a round; false when no elf moved
    constexpr auto round() -> bool {
        const auto inner     = std::views::iota(usize{1}, rows_.size() - 1);
        auto       proposals = std::vector<std::array<Row, 4>>(rows_.size());
        std::ranges::for_each(inner, [&](const usize y) {
            const auto& up      = rows_.at(y - 1);
            const auto& down    = rows_.at(y + 1);
            const auto  column  = up | rows_.at(y) | down;
            const auto  blocked = std::array{
                up | (up << 1) | (up >> 1),
                down | (down << 1) | (down >> 1),
                column << 1,
                column >> 1,
            };
            auto waiting
                = rows_.at(y) & (blocked.at(0) | blocked.at(1) | blocked.at(2) | blocked.at(3));
            std::ranges::for_each(
                std::views::iota(first_rule_, first_rule_ + 4),
                [&](const usize index) {
                    const auto rule           = index % 4;
                    proposals.at(y).at(rule)  = waiting & ~blocked.at(rule);
                    waiting                  &= ~proposals.at(y).at(rule);
                }
            );
        });
        // Only elves facing each other can pick the same cell
        auto vertical   = std::vector<Row>(rows_.size());
        auto horizontal = std::vector<Row>(rows_.size());
        std::ranges::for_each(inner, [&](const usize y) {
            vertical.at(y)   = proposals.at(y + 1).at(north) & proposals.at(y - 1).at(south);
            horizontal.at(y) = (proposals.at(y).at(west) >> 1) & (proposals.at(y).at(east) << 1);
        });
        auto moved = false;
        auto next  = rows_;
        std::ranges::for_each(inner, [&](const usize y) {
            const auto& proposal = proposals.at(y);
            const auto  leaving  = (proposal.at(north) & ~vertical.at(y - 1))
                               | (proposal.at(south) & ~vertical.at(y + 1))
                               | (proposal.at(west) & ~(horizontal.at(y) << 1))
                               | (proposal.at(east) & ~(horizontal.at(y) >> 1));
            const auto arriving
                = ((proposals.at(y + 1).at(north) | proposals.at(y - 1).at(south))
                   & ~vertical.at(y))
                | (((proposal.at(west) >> 1) | (proposal.at(east) << 1)) & ~horizontal.at(y));
            next.at(y) = (rows_.at(y) & ~leaving) | arriving;
            moved      = moved or leaving.any();
        });
        rows_ = std::move(next);
        ++first_rule_;
        return moved;
    }

    [[nodiscard]] constexpr auto empty_ground() const -> Result {
        const auto all  = std::ranges::fold_left(rows_, Row{}, std::bit_or{});
        const auto span = [](const usize size, const auto used) {
            const auto [first, last]
                = std::ranges::minmax(std::views::iota(usize{0}, size) | std::views::filter(used));
            return static_cast<Result>(last - first + 1);
        };
        const auto width  = span(columns, [&](const usize x) { return all.test(x); });
        const auto height = span(rows_.size(), [&](const usize y) { return rows_.at(y).any(); });
        return (width * height)
             - sum(rows_ | std::views::transform([](const Row& row) { return row.count(); }));
    }

  private:
    std::vector<Row> rows_;
    usize            first_rule_{0};
};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto grove = Grove{input};
    std::ranges::for_each(std::views::iota(0, 10), [&](const i32 /*round*/) { grove.round(); });
    return grove.empty_ground();
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto grove  = Grove{input};
    auto rounds = Result{0};
    repeat_until([&] {
        ++rounds;
        return not grove.round();
    });
    return rounds;
}

namespace tests {
inline constexpr auto input              = R"(....#..
..###.#
#...#.#
.#...##
#.###..
##.#.##
.#..#..
)";
inline constexpr auto expected_result_p1 = Result{110};
inline constexpr auto expected_result_p2 = Result{20};

inline constexpr auto puzzle_expected_p1 = Result{3689};
inline constexpr auto puzzle_expected_p2 = Result{965};
} // namespace tests

} // namespace aoc::y2022::day23
