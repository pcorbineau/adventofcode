#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2023/inputs/day20.hpp>

#include <algorithm>
#include <numeric>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2023::day20 {

struct Module {
    char               type; // '%', '&', or 'b' for the broadcaster and untyped outputs
    std::vector<usize> outputs;
    std::vector<usize> inputs;
};

struct Pulse {
    usize from;
    usize to;
    bool  high;
};

struct Machine {
    std::vector<std::string_view> names; // Sorted
    std::vector<Module>           modules;
    // A conjunction remembers the last pulse of each input: that is the last
    // pulse the input sent, since a module sends the same pulse to all outputs
    std::vector<u8>               last_sent;
    std::vector<u8>               on;

    [[nodiscard]] constexpr auto index(const std::string_view name) const -> usize {
        return index_of(names, name);
    }

    // Presses the button, calling `observe` on each pulse
    constexpr auto press(const auto& observe) -> void {
        auto queue = std::vector{Pulse{.from = 0, .to = index("broadcaster"), .high = false}};
        auto head  = usize{0};
        repeat_until([&] {
            const auto pulse = queue.at(head++);
            observe(pulse);
            const auto& module = modules.at(pulse.to);
            auto        high   = pulse.high;
            if (module.type == '%') {
                if (pulse.high) { return head == queue.size(); }
                high = (on.at(pulse.to) ^= 1U) != 0;
            } else if (module.type == '&') {
                high = not std::ranges::all_of(module.inputs, [&](const usize input) {
                    return last_sent.at(input) != 0;
                });
            }
            last_sent.at(pulse.to) = high ? 1 : 0;
            std::ranges::for_each(module.outputs, [&](const usize output) {
                queue.push_back({.from = pulse.to, .to = output, .high = high});
            });
            return head == queue.size();
        });
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Machine {
    const auto definitions = lines(input) | std::ranges::to<std::vector>();
    const auto name_of     = [](const std::string_view line) {
        const auto name = line.substr(0, line.find(' '));
        return name.front() == '%' or name.front() == '&' ? name.substr(1) : name;
    };
    const auto outputs_of = [](const std::string_view line) {
        return split(line.substr(line.find('>') + 2), ',')
             | std::views::transform([](const std::string_view name) { return strip(name); });
    };
    auto names = definitions
               | std::views::transform([&](const std::string_view line) {
                     auto line_names = outputs_of(line) | std::ranges::to<std::vector>();
                     line_names.push_back(name_of(line));
                     return line_names;
                 })
               | std::views::join
               | std::ranges::to<std::vector>();
    std::ranges::sort(names);
    const auto [first, last] = std::ranges::unique(names);
    names.erase(first, last);

    auto machine = Machine{
        .names = names,
        .modules
        = std::vector<Module>(names.size(), Module{.type = 'b', .outputs = {}, .inputs = {}}),
        .last_sent = std::vector<u8>(names.size(), 0),
        .on        = std::vector<u8>(names.size(), 0),
    };
    std::ranges::for_each(definitions, [&](const std::string_view line) {
        const auto from   = machine.index(name_of(line));
        auto&      module = machine.modules.at(from);
        module.type       = line.front() == '%' or line.front() == '&' ? line.front() : 'b';
        std::ranges::for_each(outputs_of(line), [&](const std::string_view output) {
            const auto to = machine.index(output);
            module.outputs.push_back(to);
            machine.modules.at(to).inputs.push_back(from);
        });
    });
    return machine;
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    auto machine = parse_input(input);
    auto low     = Result{0};
    auto high    = Result{0};
    std::ranges::for_each(std::views::iota(0, 1000), [&](const int) {
        machine.press([&](const Pulse& pulse) { ++(pulse.high ? high : low); });
    });
    return low * high;
}

// rx is fed by one conjunction whose inputs each send a high pulse periodically
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    auto        machine = parse_input(input);
    const auto  hub     = machine.modules.at(machine.index("rx")).inputs.front();
    const auto& sources = machine.modules.at(hub).inputs;
    auto        periods = std::vector<Result>(sources.size(), 0);
    auto        presses = Result{0};
    repeat_until([&] {
        ++presses;
        machine.press([&](const Pulse& pulse) {
            if (pulse.high and pulse.to == hub) {
                auto& period = periods.at(index_of(sources, pulse.from));
                if (period == 0) { period = presses; }
            }
        });
        return std::ranges::none_of(periods, [](const Result period) { return period == 0; });
    });
    return std::ranges::fold_left(periods, Result{1}, [](const Result lhs, const Result rhs) {
        return std::lcm(lhs, rhs);
    });
}

namespace tests {
inline constexpr auto input                          = R"(broadcaster -> a, b, c
%a -> b
%b -> c
%c -> inv
&inv -> a
)";
inline constexpr auto input_interesting              = R"(broadcaster -> a
%a -> inv, con
&inv -> b
%b -> con
&con -> output
)";
inline constexpr auto expected_result_p1             = Result{32000000};
inline constexpr auto expected_result_p1_interesting = Result{11687500};

inline constexpr auto puzzle_expected_p1 = Result{814934624};
inline constexpr auto puzzle_expected_p2 = Result{228282646835717};
} // namespace tests

} // namespace aoc::y2023::day20
