#pragma once
#include <aoc/text.hpp>
#include <aoc2015/inputs/day22.hpp>

#include <algorithm>
#include <array>
#include <limits>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2015::day22 {

inline constexpr Result unreachable = std::numeric_limits<Result>::max();

enum class Spell : u8 { missile, drain, shield, poison, recharge };

inline constexpr auto spells
    = std::array{Spell::missile, Spell::drain, Spell::shield, Spell::poison, Spell::recharge};

[[nodiscard]] constexpr auto cost(const Spell spell) noexcept -> Result {
    constexpr auto costs = std::array<Result, 5>{53, 73, 113, 173, 229};
    return costs.at(std::to_underlying(spell));
}

struct Battle {
    Result player_hp;
    Result mana;
    Result boss_hp;
    Result boss_damage;
    Result shield;
    Result poison;
    Result recharge;

    constexpr auto apply_effects() noexcept -> void {
        if (poison > 0) { boss_hp -= 3; }
        if (recharge > 0) { mana += 101; }
        shield   = std::max(Result{0}, shield - 1);
        poison   = std::max(Result{0}, poison - 1);
        recharge = std::max(Result{0}, recharge - 1);
    }

    [[nodiscard]] constexpr auto can_cast(const Spell spell) const noexcept -> bool {
        if (cost(spell) > mana) { return false; }
        switch (spell) {
        case Spell::shield:   return shield == 0;
        case Spell::poison:   return poison == 0;
        case Spell::recharge: return recharge == 0;
        default:              return true;
        }
    }

    constexpr auto cast(const Spell spell) noexcept -> void {
        mana -= cost(spell);
        switch (spell) {
        case Spell::missile: boss_hp -= 4; break;
        case Spell::drain:
            boss_hp   -= 2;
            player_hp += 2;
            break;
        case Spell::shield:   shield = 6; break;
        case Spell::poison:   poison = 6; break;
        case Spell::recharge: recharge = 5; break;
        }
    }
};

// Least mana spent to win from the start of a player turn, `best` pruning the search
// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto least_mana(
    Battle       battle,
    const bool   hard,
    const Result spent,
    Result&      best
) -> Result {
    if (hard) { --battle.player_hp; }
    if (battle.player_hp <= 0) { return unreachable; }
    battle.apply_effects();
    if (battle.boss_hp <= 0) { return best = std::min(best, spent); }
    std::ranges::for_each(
        spells | std::views::filter([&](const Spell spell) {
            return battle.can_cast(spell) and spent + cost(spell) < best;
        }),
        [&](const Spell spell) {
            auto next = battle;
            next.cast(spell);
            const auto total = spent + cost(spell);
            next.apply_effects();
            if (next.boss_hp <= 0) {
                best = std::min(best, total);
                return;
            }
            next.player_hp -= std::max(Result{1}, next.boss_damage - (next.shield > 0 ? 7 : 0));
            if (next.player_hp > 0) { std::ignore = least_mana(next, hard, total, best); }
        }
    );
    return best;
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto least_mana(
    const Result boss_hp,
    const Result boss_damage,
    const Result player_hp,
    const Result mana,
    const bool   hard
) -> Result {
    auto best = unreachable;
    return least_mana(
        Battle{
            .player_hp   = player_hp,
            .mana        = mana,
            .boss_hp     = boss_hp,
            .boss_damage = boss_damage,
            .shield      = 0,
            .poison      = 0,
            .recharge    = 0,
        },
        hard,
        0,
        best
    );
}

[[nodiscard]] constexpr auto parse_and_solve(
    const std::string_view input,
    const bool             hard
) -> Result {
    const auto stats = lines(input)
                     | std::views::transform([](const std::string_view line) {
                           return parse_integer<Result>(
                               line.substr(line.find(": ") + std::string_view{": "}.size())
                           );
                       })
                     | std::ranges::to<std::vector>();
    return least_mana(stats.at(0), stats.at(1), 50, 500, hard);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return parse_and_solve(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return parse_and_solve(input, true);
}

namespace tests {
// Player with 10 hit points and 250 mana against a boss dealing 8 damage
inline constexpr auto boss_hp_1       = Result{13};
inline constexpr auto expected_mana_1 = Result{226};
inline constexpr auto boss_hp_2       = Result{14};
inline constexpr auto expected_mana_2 = Result{641};

inline constexpr auto puzzle_expected_p1 = Result{900};
inline constexpr auto puzzle_expected_p2 = Result{1216};
} // namespace tests

} // namespace aoc::y2015::day22
