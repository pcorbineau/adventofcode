#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2018/inputs/day24.hpp>

#include <algorithm>
#include <iterator>
#include <optional>
#include <ranges>
#include <string_view>
#include <tuple>
#include <vector>

namespace aoc::y2018::day24 {

struct Group {
    bool             immune_system; // army
    Result           units;
    Result           hit_points;
    Result           damage;
    std::string_view attack;
    Result           initiative;
    std::string_view weaknesses;
    std::string_view immunities;

    [[nodiscard]] constexpr auto effective_power() const -> Result { return units * damage; }

    [[nodiscard]] constexpr auto damage_to(const Group& defender) const -> Result {
        if (defender.immunities.contains(attack)) { return 0; }
        return effective_power() * (defender.weaknesses.contains(attack) ? 2 : 1);
    }
};

// Text after `prefix` in the parenthesised part of `line`, up to ';' or ')'
[[nodiscard]] constexpr auto traits(
    const std::string_view line,
    const std::string_view prefix
) -> std::string_view {
    const auto start = line.find(prefix);
    if (start == std::string_view::npos) { return {}; }
    const auto rest = line.substr(start + prefix.size());
    return rest.substr(0, rest.find_first_of(";)"));
}

[[nodiscard]] constexpr auto parse_army(
    const std::string_view text,
    const bool             immune_system
) {
    return lines(text)
         | std::views::filter([](const std::string_view line) { return line.contains("units"); })
         | std::views::transform([immune_system](const std::string_view line) {
               const auto values = integers<Result>(line);
               const auto attack = line.substr(line.find("does ") + 5);
               const auto type   = attack.substr(attack.find(' ') + 1);
               return Group{
                   .immune_system = immune_system,
                   .units         = values.at(0),
                   .hit_points    = values.at(1),
                   .damage        = values.at(2),
                   .attack        = type.substr(0, type.find(' ')),
                   .initiative    = values.at(3),
                   .weaknesses    = traits(line, "weak to "),
                   .immunities    = traits(line, "immune to "),
               };
           });
}

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Group> {
    const auto infection = input.find("Infection:");
    auto groups = parse_army(input.substr(0, infection), true) | std::ranges::to<std::vector>();
    std::ranges::copy(parse_army(input.substr(infection), false), std::back_inserter(groups));
    return groups;
}

// Groups left once the fight ends, nothing on a stalemate
[[nodiscard]] constexpr auto fight(std::vector<Group> groups) -> std::optional<std::vector<Group>> {
    auto stalemate = false;
    repeat_until([&] {
        std::ranges::sort(groups, std::ranges::greater{}, [](const Group& group) {
            return std::tuple{group.effective_power(), group.initiative};
        });
        // Target of each group, by index
        auto targets = std::vector<std::optional<usize>>(groups.size());
        auto taken   = std::vector<bool>(groups.size());
        std::ranges::for_each(std::views::iota(usize{0}, groups.size()), [&](const usize index) {
            const auto& attacker   = groups.at(index);
            auto        candidates = std::views::iota(usize{0}, groups.size())
                            | std::views::filter([&](const usize defender) {
                                  return groups.at(defender).immune_system != attacker.immune_system
                                     and not taken.at(defender)
                                     and attacker.damage_to(groups.at(defender)) > 0;
                              })
                            | std::ranges::to<std::vector>();
            if (candidates.empty()) { return; }
            const auto target = std::ranges::max(candidates, {}, [&](const usize defender) {
                const auto& group = groups.at(defender);
                return std::tuple{
                    attacker.damage_to(group),
                    group.effective_power(),
                    group.initiative
                };
            });
            targets.at(index) = target;
            taken.at(target)  = true;
        });
        auto order = std::views::iota(usize{0}, groups.size()) | std::ranges::to<std::vector>();
        std::ranges::sort(order, std::ranges::greater{}, [&](const usize index) {
            return groups.at(index).initiative;
        });
        const auto killed = sum(
            order | std::views::transform([&](const usize index) {
                const auto& attacker = groups.at(index);
                const auto  target   = targets.at(index);
                if (attacker.units <= 0 or not target.has_value()) { return Result{0}; }
                auto&      defender = groups.at(*target);
                const auto kills
                    = std::min(defender.units, attacker.damage_to(defender) / defender.hit_points);
                defender.units -= kills;
                return kills;
            })
        );
        std::erase_if(groups, [](const Group& group) { return group.units <= 0; });
        stalemate = killed == 0;
        return stalemate or std::ranges::all_of(groups, [&](const Group& group) {
                   return group.immune_system == groups.front().immune_system;
               });
    });
    if (stalemate) { return std::nullopt; }
    return groups;
}

[[nodiscard]] constexpr auto units_left(const std::vector<Group>& groups) -> Result {
    return sum(groups | std::views::transform(&Group::units));
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return units_left(fight(parse_input(input)).value_or(std::vector<Group>{}));
}

// Units left with the smallest boost of the immune system making it win. More boost helps the
// immune system: binary search, after doubling the boost until it wins.
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto groups     = parse_input(input);
    const auto with_boost = [&](const Result boost) {
        auto boosted = groups;
        std::ranges::for_each(boosted, [boost](Group& group) {
            if (group.immune_system) { group.damage += boost; }
        });
        return fight(boosted).value_or(std::vector<Group>{});
    };
    const auto immune_wins = [&](const Result boost) {
        const auto left = with_boost(boost);
        return not left.empty() and left.front().immune_system;
    };
    auto upper = Result{1};
    repeat_until([&] {
        upper *= 2;
        return immune_wins(upper);
    });
    const auto boosts = std::views::iota(Result{1}, upper + 1);
    return units_left(with_boost(*std::ranges::partition_point(boosts, [&](const Result boost) {
        return not immune_wins(boost);
    })));
}

namespace tests {
inline constexpr auto input              = R"(Immune System:
17 units each with 5390 hit points (weak to radiation, bludgeoning) with an attack that does 4507 fire damage at initiative 2
989 units each with 1274 hit points (immune to fire; weak to bludgeoning, slashing) with an attack that does 25 slashing damage at initiative 3

Infection:
801 units each with 4706 hit points (weak to radiation) with an attack that does 116 bludgeoning damage at initiative 1
4485 units each with 2961 hit points (immune to radiation; weak to fire, cold) with an attack that does 12 slashing damage at initiative 4
)";
inline constexpr auto expected_result_p1 = Result{5216};
inline constexpr auto expected_result_p2 = Result{51};

inline constexpr auto puzzle_expected_p1 = Result{25088};
inline constexpr auto puzzle_expected_p2 = Result{2002};
} // namespace tests

} // namespace aoc::y2018::day24
