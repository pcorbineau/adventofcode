#pragma once
#include <aoc/interval.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2026/inputs/day11.hpp>

#include <algorithm>
#include <limits>
#include <ranges>
#include <string_view>
#include <variant>
#include <vector>

namespace aoc::y2026::day11 {

inline constexpr Result item_number = 2026;

struct Add {
    Result value;

    constexpr auto operator==(const Add&) const -> bool = default;
};
struct Sub {
    Result value;

    constexpr auto operator==(const Sub&) const -> bool = default;
};

template <typename Op>
struct Comparison {
    enum class Type : u8 { Less, Greater } type;
    Result value;
    Op     operation;

    constexpr auto operator==(const Comparison&) const -> bool = default;
};
using Instruction = std::variant<Add, Sub, Comparison<Add>, Comparison<Sub>>;

template <typename Op>
[[nodiscard]] constexpr auto holds(
    const Comparison<Op>& comparison,
    const Result          acc
) -> bool {
    return comparison.type == Comparison<Op>::Type::Less ? acc < comparison.value
                                                         : acc > comparison.value;
}

struct InstructionVisitor {
    Result acc;

    [[nodiscard]] constexpr auto operator()(const Add& add) const -> Result {
        return acc + add.value;
    }
    [[nodiscard]] constexpr auto operator()(const Sub& sub) const -> Result {
        return sub.value - acc;
    }
    template <typename Op>
    [[nodiscard]] constexpr auto operator()(const Comparison<Op>& comparison) const -> Result {
        return holds(comparison, acc) ? (*this)(comparison.operation) : acc;
    }
};

// "acc = acc + N" -> Add{N}, "acc = N - acc" -> Sub{N}
[[nodiscard]] constexpr auto parse_operation(const std::string_view text) -> std::variant<
    Add,
    Sub> {
    constexpr std::string_view add_prefix = "acc = acc + ";
    constexpr std::string_view sub_prefix = "acc = ";
    constexpr std::string_view sub_suffix = " - acc";
    if (text.starts_with(add_prefix)) {
        return Add{parse_integer<Result>(text.substr(add_prefix.size()))};
    }
    const auto size = text.size() - sub_prefix.size() - sub_suffix.size();
    return Sub{parse_integer<Result>(text.substr(sub_prefix.size(), size))};
}

[[nodiscard]] constexpr auto parse_line(const std::string_view line) -> Instruction {
    constexpr std::string_view if_separator = " if acc ";
    const auto                 if_position  = line.find(if_separator);
    const auto                 operation    = parse_operation(line.substr(0, if_position));
    if (if_position == std::string_view::npos) {
        return std::visit([](auto op) -> Instruction { return op; }, operation);
    }

    // condition is "< N" or "> N"
    constexpr auto comparator_size = std::string_view{"< "}.size();
    const auto     condition       = line.substr(if_position + if_separator.size());
    const auto     value           = parse_integer<Result>(condition.substr(comparator_size));
    return std::visit(
        [&](auto op) -> Instruction {
            using Comp      = Comparison<decltype(op)>;
            const auto type = condition.front() == '<' ? Comp::Type::Less : Comp::Type::Greater;
            return Comp{.type = type, .value = value, .operation = op};
        },
        operation
    );
}

[[nodiscard]] constexpr auto part1(const std::string_view input) -> Result {
    return std::ranges::fold_left(
        lines(input) | std::views::transform(parse_line),
        item_number,
        [](const Result acc, const Instruction& instruction) {
            return std::visit(InstructionVisitor{acc}, instruction);
        }
    );
}

// /4: headroom so that shifting an unbounded interval by a value cannot overflow
inline constexpr Result infinity = std::numeric_limits<Result>::max() / 4;

// Accumulator values before the operation that produce `after` once it is applied
[[nodiscard]] constexpr auto invert(
    const Add&      add,
    const Interval& after
) -> Interval {
    return {.first = after.first - add.value, .last = after.last - add.value};
}
[[nodiscard]] constexpr auto invert(
    const Sub&      sub,
    const Interval& after
) -> Interval {
    return {.first = sub.value - after.last, .last = sub.value - after.first};
}

template <typename Op>
[[nodiscard]] constexpr auto holding_values(const Comparison<Op>& comparison) -> Interval {
    return comparison.type == Comparison<Op>::Type::Less
             ? Interval{.first = -infinity, .last = comparison.value - 1}
             : Interval{.first = comparison.value + 1, .last = infinity};
}
template <typename Op>
[[nodiscard]] constexpr auto failing_values(const Comparison<Op>& comparison) -> Interval {
    return comparison.type == Comparison<Op>::Type::Less
             ? Interval{.first = comparison.value, .last = infinity}
             : Interval{.first = -infinity, .last = comparison.value};
}

// Accumulator values that the instruction maps into `after`
struct PredecessorVisitor {
    Interval after;

