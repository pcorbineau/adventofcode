#pragma once
#include <aoc/text.hpp>
#include <aoc2022/inputs/day21.hpp>

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc::y2022::day21 {

// A monkey yelling `value`, or `left op right`
struct Monkey {
    std::string_view name;
    Result           value{0};
    std::string_view left;
    char             op{};
    std::string_view right;

    constexpr auto operator<=>(const Monkey& other) const noexcept { return name <=> other.name; }

    constexpr auto operator==(const Monkey& other) const noexcept -> bool {
        return name == other.name;
    }
};

// NOLINTBEGIN(misc-no-recursion)
// "root: pppw + sjmn"
inline constexpr auto name_size = std::string_view{"root"}.size();
inline constexpr auto job_start = std::string_view{"root: "}.size();
inline constexpr auto op_at     = std::string_view{"pppw "}.size();
inline constexpr auto right_at  = std::string_view{"pppw + "}.size();

class Troop {
  public:
    constexpr explicit Troop(const std::string_view input)
        : monkeys_(
              lines(input)
              | std::views::transform([](const std::string_view line) {
                    const auto job = line.substr(job_start);
                    if (job.front() >= '0' and job.front() <= '9') {
                        return Monkey{
                            .name  = line.substr(0, name_size),
                            .value = parse_integer<Result>(job),
                            .left  = {},
                            .op    = '\0',
                            .right = {},
                        };
                    }
                    return Monkey{
                        .name  = line.substr(0, name_size),
                        .left  = job.substr(0, name_size),
                        .op    = job.at(op_at),
                        .right = job.substr(right_at, name_size),
                    };
                })
              | std::ranges::to<std::vector>()
          ) {
        std::ranges::sort(monkeys_);
    }

    [[nodiscard]] constexpr auto find(const std::string_view name) const -> const Monkey& {
        return *std::ranges::lower_bound(monkeys_, name, {}, &Monkey::name);
    }

    [[nodiscard]] constexpr auto yell(const std::string_view name) const -> Result {
        const auto& monkey = find(name);
        if (monkey.op == '\0') { return monkey.value; }
        const auto left  = yell(monkey.left);
        const auto right = yell(monkey.right);
        switch (monkey.op) {
        case '+': return left + right;
        case '-': return left - right;
        case '*': return left * right;
        default:  return left / right;
        }
    }

    [[nodiscard]] constexpr auto depends_on_human(const std::string_view name) const -> bool {
        const auto& monkey = find(name);
        return name == "humn"
            or (monkey.op != '\0'
                and (depends_on_human(monkey.left) or depends_on_human(monkey.right)));
    }

    // What the human must yell for `name` to yell `target`
    [[nodiscard]] constexpr auto solve(
        const std::string_view name,
        const Result           target
    ) const -> Result {
        if (name == "humn") { return target; }
        const auto& monkey = find(name);
        if (depends_on_human(monkey.left)) {
            const auto right = yell(monkey.right);
            switch (monkey.op) {
            case '+': return solve(monkey.left, target - right);
            case '-': return solve(monkey.left, target + right);
            case '*': return solve(monkey.left, target / right);
            default:  return solve(monkey.left, target * right);
            }
        }
        const auto left = yell(monkey.left);
        switch (monkey.op) {
        case '+': return solve(monkey.right, target - left);
        case '-': return solve(monkey.right, left - target);
        case '*': return solve(monkey.right, target / left);
        default:  return solve(monkey.right, left / target);
        }
    }

  private:
    std::vector<Monkey> monkeys_;
};
// NOLINTEND(misc-no-recursion)

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return Troop{input}.yell("root");
}

// root checks its two operands are equal
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto  troop = Troop{input};
    const auto& root  = troop.find("root");
    if (troop.depends_on_human(root.left)) {
        return troop.solve(root.left, troop.yell(root.right));
    }
    return troop.solve(root.right, troop.yell(root.left));
}

namespace tests {
inline constexpr auto input              = R"(root: pppw + sjmn
dbpl: 5
cczh: sllz + lgvd
zczc: 2
ptdq: humn - dvpt
dvpt: 3
lfqf: 4
humn: 5
ljgn: 2
sjmn: drzm * dbpl
sllz: 4
pppw: cczh / lfqf
lgvd: ljgn * ptdq
drzm: hmdt - zczc
hmdt: 32
)";
inline constexpr auto expected_result_p1 = Result{152};
inline constexpr auto expected_result_p2 = Result{301};

inline constexpr auto puzzle_expected_p1 = Result{72664227897438};
inline constexpr auto puzzle_expected_p2 = Result{3916491093817};
} // namespace tests

} // namespace aoc::y2022::day21
