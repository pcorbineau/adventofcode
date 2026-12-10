#pragma once
#include <aoc/text.hpp>
#include <aoc2015/inputs/day21.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2015::day21 {

inline constexpr Result player_hit_points = 100;

struct Item {
    Result cost;
    Result damage;
    Result armor;

    [[nodiscard]] friend constexpr auto operator+(
        const Item& lhs,
        const Item& rhs
    ) noexcept -> Item {
        return {
            .cost   = lhs.cost + rhs.cost,
            .damage = lhs.damage + rhs.damage,
            .armor  = lhs.armor + rhs.armor,
        };
    }
};

// clang-format off
inline constexpr auto weapons = std::to_array<Item>({
    {.cost = 8, .damage = 4, .armor = 0},
    {.cost = 10, .damage = 5, .armor = 0},
    {.cost = 25, .damage = 6, .armor = 0},
    {.cost = 40, .damage = 7, .armor = 0},
    {.cost = 74, .damage = 8, .armor = 0},
});
// Armor is optional: the free item stands for none
inline constexpr auto armors = std::to_array<Item>({
    {.cost = 0, .damage = 0, .armor = 0},
    {.cost = 13, .damage = 0, .armor = 1},
    {.cost = 31, .damage = 0, .armor = 2},
    {.cost = 53, .damage = 0, .armor = 3},
    {.cost = 75, .damage = 0, .armor = 4},
    {.cost = 102, .damage = 0, .armor = 5},
});
inline constexpr auto rings = std::to_array<Item>({
    {.cost = 25, .damage = 1, .armor = 0},
    {.cost = 50, .damage = 2, .armor = 0},
    {.cost = 100, .damage = 3, .armor = 0},
    {.cost = 20, .damage = 0, .armor = 1},
    {.cost = 40, .damage = 0, .armor = 2},
    {.cost = 80, .damage = 0, .armor = 3},
});
// clang-format on

struct Fighter {
    Result hit_points;
    Result damage;
    Result armor;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Fighter {
    const auto stats = lines(input)
                     | std::views::transform([](const std::string_view line) {
                           return parse_integer<Result>(
                               line.substr(line.find(": ") + std::string_view{": "}.size())
                           );
                       })
                     | std::ranges::to<std::vector>();
    return {.hit_points = stats.at(0), .damage = stats.at(1), .armor = stats.at(2)};
}

// The player strikes first
[[nodiscard]] constexpr auto player_wins(
    const Fighter& player,
    const Fighter& boss
) noexcept -> bool {
    const auto turns_to_kill = [](const Fighter& attacker, const Fighter& defender) {
        const auto hit = std::max(Result{1}, attacker.damage - defender.armor);
        return (defender.hit_points + hit - 1) / hit;
    };
    return turns_to_kill(player, boss) <= turns_to_kill(boss, player);
}

// Every loadout: one weapon, an optional armor and up to two rings
[[nodiscard]] constexpr auto loadouts() -> std::vector<Item> {
    auto ring_sets = std::vector<Item>{Item{}};
    std::ranges::copy(rings, std::back_inserter(ring_sets));
    std::ranges::copy(
        std::views::cartesian_product(rings, rings) | std::views::filter([](const auto pair) {
            return std::get<0>(pair).cost < std::get<1>(pair).cost;
        }) | std::views::transform([](const auto pair) {
            return std::get<0>(pair) + std::get<1>(pair);
        }),
        std::back_inserter(ring_sets)
    );
    return std::views::cartesian_product(weapons, armors, ring_sets)
         | std::views::transform([](const auto items) {
               const auto [weapon, armor, ring_set] = items;
               return weapon + armor + ring_set;
           })
         | std::ranges::to<std::vector>();
}

// Costs of the loadouts whose fight against the boss ends as `win`
[[nodiscard]] constexpr auto costs(
    const std::string_view input,
    const bool             win
) -> std::vector<Result> {
    const auto boss = parse_input(input);
    return loadouts()
         | std::views::filter([&](const Item& loadout) {
               const auto player = Fighter{
                   .hit_points = player_hit_points,
                   .damage     = loadout.damage,
                   .armor      = loadout.armor,
               };
               return player_wins(player, boss) == win;
           })
         | std::views::transform(&Item::cost)
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::min(costs(input, true));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::max(costs(input, false));
}

namespace tests {
inline constexpr auto player = Fighter{.hit_points = 8, .damage = 5, .armor = 5};
inline constexpr auto boss   = Fighter{.hit_points = 12, .damage = 7, .armor = 2};

inline constexpr auto puzzle_expected_p1 = Result{91};
inline constexpr auto puzzle_expected_p2 = Result{158};
} // namespace tests

} // namespace aoc::y2015::day21
