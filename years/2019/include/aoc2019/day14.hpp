#pragma once
#include <aoc/text.hpp>
#include <aoc2019/inputs/day14.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2019::day14 {

struct Quantity {
    Result           amount;
    std::string_view chemical;
};

struct Reaction {
    Quantity              output;
    std::vector<Quantity> inputs;
};

[[nodiscard]] constexpr auto parse_quantity(const std::string_view text) -> Quantity {
    const auto quantity = strip(text);
    const auto space    = quantity.find(' ');
    return {.amount = parse_integer<Result>(quantity), .chemical = quantity.substr(space + 1)};
}

// Sorted by output chemical
[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Reaction> {
    auto reactions = lines(input)
                   | std::views::transform([](const std::string_view line) {
                         const auto arrow = line.find("=>");
                         return Reaction{
                             .output = parse_quantity(line.substr(arrow + 2)),
                             .inputs = split(line.substr(0, arrow), ',')
                                     | std::views::transform(parse_quantity)
                                     | std::ranges::to<std::vector>(),
                         };
                     })
                   | std::ranges::to<std::vector>();
    std::ranges::sort(reactions, {}, [](const Reaction& reaction) {
        return reaction.output.chemical;
    });
    return reactions;
}

class Nanofactory {
  public:
    constexpr explicit Nanofactory(const std::string_view input) : reactions_{parse_input(input)} {
        visited_.resize(reactions_.size());
        visit(index("FUEL"));
        std::ranges::reverse(order_);
    }

    [[nodiscard]] constexpr auto ore_for(const Result fuel) const -> Result {
        auto needs              = std::vector<Result>(reactions_.size());
        auto ore                = Result{0};
        needs.at(index("FUEL")) = fuel;
        std::ranges::for_each(order_, [&](const usize chemical) {
            const auto& reaction = reactions_.at(chemical);
            const auto  batches
                = (needs.at(chemical) + reaction.output.amount - 1) / reaction.output.amount;
            std::ranges::for_each(reaction.inputs, [&](const Quantity& input) {
                (input.chemical == "ORE" ? ore : needs.at(index(input.chemical)))
                    += batches * input.amount;
            });
        });
        return ore;
    }

  private:
    [[nodiscard]] constexpr auto index(const std::string_view chemical) const -> usize {
        return static_cast<usize>(
            std::ranges::lower_bound(
                reactions_,
                chemical,
                {},
                [](const Reaction& reaction) { return reaction.output.chemical; }
            )
            - reactions_.begin()
        );
    }

    // Post-order: every chemical after the ones it is made of
    // NOLINTBEGIN(misc-no-recursion)
    constexpr auto visit(const usize chemical) -> void {
        if (visited_.at(chemical)) { return; }
        visited_.at(chemical) = true;
        std::ranges::for_each(reactions_.at(chemical).inputs, [&](const Quantity& input) {
            if (input.chemical != "ORE") { visit(index(input.chemical)); }
        });
        order_.push_back(chemical);
    }
    // NOLINTEND(misc-no-recursion)

    std::vector<Reaction> reactions_;
    std::vector<bool>     visited_;
    std::vector<usize>    order_; // a chemical before the ones it is made of
};

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return Nanofactory{input}.ore_for(1);
}

inline constexpr auto cargo_ore = Result{1'000'000'000'000};

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto factory = Nanofactory{input};
    const auto fuels   = std::views::iota(Result{0}, (2 * cargo_ore / factory.ore_for(1)) + 2);
    return *std::ranges::partition_point(fuels, [&](const Result fuel) {
        return factory.ore_for(fuel) <= cargo_ore;
    }) - 1;
}

namespace tests {
inline constexpr auto input              = R"(157 ORE => 5 NZVS
165 ORE => 6 DCFZ
44 XJWVT, 5 KHKGT, 1 QDVJ, 29 NZVS, 9 GPVTF, 48 HKGWZ => 1 FUEL
12 HKGWZ, 1 GPVTF, 8 PSHF => 9 QDVJ
179 ORE => 7 PSHF
177 ORE => 5 HKGWZ
7 DCFZ, 7 PSHF => 2 XJWVT
165 ORE => 2 GPVTF
3 DCFZ, 7 NZVS, 5 HKGWZ, 10 PSHF => 8 KHKGT
)";
inline constexpr auto expected_result_p1 = Result{13312};
inline constexpr auto expected_result_p2 = Result{82892753};

inline constexpr auto puzzle_expected_p1 = Result{378929};
inline constexpr auto puzzle_expected_p2 = Result{3445249};
} // namespace tests

} // namespace aoc::y2019::day14
