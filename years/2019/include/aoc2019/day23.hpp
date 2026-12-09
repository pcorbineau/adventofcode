#pragma once
#include <aoc/core.hpp>
#include <aoc2019/inputs/day23.hpp>
#include <aoc2019/intcode.hpp>

#include <algorithm>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2019::day23 {

inline constexpr auto computers = usize{50};
inline constexpr auto nat       = i64{255};

// First Y sent to the NAT, or with `restart` the first Y the NAT sends twice in a row
[[nodiscard]] constexpr auto network(
    const std::string_view input,
    const bool             restart
) -> Result {
    const auto program = parse_program(input);
    auto       nodes   = std::views::iota(usize{0}, computers)
               | std::views::transform([&](const usize address) {
                     auto node = Intcode{program};
                     node.push(static_cast<i64>(address));
                     return node;
                 })
               | std::ranges::to<std::vector>();
    auto queues  = std::vector<std::vector<i64>>(computers);
    auto outputs = std::vector<std::vector<i64>>(computers);
    auto packet  = std::optional<std::pair<i64, i64>>{}; // held by the NAT
    auto last_y  = std::optional<i64>{};
    auto result  = std::optional<Result>{};
    repeat_until([&] {
        auto idle = true;
        std::ranges::for_each(std::views::iota(usize{0}, computers), [&](const usize address) {
            auto& node  = nodes.at(address);
            auto& queue = queues.at(address);
            if (queue.empty()) {
                node.push(-1);
            } else {
                idle = false;
                std::ranges::for_each(queue, [&](const i64 value) { node.push(value); });
                queue.clear();
            }
            repeat_until([&] {
                if (node.run() != Intcode::State::output) { return true; }
                auto& sent = outputs.at(address);
                sent.push_back(node.output());
                if (sent.size() < 3) { return false; }
                idle = false;
                if (sent.front() == nat) {
                    if (not restart and not result) { result = sent.back(); }
                    packet = std::pair{sent.at(1), sent.back()};
                } else {
                    auto& target = queues.at(static_cast<usize>(sent.front()));
                    target.insert(target.end(), sent.begin() + 1, sent.end());
                }
                sent.clear();
                return false;
            });
        });
        if (restart and idle and packet) {
            if (last_y == packet->second) { result = packet->second; }
            last_y         = packet->second;
            queues.front() = {packet->first, packet->second};
        }
        return result.has_value();
    });
    return result.value_or(0);
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return network(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return network(input, true);
}

namespace tests {
// Every computer sends X=1, Y=2 to the NAT then halts
inline constexpr auto input              = "3,100,104,255,104,1,104,2,99";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{17541};
inline constexpr auto puzzle_expected_p2 = Result{12415};
} // namespace tests

} // namespace aoc::y2019::day23
