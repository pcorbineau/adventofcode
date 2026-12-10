#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2022/inputs/day19.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day19 {

// Ore, clay, obsidian, geode
using Amounts = std::array<Result, 4>;

struct Blueprint {
    Result                 id;
    std::array<Amounts, 4> costs; // of each robot
};

[[nodiscard]] constexpr auto parse_blueprints(const std::string_view input)
    -> std::vector<Blueprint> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               // "Blueprint 1: Each ore robot costs 4 ore. Each clay robot costs 2 ore.
               // Each obsidian robot costs 3 ore and 14 clay. Each geode robot costs 2 ore and 7
               // obsidian."
               const auto v = integers<Result>(line);
               return Blueprint{
                   .id    = v.at(0),
                   .costs = std::to_array<Amounts>({
                       {v.at(1), 0, 0, 0},
                       {v.at(2), 0, 0, 0},
                       {v.at(3), v.at(4), 0, 0},
                       {v.at(5), 0, v.at(6), 0},
                   }),
               };
           })
         | std::ranges::to<std::vector>();
}

// Geodes if a free obsidian robot came every minute and geode robots only cost obsidian
[[nodiscard]] constexpr auto upper_bound(
    const Blueprint& blueprint,
    const Result     time,
    const Amounts&   robots,
    const Amounts&   stock
) -> Result {
    const auto price = blueprint.costs.at(3).at(2);
    // obsidian, obsidian robots, geodes, geode robots
    const auto end   = std::ranges::fold_left(
        std::views::iota(Result{0}, time),
        Amounts{stock.at(2), robots.at(2), stock.at(3), robots.at(3)},
        [price](const Amounts state, const Result /*minute*/) {
            const auto build = state.at(0) >= price ? Result{1} : Result{0};
            return Amounts{
                state.at(0) - (build * price) + state.at(1),
                state.at(1) + 1,
                state.at(2) + state.at(3),
                state.at(3) + build,
            };
        }
    );
    return end.at(2);
}

// Depth-first on the next robot to build, pruned by an optimistic bound
// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto max_geodes(
    const Blueprint& blueprint,
    const Result     minutes
) -> Result {
    const auto resources = std::views::iota(usize{0}, usize{3});
    // No use producing more of a resource per minute than a robot costs
    auto       useful    = Amounts{};
    std::ranges::for_each(resources, [&](const usize resource) {
        useful.at(resource) = std::ranges::max(
            blueprint.costs
            | std::views::transform([resource](const Amounts& cost) { return cost.at(resource); })
        );
    });
    auto       best   = Result{0};
    const auto search = [&](this const auto& self,
                            const Result     time,
                            const Amounts&   robots,
                            const Amounts&   stock) -> void {
        best = std::max(best, stock.at(3) + (robots.at(3) * time));
        if (upper_bound(blueprint, time, robots, stock) <= best) { return; }
        std::ranges::for_each(
            std::views::iota(usize{0}, usize{4}) | std::views::reverse,
            [&](const usize robot) {
                if (robot < 3 and robots.at(robot) >= useful.at(robot)) { return; }
                const auto& cost        = blueprint.costs.at(robot);
                const auto  unreachable = std::ranges::any_of(resources, [&](const usize resource) {
                    return cost.at(resource) > stock.at(resource) and robots.at(resource) == 0;
                });
                if (unreachable) { return; }
                const auto wait
                    = std::ranges::max(resources | std::views::transform([&](const usize resource) {
                                           const auto missing
                                               = cost.at(resource) - stock.at(resource);
                                           return missing <= 0 ? Result{0}
                                                               : (missing + robots.at(resource) - 1)
                                                                     / robots.at(resource);
                                       }));
                const auto left = time - wait - 1;
                if (left <= 0) { return; }
                auto next_stock  = stock;
                auto next_robots = robots;
                std::ranges::for_each(
                    std::views::iota(usize{0}, usize{4}),
                    [&](const usize resource) {
                        next_stock.at(resource)
                            += (robots.at(resource) * (wait + 1)) - cost.at(resource);
                    }
                );
                ++next_robots.at(robot);
                self(left, next_robots, next_stock);
            }
        );
    };
    search(minutes, Amounts{1, 0, 0, 0}, Amounts{});
    return best;
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return sum(parse_blueprints(input) | std::views::transform([](const Blueprint& blueprint) {
                   return blueprint.id * max_geodes(blueprint, 24);
               }));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return product(
        parse_blueprints(input)
        | std::views::take(3)
        | std::views::transform([](const Blueprint& blueprint) {
              return max_geodes(blueprint, 32);
          })
    );
}

namespace tests {
inline constexpr auto input
    = R"(Blueprint 1: Each ore robot costs 4 ore. Each clay robot costs 2 ore. Each obsidian robot costs 3 ore and 14 clay. Each geode robot costs 2 ore and 7 obsidian.
Blueprint 2: Each ore robot costs 2 ore. Each clay robot costs 3 ore. Each obsidian robot costs 3 ore and 8 clay. Each geode robot costs 3 ore and 12 obsidian.
)";
inline constexpr auto expected_result_p1 = Result{33};
inline constexpr auto expected_result_p2 = Result{3472};

inline constexpr auto puzzle_expected_p1 = Result{1192};
inline constexpr auto puzzle_expected_p2 = Result{14725};
} // namespace tests

} // namespace aoc::y2022::day19
