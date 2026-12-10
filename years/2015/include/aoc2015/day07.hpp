#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2015/inputs/day07.hpp>

#include <algorithm>
#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2015::day07 {

// Wire names have at most 2 lowercase letters
inline constexpr usize wire_count = usize{27} * 27;

[[nodiscard]] constexpr auto wire_index(const std::string_view name) noexcept -> usize {
    return std::ranges::fold_left(name, usize{0}, [](const usize index, const char letter) {
        return (index * 27) + static_cast<usize>(letter - 'a' + 1);
    });
}

using Signals = std::array<std::optional<u16>, wire_count>;

// A gate: [lhs] op [rhs] -> output
struct Gate {
    std::string_view lhs;
    std::string_view op;
    std::string_view rhs;
    usize            output;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> std::vector<Gate> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto words  = split(line, ' ') | std::ranges::to<std::vector>();
               const auto output = wire_index(words.back());
               switch (words.size()) {
               case 3: return Gate{.lhs = words.at(0), .op = "", .rhs = "", .output = output};
               case 4:
                   return Gate{.lhs = "", .op = words.at(0), .rhs = words.at(1), .output = output};
               default:
                   return Gate{
                       .lhs    = words.at(0),
                       .op     = words.at(1),
                       .rhs    = words.at(2),
                       .output = output,
                   };
               }
           })
         | std::ranges::to<std::vector>();
}

[[nodiscard]] constexpr auto value_of(
    const Signals&         signals,
    const std::string_view operand
) -> std::optional<u16> {
    if (operand.empty()) { return u16{0}; }
    if (operand.front() >= 'a') { return signals.at(wire_index(operand)); }
    return parse_integer<u16>(operand);
}

[[nodiscard]] constexpr auto evaluate(
    const std::string_view op,
    const u16              lhs,
    const u16              rhs
) noexcept -> u16 {
    if (op == "AND") { return lhs & rhs; }
    if (op == "OR") { return lhs | rhs; }
    if (op == "LSHIFT") { return static_cast<u16>(lhs << rhs); }
    if (op == "RSHIFT") { return static_cast<u16>(lhs >> rhs); }
    if (op == "NOT") { return static_cast<u16>(~rhs); }
    return lhs;
}

// Signal on the wire of index `wire`, starting from the already known `signals`
[[nodiscard]] constexpr auto signal(
    const std::string_view input,
    const usize            wire,
    Signals                signals = {}
) -> Result {
    const auto gates = parse_input(input);
    const auto known = [&] { return signals.at(wire).has_value(); };
    repeat_until([&] {
        std::ranges::for_each(gates, [&](const Gate& gate) {
            const auto lhs = value_of(signals, gate.lhs);
            const auto rhs = value_of(signals, gate.rhs);
            if (not signals.at(gate.output) and lhs and rhs) {
                signals.at(gate.output) = evaluate(gate.op, *lhs, *rhs);
            }
        });
        return known();
    });
    return signals.at(wire).value_or(0);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return signal(input, wire_index("a"));
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto overridden                = Signals{};
    overridden.at(wire_index("b")) = static_cast<u16>(part1(input));
    return signal(input, wire_index("a"), overridden);
}

namespace tests {
inline constexpr auto input = R"(123 -> x
456 -> y
x AND y -> d
x OR y -> e
x LSHIFT 2 -> f
y RSHIFT 2 -> g
NOT x -> h
NOT y -> i
)";
// clang-format off
inline constexpr auto expected_signals = std::to_array<std::pair<std::string_view, Result>>({
    {"d", 72}, {"e", 507}, {"f", 492}, {"g", 114}, {"h", 65412}, {"i", 65079}, {"x", 123}, {"y", 456},
});
// clang-format on

inline constexpr auto puzzle_expected_p1 = Result{46065};
inline constexpr auto puzzle_expected_p2 = Result{14134};
} // namespace tests

} // namespace aoc::y2015::day07
