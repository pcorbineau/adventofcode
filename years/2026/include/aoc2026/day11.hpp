#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>
#include <aoc2026/inputs/day11.hpp>

#include <algorithm>
#include <limits>
#include <string_view>
#include <variant>
#include <vector>

namespace aoc::y2026::day11 {

inline constexpr auto item_number = 2026;

struct Add {
    Result value;
    auto   operator==(const Add&) const -> bool = default;
};
struct Sub {
    Result value;
    auto   operator==(const Sub&) const -> bool = default;
};

template <typename Op>
struct Comparaison {
    enum class Type : u8 { Less, Greater } type;
    Result value;
    Op     operation;
    auto   operator==(const Comparaison&) const -> bool = default;
};
using Instruction = std::variant<Add, Sub, Comparaison<Add>, Comparaison<Sub>>;

struct InstructionVisitor {
    Result         acc;
    constexpr auto operator()(const Add& add) const -> Result { return acc + add.value; }
    constexpr auto operator()(const Sub& sub) const -> Result { return sub.value - acc; }
    template <typename Op>
    constexpr auto operator()(const Comparaison<Op>& comp) const -> Result {
        if (comp.type == Comparaison<Op>::Type::Less) {
            if (acc < comp.value) { return (*this)(comp.operation); }
        } else {
            if (acc > comp.value) { return (*this)(comp.operation); }
        }
        return acc;
    }
};

template <typename T>
    requires(!std::same_as<
             T,
             Instruction>)
constexpr auto operator==(
    const Instruction& instruction,
    const T&           expected
) -> bool {
    return std::holds_alternative<T>(instruction) && std::get<T>(instruction) == expected;
}

// "acc = acc + N" -> Add{N}, "acc = N - acc" -> Sub{N}
constexpr auto parse_operation(std::string_view text) -> std::variant<
    Add,
    Sub> {
    constexpr std::string_view add_prefix = "acc = acc + ";
    constexpr std::string_view prefix     = "acc = ";
    if (text.starts_with(add_prefix)) {
        return Add{parse_integer<Result>(text.substr(add_prefix.size()))};
    }
    return Sub{parse_integer<Result>(text.substr(prefix.size()))};
}

constexpr auto parse_line(std::string_view line) -> Instruction {
    constexpr std::string_view if_sep    = " if acc ";
    const auto                 if_pos    = line.find(if_sep);
    const auto                 operation = parse_operation(line.substr(0, if_pos));
    if (if_pos == std::string_view::npos) {
        return std::visit([](auto op) -> Instruction { return op; }, operation);
    }

    // condition is "< N" or "> N"
    const auto condition = line.substr(if_pos + if_sep.size());
    const auto value     = parse_integer<Result>(condition.substr(2));
    return std::visit(
        [&](auto op) -> Instruction {
            using Comp      = Comparaison<decltype(op)>;
            const auto type = condition.front() == '<' ? Comp::Type::Less : Comp::Type::Greater;
            return Comp{type, value, op};
        },
        operation
    );
}

constexpr auto run_program(
    std::string_view input,
    Result           initial_acc
) -> Result {
    return std::ranges::fold_left(
        lines(input) | std::views::transform(parse_line),
        initial_acc,
        [](Result acc, const Instruction& instruction) -> Result {
            return std::visit(InstructionVisitor{acc}, instruction);
        }
    );
}

constexpr auto part1(std::string_view input) -> Result { return run_program(input, item_number); }

struct Interval {
    Result first;
    Result last;
    [[nodiscard]] constexpr auto empty() const -> bool { return first > last; }
    [[nodiscard]] constexpr auto size() const -> Result { return last - first + 1; }
    [[nodiscard]] constexpr auto intersect(const Interval& other) const -> Interval {
        return {std::max(first, other.first), std::min(last, other.last)};
    }
};

inline constexpr Result infinity = std::numeric_limits<Result>::max() / 4;

// Accumulator values before the operation that produce `after` once it is applied
constexpr auto invert(const Add& add, const Interval& after) -> Interval {
    return {after.first - add.value, after.last - add.value};
}
constexpr auto invert(const Sub& sub, const Interval& after) -> Interval {
    return {sub.value - after.last, sub.value - after.first};
}

template <typename Op>
constexpr auto values_where_condition_holds(const Comparaison<Op>& comparaison) -> Interval {
    return comparaison.type == Comparaison<Op>::Type::Less
             ? Interval{-infinity, comparaison.value - 1}
             : Interval{comparaison.value + 1, infinity};
}
template <typename Op>
constexpr auto values_where_condition_fails(const Comparaison<Op>& comparaison) -> Interval {
    return comparaison.type == Comparaison<Op>::Type::Less ? Interval{comparaison.value, infinity}
                                                           : Interval{-infinity, comparaison.value};
}

// Appends the accumulator values that the instruction maps into `after`
struct PredecessorVisitor {
    Interval               after;
    std::vector<Interval>& predecessors;