    template <typename Op>
    [[nodiscard]] constexpr auto operator()(const Op& operation) const -> std::vector<Interval> {
        return {invert(operation, after)};
    }
    template <typename Op>
    [[nodiscard]] constexpr auto operator()(const Comparison<Op>& comparison) const
        -> std::vector<Interval> {
        return {
            invert(comparison.operation, after).intersect(holding_values(comparison)),
            after.intersect(failing_values(comparison)),
        };
    }
};

[[nodiscard]] constexpr auto predecessors(
    const Instruction&           instruction,
    const std::vector<Interval>& candidates
) -> std::vector<Interval> {
    return merged(
        candidates
        | std::views::transform([&](const Interval& after) {
              return std::visit(PredecessorVisitor{after}, instruction);
          })
        | std::views::join
        | std::views::filter([](const Interval& interval) { return not interval.empty(); })
        | std::ranges::to<std::vector>()
    );
}

// Walks the program backwards from the target, tracking the set of accumulator values
// (as sorted disjoint intervals) that end up at the target item number.
[[nodiscard]] constexpr auto part2(const std::string_view input) -> Result {
    const auto instructions
        = lines(input) | std::views::transform(parse_line) | std::ranges::to<std::vector>();
    return sum(
        std::ranges::fold_left(
            instructions | std::views::reverse,
            std::vector{Interval{.first = item_number, .last = item_number}},
            [](const auto& candidates, const Instruction& instruction) {
                return predecessors(instruction, candidates);
            }
        )
        | std::views::transform(&Interval::size)
    );
}

namespace tests {
inline constexpr auto input = R"(acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
)";

inline constexpr auto line_1 = "acc = acc + 48 if acc < 460";
inline constexpr auto line_2 = "acc = 1538 - acc";
inline constexpr auto line_3 = "acc = 2109 - acc if acc > 1055";
inline constexpr auto line_4 = "acc = acc + 513";
inline constexpr auto line_5 = "acc = acc + -8 if acc > 1554";

inline constexpr auto expected_line_1 = Instruction{
    Comparison<Add>{.type = Comparison<Add>::Type::Less, .value = 460, .operation = Add{48}}
};
inline constexpr auto expected_line_2 = Instruction{Sub{1538}};
inline constexpr auto expected_line_3 = Instruction{
    Comparison<Sub>{.type = Comparison<Sub>::Type::Greater, .value = 1055, .operation = Sub{2109}}
};
inline constexpr auto expected_line_4 = Instruction{Add{513}};
inline constexpr auto expected_line_5 = Instruction{
    Comparison<Add>{.type = Comparison<Add>::Type::Greater, .value = 1554, .operation = Add{-8}}
};

inline constexpr auto expected_result_p1 = Result{3545};
inline constexpr auto expected_result_p2 = Result{40};

inline constexpr auto puzzle_expected_p1 = Result{22731085};
inline constexpr auto puzzle_expected_p2 = Result{143417555920076};
} // namespace tests

} // namespace aoc::y2026::day11
