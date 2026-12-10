#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2016/inputs/day11.hpp>

#include <algorithm>
#include <iterator>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2016::day11 {

inline constexpr auto top_floor = u8{3};

// Floors of each generator (even index) and its microchip (next odd index)
using Items = std::vector<u8>;

// Elevator floor + sorted (generator, microchip) floor pairs: interchangeable pairs share a key
using Key = u64;

// A floor 0..3 takes 2 bits; a pair packs its generator and microchip floors
inline constexpr auto floor_bits = 2U;
inline constexpr auto floor_mask = (Key{1} << floor_bits) - 1;
inline constexpr auto pair_bits  = 2 * floor_bits;

[[nodiscard]] constexpr auto encode(
    const u8     elevator,
    const Items& items
) -> Key {
    auto pairs = std::views::iota(usize{0}, items.size() / 2)
               | std::views::transform([&](const usize pair) {
                     return Key{items.at(2 * pair)} | (Key{items.at((2 * pair) + 1)} << floor_bits);
                 })
               | std::ranges::to<std::vector>();
    std::ranges::sort(pairs);
    return std::ranges::fold_left(pairs, Key{elevator}, [](const Key key, const Key pair) {
        return (key << pair_bits) | pair;
    });
}

[[nodiscard]] constexpr auto decode(
    Key         key,
    const usize pair_count
)
    -> std::pair<
        u8,
        Items> {
    auto items = Items(pair_count * 2);
    std::ranges::for_each(
        std::views::iota(usize{0}, pair_count) | std::views::reverse,
        [&](const usize pair) {
            items.at(2 * pair)         = static_cast<u8>(key & floor_mask);
            items.at((2 * pair) + 1)   = static_cast<u8>((key >> floor_bits) & floor_mask);
            key                      >>= pair_bits;
        }
    );
    return {static_cast<u8>(key), items};
}

// No microchip shares a floor with a foreign generator unless its own generator is there
[[nodiscard]] constexpr auto is_safe(const Items& items) -> bool {
    return std::ranges::none_of(
        std::views::iota(usize{0}, items.size() / 2),
        [&](const usize pair) {
            const auto chip = items.at((2 * pair) + 1);
            return chip != items.at(2 * pair)
               and std::ranges::contains(items | std::views::stride(2), chip);
        }
    );
}

[[nodiscard]] constexpr auto next_keys(
    const Key   key,
    const usize pair_count
) -> std::vector<Key> {
    const auto [elevator, items] = decode(key, pair_count);
    const auto here
        = std::views::iota(usize{0}, items.size())
        | std::views::filter([&](const usize item) { return items.at(item) == elevator; })
        | std::ranges::to<std::vector>();
    const auto moves = [&](const u8 floor, const bool two) {
        auto keys = std::vector<Key>{};
        std::ranges::for_each(std::views::iota(usize{0}, here.size()), [&](const usize first) {
            std::ranges::for_each(
                std::views::iota(two ? first + 1 : first, two ? here.size() : first + 1),
                [&](const usize second) {
                    auto moved                = items;
                    moved.at(here.at(first))  = floor;
                    moved.at(here.at(second)) = floor;
                    if (is_safe(moved)) { keys.push_back(encode(floor, moved)); }
                }
            );
        });
        return keys;
    };
    // Moving one item rather than two never helps upwards, nor two rather than one downwards
    auto keys = std::vector<Key>{};
    if (elevator < top_floor) {
        auto up = moves(elevator + 1, true);
        keys    = up.empty() ? moves(elevator + 1, false) : std::move(up);
    }
    if (std::ranges::any_of(items, [&](const u8 floor) { return floor < elevator; })) {
        auto down = moves(elevator - 1, false);
        std::ranges::move(
            down.empty() ? moves(elevator - 1, true) : std::move(down),
            std::back_inserter(keys)
        );
    }
    return keys;
}

// Breadth-first by levels: moves are reversible, so only the last two levels can be revisited
[[nodiscard]] constexpr auto fewest_steps(const Items& items) -> Result {
    const auto pair_count = items.size() / 2;
    const auto goal       = encode(top_floor, Items(items.size(), top_floor));
    auto       frontier   = std::vector<Key>{encode(0, items)};
    auto       previous   = std::vector<Key>{};
    Result     steps      = 0;
    repeat_until([&] {
        if (std::ranges::binary_search(frontier, goal)) { return true; }
        auto next = frontier
                  | std::views::transform([&](const Key key) { return next_keys(key, pair_count); })
                  | std::views::join
                  | std::ranges::to<std::vector>();
        std::ranges::sort(next);
        const auto [last, end] = std::ranges::unique(next);
        next.erase(last, end);
        auto fresh = std::vector<Key>{};
        std::ranges::set_difference(next, frontier, std::back_inserter(fresh));
        next.clear();
        std::ranges::set_difference(fresh, previous, std::back_inserter(next));
        previous = std::exchange(frontier, std::move(next));
        ++steps;
        return false;
    });
    return steps;
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Items {
    auto elements = std::vector<std::string_view>{};
    auto items    = Items{};
    std::ranges::for_each(lines(input) | std::views::enumerate, [&](const auto& indexed) {
        const auto [floor, line] = indexed;
        const auto words         = split(line, ' ') | std::ranges::to<std::vector>();
        std::ranges::for_each(std::views::iota(usize{1}, words.size()), [&](const usize word) {
            const auto is_generator = words.at(word).starts_with("generator");
            if (not is_generator and not words.at(word).starts_with("microchip")) { return; }
            const auto element = words.at(word - 1).substr(0, words.at(word - 1).find('-'));
            const auto index   = index_of(elements, element);
            if (index == elements.size()) {
                elements.push_back(element);
                items.resize(items.size() + 2);
            }
            items.at((2 * index) + (is_generator ? 0 : 1)) = static_cast<u8>(floor);
        });
    });
    return items;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return fewest_steps(parse_input(input));
}

// Two more pairs (elerium, dilithium) on the first floor
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto items = parse_input(input);
    items.resize(items.size() + 4, 0);
    return fewest_steps(items);
}

namespace tests {
inline constexpr auto input
    = R"(The first floor contains a hydrogen-compatible microchip and a lithium-compatible microchip.
The second floor contains a hydrogen generator.
The third floor contains a lithium generator.
The fourth floor contains nothing relevant.
)";
inline constexpr auto expected_result_p1 = Result{11};

inline constexpr auto puzzle_expected_p1 = Result{37};
inline constexpr auto puzzle_expected_p2 = Result{61};
} // namespace tests

} // namespace aoc::y2016::day11
