#pragma once
#include <aoc/text.hpp>
#include <aoc2025/inputs/day11.hpp>

#include <algorithm>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2025::day11 {

struct Reactor {
    std::vector<std::string_view>   names; // sorted
    std::vector<std::vector<usize>> outputs;

    [[nodiscard]] constexpr auto id(const std::string_view name) const -> std::optional<usize> {
        const auto it = std::ranges::lower_bound(names, name);
        if (it == names.end() or *it != name) { return std::nullopt; }
        return static_cast<usize>(it - names.begin());
    }
};

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Reactor {
    const auto devices = lines(input) | std::ranges::to<std::vector>();
    auto       names   = devices
               | std::views::transform([](const std::string_view line) { return split(line, ' '); })
               | std::views::join
               | std::views::transform([](const std::string_view name) {
                     return name.ends_with(':') ? name.substr(0, name.size() - 1) : name;
                 })
               | std::ranges::to<std::vector>();
    std::ranges::sort(names);
    const auto duplicates = std::ranges::unique(names);
    names.erase(duplicates.begin(), duplicates.end());

    auto reactor
        = Reactor{.names = names, .outputs = std::vector<std::vector<usize>>(names.size())};
    std::ranges::for_each(devices, [&](const std::string_view line) {
        const auto colon = line.find(':');
        reactor.outputs.at(*reactor.id(line.substr(0, colon)))
            = split(line.substr(colon + 1), ' ')
            | std::views::transform([&](const std::string_view name) { return *reactor.id(name); })
            | std::ranges::to<std::vector>();
    });
    return reactor;
}

struct Route {
    std::string_view from;
    std::string_view to;
};

// Memoized depth-first search
// NOLINTBEGIN(misc-no-recursion)
[[nodiscard]] constexpr auto count_paths(
    const Reactor& reactor,
    const Route&   route
) -> Result {
    const auto source = reactor.id(route.from);
    const auto target = reactor.id(route.to);
    if (not source or not target) { return 0; }

    auto memo = std::vector<std::optional<Result>>(reactor.names.size());
    return [&](this const auto& paths, const usize device) -> Result {
        if (device == *target) { return 1; }
        auto& known = memo.at(device);
        if (not known) {
            known = std::ranges::fold_left(
                reactor.outputs.at(device),
                Result{0},
                [&](const Result total, const usize next) { return total + paths(next); }
            );
        }
        return *known;
    }(*source);
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_paths(parse_input(input), {.from = "you", .to = "out"});
}

// The graph is acyclic, so "dac" and "fft" are visited in one order only
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto reactor = parse_input(input);
    const auto through = [&](const std::string_view first, const std::string_view second) {
        return count_paths(reactor, {.from = "svr", .to = first})
             * count_paths(reactor, {.from = first, .to = second})
             * count_paths(reactor, {.from = second, .to = "out"});
    };
    return through("dac", "fft") + through("fft", "dac");
}

namespace tests {
inline constexpr auto input_p1           = R"(aaa: you hhh
you: bbb ccc
bbb: ddd eee
ccc: ddd eee fff
ddd: ggg
eee: out
fff: out
ggg: out
hhh: ccc fff iii
iii: out
)";
inline constexpr auto input_p2           = R"(svr: aaa bbb
aaa: fft
fft: ccc
bbb: tty
tty: ccc
ccc: ddd eee
ddd: hub
hub: fff
eee: dac
dac: fff
fff: ggg hhh
ggg: out
hhh: out
)";
inline constexpr auto expected_result_p1 = Result{5};
inline constexpr auto expected_result_p2 = Result{2};

inline constexpr auto puzzle_expected_p1 = Result{413};
inline constexpr auto puzzle_expected_p2 = Result{525518050323600};
} // namespace tests

} // namespace aoc::y2025::day11
