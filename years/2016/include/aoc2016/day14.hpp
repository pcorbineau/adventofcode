#pragma once
#include <aoc/core.hpp>
#include <aoc/md5_digest.hpp>
#include <aoc/parallel_map.hpp>
#include <aoc2016/inputs/day14.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <iterator>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2016::day14 {

inline constexpr auto keys_needed = isize{64};
inline constexpr auto window      = usize{1000};
inline constexpr auto batch_size  = usize{2048};

// What matters in a hash: its first tripled digit and the set of quintupled ones
struct Runs {
    std::optional<usize> triple;
    u16                  quintuples;
};

[[nodiscard]] constexpr auto runs(
    const std::array<
        char,
        32>& hex
) -> Runs {
    const auto digit
        = [](const char c) { return static_cast<usize>(c <= '9' ? c - '0' : c - 'a' + 10); };
    const auto triples = hex | std::views::slide(3);
    const auto first   = std::ranges::find_if(triples, [](const auto run) {
        return run[0] == run[1] and run[1] == run[2];
    });
    auto       quintuples
        = hex | std::views::slide(5) | std::views::filter([](const auto run) {
              return std::ranges::all_of(run, [&](const char c) { return c == run[0]; });
          });
    return {
        .triple = first == triples.end() ? std::nullopt : std::optional{digit((*first)[0])},
        .quintuples
        = std::ranges::fold_left(quintuples, u16{0}, [&](const u16 set, const auto run) {
              return static_cast<u16>(set | (1U << digit(run[0])));
          }),
    };
}

[[nodiscard]] constexpr auto stretched_hash(
    const std::string_view salt,
    const usize            index,
    const i64              stretch
)
    -> std::array<
        char,
        32> {
    auto key = std::string(salt.size() + 20, '\0');
    std::ranges::copy(salt, key.begin());
    const auto end = std::to_chars(key.data() + salt.size(), key.data() + key.size(), index).ptr;
    auto       hex = to_hex(md5({key.data(), end}));
    std::ranges::for_each(std::views::iota(i64{0}, stretch), [&](i64) {
        hex = to_hex(md5({hex.data(), hex.size()}));
    });
    return hex;
}

[[nodiscard]] constexpr auto is_key(
    const std::vector<Runs>& hashes,
    const usize              index
) -> bool {
    const auto triple = hashes.at(index).triple;
    return triple.has_value()
       and std::ranges::any_of(
               hashes | std::views::drop(index + 1) | std::views::take(window),
               [&](const Runs& next) { return ((next.quintuples >> *triple) & 1U) != 0; }
       );
}

// Index producing the 64th key, hashing each index `stretch` extra times
[[nodiscard]] constexpr auto last_key_index(
    const std::string_view salt,
    const i64              stretch
) -> Result {
    auto  hashes  = std::vector<Runs>{};
    auto  keys    = std::vector<usize>{};
    // Indices below `checked` had their whole window known
    usize checked = 0;
    repeat_until([&] {
        const auto start = hashes.size();
        std::ranges::copy(
            parallel_map(
                batch_size,
                [&](const usize offset) {
                    return runs(stretched_hash(salt, start + offset, stretch));
                }
            ),
            std::back_inserter(hashes)
        );
        std::ranges::copy(
            std::views::iota(checked, hashes.size() - window)
                | std::views::filter([&](const usize index) { return is_key(hashes, index); })
                | std::views::take(keys_needed - std::ssize(keys)),
            std::back_inserter(keys)
        );
        checked = hashes.size() - window;
        return std::ssize(keys) == keys_needed;
    });
    return static_cast<Result>(keys.back());
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return last_key_index(strip(input), 0);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return last_key_index(strip(input), 2016);
}

namespace tests {
inline constexpr auto input              = "abc";
inline constexpr auto expected_result_p1 = Result{22728};
inline constexpr auto expected_result_p2 = Result{22551};

inline constexpr auto puzzle_expected_p1 = Result{18626};
inline constexpr auto puzzle_expected_p2 = Result{20092};
} // namespace tests

} // namespace aoc::y2016::day14
