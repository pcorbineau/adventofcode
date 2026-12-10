#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day20.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day20 {

// Indices of the numbers in their circular order, cut into blocks so that moving one is cheap
class Ring {
  public:
    constexpr explicit Ring(const usize size) : block_of_(size) {
        const auto ids = std::views::iota(usize{0}, size) | std::ranges::to<std::vector>();
        rebuild(ids);
    }

    // Moves `id` forward by `offset` places
    // NOLINTBEGIN(bugprone-easily-swappable-parameters)
    constexpr auto move(
        const usize  id,
        const Result offset
    ) -> void {
        const auto size   = static_cast<Result>(block_of_.size());
        auto&      source = blocks_.at(block_of_.at(id));
        const auto it     = std::ranges::find(source, id);
        const auto from   = static_cast<Result>(start_of(block_of_.at(id)))
                        + std::ranges::distance(source.begin(), it);
        source.erase(it);
        const auto to
            = static_cast<usize>((((from + offset) % (size - 1)) + size - 1) % (size - 1));
        // Last block starting at or before `to`
        auto       start = usize{0};
        const auto block = std::ranges::find_if(
            std::views::iota(usize{0}, blocks_.size()),
            [&](const usize index) {
                if (to <= start + blocks_.at(index).size()) { return true; }
                start += blocks_.at(index).size();
                return false;
            }
        );
        auto& target = blocks_.at(*block);
        target.insert(target.begin() + static_cast<isize>(to - start), id);
        block_of_.at(id) = *block;
    }
    // NOLINTEND(bugprone-easily-swappable-parameters)

    [[nodiscard]] constexpr auto order() const -> std::vector<usize> {
        return blocks_ | std::views::join | std::ranges::to<std::vector>();
    }

    // Evens out the blocks
    constexpr auto rebuild(const std::vector<usize>& ids) -> void {
        constexpr auto block_size = usize{64};
        blocks_                   = ids
                | std::views::chunk(block_size)
                | std::views::transform([](const auto chunk) {
                      return chunk | std::ranges::to<std::vector>();
                  })
                | std::ranges::to<std::vector>();
        std::ranges::for_each(std::views::iota(usize{0}, ids.size()), [&](const usize index) {
            block_of_.at(ids.at(index)) = index / block_size;
        });
    }

  private:
    std::vector<std::vector<usize>> blocks_;
    std::vector<usize>              block_of_;

    [[nodiscard]] constexpr auto start_of(const usize block) const -> usize {
        return sum<usize>(
            blocks_ | std::views::take(block) | std::views::transform([](const auto& ids) {
                return ids.size();
            })
        );
    }
};

// NOLINTBEGIN(bugprone-easily-swappable-parameters)
[[nodiscard]] constexpr auto grove_coordinates(
    const std::string_view input,
    const Result           key,
    const i32              rounds
) -> Result {
    const auto numbers = lines(input)
                       | to_integer<Result>
                       | std::views::transform([key](const Result number) { return number * key; })
                       | std::ranges::to<std::vector>();
    auto ring = Ring{numbers.size()};
    std::ranges::for_each(std::views::iota(0, rounds), [&](const i32 /*round*/) {
        std::ranges::for_each(std::views::iota(usize{0}, numbers.size()), [&](const usize id) {
            ring.move(id, numbers.at(id));
        });
        ring.rebuild(ring.order());
    });
    const auto order = ring.order();
    const auto zero  = index_of(order, index_of(numbers, Result{0}));
    return sum(
        std::views::iota(1, 4) | std::views::transform([&](const i32 step) {
            return numbers.at(order.at((zero + (static_cast<usize>(step) * 1000)) % order.size()));
        })
    );
}
// NOLINTEND(bugprone-easily-swappable-parameters)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return grove_coordinates(input, 1, 1);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return grove_coordinates(input, 811'589'153, 10);
}

namespace tests {
inline constexpr auto input              = R"(1
2
-3
3
-2
0
4
)";
inline constexpr auto expected_result_p1 = Result{3};
inline constexpr auto expected_result_p2 = Result{1623178306};

inline constexpr auto puzzle_expected_p1 = Result{16533};
inline constexpr auto puzzle_expected_p2 = Result{4789999181006};
} // namespace tests

} // namespace aoc::y2022::day20
