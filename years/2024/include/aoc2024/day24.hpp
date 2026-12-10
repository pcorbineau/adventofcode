#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>
#include <aoc2024/inputs/day24.hpp>

#include <algorithm>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2024::day24 {

struct Gate {
    std::string_view lhs;
    std::string_view operation;
    std::string_view rhs;
    std::string_view output;
};

struct Device {
    std::vector<std::string_view> inputs; // "x00: 1"
    std::vector<Gate>             gates;
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Device {
    auto device = Device{};
    std::ranges::for_each(lines(input), [&](const std::string_view line) {
        if (line.contains(':')) {
            device.inputs.push_back(line);
        } else {
            // "x00 AND y00 -> z00"
            const auto words = split(line, ' ') | std::ranges::to<std::vector>();
            device.gates.push_back({
                .lhs       = words.at(0),
                .operation = words.at(1),
                .rhs       = words.at(2),
                .output    = words.at(4),
            });
        }
    });
    return device;
}

// Wire names are 3 alphanumeric characters
[[nodiscard]] constexpr auto wire(const std::string_view name) -> usize {
    return std::ranges::fold_left(name, usize{0}, [](const usize code, const char c) {
        return (code * 36) + static_cast<usize>(c >= 'a' ? c - 'a' + 10 : c - '0');
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto device = parse_input(input);
    auto       values = std::vector<std::optional<bool>>(usize{36} * 36 * 36);
    std::ranges::for_each(device.inputs, [&](const std::string_view line) {
        values.at(wire(line.substr(0, line.find(':')))) = line.back() == '1';
    });
    repeat_until([&] {
        auto pending = device.gates | std::views::filter([&](const Gate& gate) {
                           return not values.at(wire(gate.output)).has_value();
                       });
        std::ranges::for_each(pending, [&](const Gate& gate) {
            const auto lhs = values.at(wire(gate.lhs));
            const auto rhs = values.at(wire(gate.rhs));
            if (not lhs or not rhs) { return; }
            auto& output = values.at(wire(gate.output));
            if (gate.operation == "AND") {
                output = *lhs and *rhs;
            } else if (gate.operation == "OR") {
                output = *lhs or *rhs;
            } else {
                output = *lhs != *rhs;
            }
        });
        return std::ranges::empty(pending);
    });
    auto outputs
        = device.gates
        | std::views::transform(&Gate::output)
        | std::views::filter([](const std::string_view name) { return name.starts_with('z'); })
        | std::ranges::to<std::vector>();
    std::ranges::sort(outputs, std::ranges::greater{});
    return std::ranges::fold_left(
        outputs,
        Result{0},
        [&](const Result number, const std::string_view name) {
            return (number * 2) + Result{*values.at(wire(name))};
        }
    );
}

// The device is a ripple-carry adder: list the outputs breaking its structure
[[nodiscard]] constexpr auto part2(const std::string_view input) -> std::string {
    const auto device   = parse_input(input);
    const auto is_input = [](const std::string_view name) {
        return name.starts_with('x') or name.starts_with('y');
    };
    const auto feeds = [&](const std::string_view name, const std::string_view operation) {
        return std::ranges::any_of(device.gates, [&](const Gate& gate) {
            return gate.operation == operation and (gate.lhs == name or gate.rhs == name);
        });
    };
    const auto last = std::ranges::max(device.gates | std::views::transform(&Gate::output));
    const auto first_bit
        = [](const Gate& gate) { return gate.lhs.ends_with("00") and gate.rhs.ends_with("00"); };
    auto wrong
        = device.gates
        | std::views::filter([&](const Gate& gate) {
              const auto& out = gate.output;
              if (out.starts_with('z') and out != last and gate.operation != "XOR") { return true; }
              if (gate.operation == "XOR" and not is_input(gate.lhs) and not out.starts_with('z')) {
                  return true;
              }
              if (first_bit(gate)) { return false; }
              if (gate.operation == "XOR" and is_input(gate.lhs) and not feeds(out, "XOR")) {
                  return true;
              }
              return gate.operation == "AND" and not feeds(out, "OR");
          })
        | std::views::transform(&Gate::output)
        | std::ranges::to<std::vector>();
    std::ranges::sort(wrong);
    return wrong | std::views::join_with(',') | std::ranges::to<std::string>();
}

namespace tests {
inline constexpr auto input_1              = R"(x00: 1
x01: 1
x02: 1
y00: 0
y01: 1
y02: 0

x00 AND y00 -> z00
x01 XOR y01 -> z01
x02 OR y02 -> z02
)";
inline constexpr auto input_2              = R"(x00: 1
x01: 0
x02: 1
x03: 1
x04: 0
y00: 1
y01: 1
y02: 1
y03: 1
y04: 1

ntg XOR fgs -> mjb
y02 OR x01 -> tnw
kwq OR kpj -> z05
x00 OR x03 -> fst
tgd XOR rvg -> z01
vdt OR tnw -> bfw
bfw AND frj -> z10
ffh OR nrd -> bqk
y00 AND y03 -> djm
y03 OR y00 -> psh
bqk OR frj -> z08
tnw OR fst -> frj
gnj AND tgd -> z11
bfw XOR mjb -> z00
x03 OR x00 -> vdt
gnj AND wpb -> z02
x04 AND y00 -> kjc
djm OR pbm -> qhw
nrd AND vdt -> hwm
kjc AND fst -> rvg
y04 OR y02 -> fgs
y01 AND x02 -> pbm
ntg OR kjc -> kwq
psh XOR fgs -> tgd
qhw XOR tgd -> z09
pbm OR djm -> kpj
x03 XOR y03 -> ffh
x00 XOR y04 -> ntg
bfw OR bqk -> z06
nrd XOR fgs -> wpb
frj XOR qhw -> z04
bqk OR frj -> z07
y03 OR x01 -> nrd
hwm AND bqk -> z03
tgd XOR rvg -> z12
tnw OR pbm -> gnj
)";
inline constexpr auto expected_result_p1_1 = Result{4};
inline constexpr auto expected_result_p1_2 = Result{2024};

inline constexpr auto puzzle_expected_p1 = Result{49574189473968};
inline constexpr auto puzzle_expected_p2 = std::string_view{"ckb,kbs,ksv,nbd,tqq,z06,z20,z39"};
} // namespace tests

} // namespace aoc::y2024::day24
