#pragma once
#include <aoc/core.hpp>
#include <aoc2016/inputs/day07.hpp>

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace aoc::y2016::day07 {

struct Address {
    std::vector<std::string_view> supernets;
    std::vector<std::string_view> hypernets;
};

[[nodiscard]] constexpr auto parse_address(const std::string_view line) -> Address {
    auto address = Address{};
    std::ranges::for_each(
        line | std::views::split('[') | to_string_view | std::views::enumerate,
        [&](const auto& indexed) {
            const auto [index, part] = indexed;
            const auto close         = part.find(']');
            if (index == 0 or close == std::string_view::npos) {
                address.supernets.push_back(part);
                return;
            }
            address.hypernets.push_back(part.substr(0, close));
            address.supernets.push_back(part.substr(close + 1));
        }
    );
    return address;
}

[[nodiscard]] constexpr auto has_abba(const std::string_view part) -> bool {
    return std::ranges::any_of(part | std::views::slide(4), [](const auto window) {
        return window[0] == window[3] and window[1] == window[2] and window[0] != window[1];
    });
}

[[nodiscard]] constexpr auto supports_tls(const Address& address) -> bool {
    return std::ranges::any_of(address.supernets, has_abba)
       and std::ranges::none_of(address.hypernets, has_abba);
}

[[nodiscard]] constexpr auto supports_ssl(const Address& address) -> bool {
    return std::ranges::any_of(address.supernets, [&](const std::string_view supernet) {
        return std::ranges::any_of(supernet | std::views::slide(3), [&](const auto aba) {
            const auto bab = std::string{aba[1], aba[0], aba[1]};
            return aba[0] == aba[2]
               and aba[0] != aba[1]
               and std::ranges::any_of(address.hypernets, [&](const std::string_view hypernet) {
                       return hypernet.contains(bab);
                   });
        });
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::count_if(lines(input) | std::views::transform(parse_address), supports_tls);
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return std::ranges::count_if(lines(input) | std::views::transform(parse_address), supports_ssl);
}

namespace tests {
inline constexpr auto input_p1           = R"(abba[mnop]qrst
abcd[bddb]xyyx
aaaa[qwer]tyui
ioxxoj[asdfgh]zxcvbn
)";
inline constexpr auto input_p2           = R"(aba[bab]xyz
xyx[xyx]xyx
aaa[kek]eke
zazbz[bzb]cdb
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto expected_result_p2 = Result{3};

inline constexpr auto puzzle_expected_p1 = Result{115};
inline constexpr auto puzzle_expected_p2 = Result{231};
} // namespace tests

} // namespace aoc::y2016::day07