    constexpr void push(const Interval& interval) const {
        if (!interval.empty()) { predecessors.push_back(interval); }
    }
    template <typename Op>
    constexpr void operator()(const Op& operation) const {
        push(invert(operation, after));
    }
    template <typename Op>
    constexpr void operator()(const Comparaison<Op>& comparaison) const {
        push(invert(comparaison.operation, after).intersect(values_where_condition_holds(comparaison)));
        push(after.intersect(values_where_condition_fails(comparaison)));
    }
};

constexpr void merge_overlapping(std::vector<Interval>& intervals) {
    std::ranges::sort(intervals, {}, &Interval::first);
    std::vector<Interval> merged;
    for (const auto& interval : intervals) {
        if (!merged.empty() && interval.first <= merged.back().last + 1) {
            merged.back().last = std::max(merged.back().last, interval.last);
        } else {
            merged.push_back(interval);
        }
    }
    intervals = std::move(merged);
}

// Walks the program backwards from the target, tracking the set of accumulator values
// (as sorted disjoint intervals) that end up at the target item number.
constexpr auto part2(std::string_view input) -> Result {
    const auto instructions = lines(input) | std::views::transform(parse_line)
                            | std::ranges::to<std::vector>();

    std::vector<Interval> candidates{
        Interval{item_number, item_number}
    };
    std::vector<Interval> predecessors;
    for (const auto& instruction : instructions | std::views::reverse) {
        predecessors.clear();
        for (const auto& after : candidates) {
            std::visit(PredecessorVisitor{after, predecessors}, instruction);
        }
        merge_overlapping(predecessors);
        std::swap(candidates, predecessors);
    }
    return std::ranges::fold_left(candidates | std::views::transform(&Interval::size), Result{0}, std::plus{});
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

inline constexpr auto line_1 = R"(acc = acc + 48 if acc < 460)";
inline constexpr auto line_2 = R"(acc = 1538 - acc)";
inline constexpr auto line_4 = R"(acc = acc + 513)";
inline constexpr auto line_5 = R"(acc = acc + -8 if acc > 1554)";

inline constexpr auto expected_line_1 = Comparaison<Add>{
    .type      = Comparaison<Add>::Type::Less,
    .value     = 460,
    .operation = Add{48},
};
inline constexpr auto expected_line_2 = Sub{1538};
inline constexpr auto expected_line_4 = Add{513};
inline constexpr auto expected_line_5 = Comparaison<Add>{
    .type      = Comparaison<Add>::Type::Greater,
    .value     = 1554,
    .operation = Add{-8},
};

inline constexpr auto expected_result_p1 = Result{3545};
inline constexpr auto expected_result_p2 = Result{40};

// Puzzle answers
inline constexpr auto puzzle_expected_p1 = Result{22731085};
inline constexpr auto puzzle_expected_p2 = Result{143417555920076};
} // namespace tests

} // namespace aoc::y2026::day11
