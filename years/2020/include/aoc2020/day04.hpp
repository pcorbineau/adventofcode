#pragma once
#include <aoc/text.hpp>
#include <aoc2020/inputs/day04.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>

namespace aoc::y2020::day04 {

// "key:value"
struct Field {
    std::string_view key;
    std::string_view value;
};

[[nodiscard]] constexpr auto fields(const std::string_view passport) {
    return lines(passport)
         | std::views::transform([](const std::string_view line) { return split(line, ' '); })
         | std::views::join
         | std::views::transform([](const std::string_view field) {
               const auto colon = field.find(':');
               return Field{.key = field.substr(0, colon), .value = field.substr(colon + 1)};
           });
}

[[nodiscard]] constexpr auto is_digits(const std::string_view str) -> bool {
    return std::ranges::all_of(str, [](const char c) { return c >= '0' and c <= '9'; });
}

[[nodiscard]] constexpr auto in_range(
    const std::string_view str,
    const i32              low,
    const i32              high
) -> bool {
    const auto value = parse_integer<i32>(str);
    return is_digits(str) and low <= value and value <= high;
}

[[nodiscard]] constexpr auto is_valid_height(const std::string_view value) -> bool {
    const auto number = value.substr(0, value.size() - std::min(value.size(), usize{2}));
    return (value.ends_with("cm") and in_range(number, 150, 193))
        or (value.ends_with("in") and in_range(number, 59, 76));
}

inline constexpr auto eye_colors
    = std::to_array<std::string_view>({"amb", "blu", "brn", "gry", "grn", "hzl", "oth"});

[[nodiscard]] constexpr auto is_valid_field(const Field& field) -> bool {
    const auto& value = field.value;
    if (field.key == "byr") { return value.size() == 4 and in_range(value, 1920, 2002); }
    if (field.key == "iyr") { return value.size() == 4 and in_range(value, 2010, 2020); }
    if (field.key == "eyr") { return value.size() == 4 and in_range(value, 2020, 2030); }
    if (field.key == "hgt") { return is_valid_height(value); }
    if (field.key == "hcl") {
        return value.size() == 7
           and value.front() == '#'
           and std::ranges::all_of(value.substr(1), [](const char c) {
                   return (c >= '0' and c <= '9') or (c >= 'a' and c <= 'f');
               });
    }
    if (field.key == "ecl") { return std::ranges::contains(eye_colors, value); }
    if (field.key == "pid") { return value.size() == 9 and is_digits(value); }
    return false;
}

inline constexpr auto required_fields = 7;

// Passports whose `count_field` fields number all the required ones (cid is optional)
[[nodiscard]] constexpr auto count_valid(
    const std::string_view input,
    auto                   count_field
) -> Result {
    return std::ranges::count_if(paragraphs(input), [&](const std::string_view passport) {
        return std::ranges::count_if(fields(passport), count_field) == required_fields;
    });
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return count_valid(input, [](const Field& field) { return field.key != "cid"; });
}

[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    return count_valid(input, is_valid_field);
}

namespace tests {
inline constexpr auto input              = R"(ecl:gry pid:860033327 eyr:2020 hcl:#fffffd
byr:1937 iyr:2017 cid:147 hgt:183cm

iyr:2013 ecl:amb cid:350 eyr:2023 pid:028048884
hcl:#cfa07d byr:1929

hcl:#ae17e1 iyr:2013
eyr:2024
ecl:brn pid:760753108 byr:1931
hgt:179cm

hcl:#cfa07d eyr:2025 pid:166559648
iyr:2011 ecl:brn hgt:59in
)";
inline constexpr auto expected_result_p1 = Result{2};
inline constexpr auto input_p2           = R"(eyr:1972 cid:100
hcl:#18171d ecl:amb hgt:170 pid:186cm iyr:2018 byr:1926

iyr:2019
hcl:#602927 eyr:1967 hgt:170cm
ecl:grn pid:012533040 byr:1946

hcl:dab227 iyr:2012
ecl:brn hgt:182cm pid:021572410 eyr:2020 byr:1992 cid:277

hgt:59cm ecl:zzz
eyr:2038 hcl:74454a iyr:2023
pid:3556412378 byr:2007

pid:087499704 hgt:74in ecl:grn iyr:2012 eyr:2030 byr:1980
hcl:#623a2f

eyr:2029 ecl:blu cid:129 byr:1989
iyr:2014 pid:896056539 hcl:#a97842 hgt:165cm

hcl:#888785
hgt:164cm byr:2001 iyr:2015 cid:88
pid:545766238 ecl:hzl
eyr:2022

iyr:2010 hgt:158cm hcl:#b6652a ecl:blu byr:1944 eyr:2021 pid:093154719
)";
inline constexpr auto expected_result_p2 = Result{4};

inline constexpr auto puzzle_expected_p1 = Result{228};
inline constexpr auto puzzle_expected_p2 = Result{175};
} // namespace tests

} // namespace aoc::y2020::day04
