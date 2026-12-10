#pragma once
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2021/inputs/day12.hpp>

#include <algorithm>
#include <functional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2021::day12 {

struct Caves {
    std::vector<std::string_view>   names;
    std::vector<std::vector<usize>> links;
};

[[nodiscard]] constexpr auto parse_caves(const std::string_view input) -> Caves {
    auto       caves = Caves{.names = {"start", "end"}, .links = {}};
    const auto id    = [&](const std::string_view name) {
        if (std::ranges::find(caves.names, name) == caves.names.end()) {
            caves.names.push_back(name);
        }
        return index_of(caves.names, name);
    };
    const auto edges = lines(input)
                     | std::views::transform([&](const std::string_view line) {
                           const auto dash = line.find('-');
                           return std::pair{id(line.substr(0, dash)), id(line.substr(dash + 1))};
                       })
                     | std::ranges::to<std::vector>();
    caves.links.resize(caves.names.size());
    std::ranges::for_each(edges, [&](const auto edge) {
        caves.links.at(edge.first).push_back(edge.second);
        caves.links.at(edge.second).push_back(edge.first);
    });
    return caves;
}

inline constexpr auto start = usize{0};
inline constexpr auto end   = usize{1};

// NOLINTBEGIN(misc-no-recursion, readability-suspicious-call-argument)
// Memoised on (cave, visited small caves, revisit still allowed)
[[nodiscard]] constexpr auto count_paths(
    const std::string_view input,
    const bool             allow_revisit
) -> Result {
    const auto caves = parse_caves(input);
    const auto count = caves.names.size();
    auto       memo  = std::vector<Result>(count << (count + 1), -1);
    const auto paths = [&](this const auto& self,
                           const usize      cave,
                           const usize      visited,
                           const bool       revisit) -> Result {
        if (cave == end) { return 1; }
        auto& cached = memo.at((((visited << 1U) | static_cast<usize>(revisit)) * count) + cave);
        if (cached < 0) {
            cached = std::ranges::fold_left(
                caves.links.at(cave) | std::views::filter([](const usize next) {
                    return next != start;
                }) | std::views::transform([&](const usize next) -> Result {
                    const auto bit   = usize{1} << next;
                    const auto small = caves.names.at(next).front() >= 'a';
                    if (not small) { return self(next, visited, revisit); }
                    if ((visited & bit) == 0) { return self(next, visited | bit, revisit); }
                    return revisit ? self(next, visited, false) : 0;
                }),
                Result{0},
                std::plus{}
            );
        }
        return cached;
    };
    return paths(start, 0, allow_revisit);
}

// NOLINTEND(misc-no-recursion, readability-suspicious-call-argument)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_paths(input, false);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_paths(input, true);
}

namespace tests {
inline constexpr auto input              = R"(fs-end
he-DX
fs-he
start-DX
pj-DX
end-zg
zg-sl
zg-pj
pj-he
RW-he
fs-DX
pj-RW
zg-RW
start-pj
he-WI
zg-he
pj-fs
start-RW
)";
inline constexpr auto expected_result_p1 = Result{226};
inline constexpr auto expected_result_p2 = Result{3509};

inline constexpr auto puzzle_expected_p1 = Result{4413};
inline constexpr auto puzzle_expected_p2 = Result{118803};
} // namespace tests

} // namespace aoc::y2021::day12
