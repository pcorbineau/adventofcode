#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2019/inputs/day06.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019::day06 {

// (object, the object it orbits), sorted
using Orbits = std::vector<std::pair<std::string_view, std::string_view>>;

[[nodiscard]] constexpr auto parse_input(const std::string_view input) -> Orbits {
    auto orbits = lines(input)
                | std::views::transform([](const std::string_view line) {
                      const auto separator = line.find(')');
                      return std::pair{line.substr(separator + 1), line.substr(0, separator)};
                  })
                | std::ranges::to<std::vector>();
    std::ranges::sort(orbits);
    return orbits;
}

// Objects orbited by `object`, closest first, up to COM
[[nodiscard]] constexpr auto ancestors(
    const Orbits&    orbits,
    std::string_view object
) -> std::vector<std::string_view> {
    auto path = std::vector<std::string_view>{};
    repeat_until([&] {
        const auto it = std::ranges::lower_bound(orbits, object, {}, &Orbits::value_type::first);
        if (it == orbits.end() or it->first != object) { return true; }
        object = it->second;
        path.push_back(object);
        return false;
    });
    return path;
}

// NOLINTBEGIN(misc-no-recursion)
// Number of objects orbited, directly or not, by the object of orbit `index`
[[nodiscard]] constexpr auto depth(
    const Orbits&        orbits,
    const usize          index,
    std::vector<Result>& memo
) -> Result {
    if (memo.at(index) != 0) { return memo.at(index); }
    const auto parent = orbits.at(index).second;
    const auto it     = std::ranges::lower_bound(orbits, parent, {}, &Orbits::value_type::first);
    memo.at(index)    = it == orbits.end() or it->first != parent
                          ? 1
                          : 1 + depth(orbits, static_cast<usize>(it - orbits.begin()), memo);
    return memo.at(index);
}
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    const auto orbits = parse_input(input);
    auto       memo   = std::vector<Result>(orbits.size());
    return sum(
        std::views::iota(usize{0}, orbits.size())
        | std::views::transform([&](const usize index) { return depth(orbits, index, memo); })
    );
}

// Transfers between the objects orbited by YOU and SAN
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto orbits = parse_input(input);
    const auto you    = ancestors(orbits, "YOU");
    const auto san    = ancestors(orbits, "SAN");
    const auto common = std::ranges::find_if(you, [&](const std::string_view object) {
        return std::ranges::contains(san, object);
    });
    return std::ranges::distance(you.begin(), common) + static_cast<Result>(index_of(san, *common));
}

namespace tests {
inline constexpr auto input_p1           = R"(COM)B
B)C
C)D
D)E
E)F
B)G
G)H
D)I
E)J
J)K
K)L
)";
inline constexpr auto input_p2           = R"(COM)B
B)C
C)D
D)E
E)F
B)G
G)H
D)I
E)J
J)K
K)L
K)YOU
I)SAN
)";
inline constexpr auto expected_result_p1 = Result{42};
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{245089};
inline constexpr auto puzzle_expected_p2 = Result{511};
} // namespace tests

} // namespace aoc::y2019::day06
