#pragma once
#include <aoc/iterate.hpp>
#include <aoc/ranges.hpp>
#include <aoc/text.hpp>

#include <array>
#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

// Assembunny interpreter shared by days 12, 23 and 25
namespace aoc::y2016::assembunny {

enum class Op : u8 { cpy, inc, dec, jnz, tgl, out };

struct Operand {
    bool is_register;
    i64  value;

    constexpr auto operator==(const Operand&) const -> bool = default;
};

inline constexpr auto back_two  = Operand{.is_register = false, .value = -2};
inline constexpr auto back_five = Operand{.is_register = false, .value = -5};

struct Instruction {
    Op      op;
    Operand x;
    Operand y;
};

using Registers = std::array<i64, 4>;

[[nodiscard]] constexpr auto parse_operand(const std::string_view word) -> Operand {
    if (word.front() >= 'a' and word.front() <= 'd') {
        return {.is_register = true, .value = word.front() - 'a'};
    }
    return {.is_register = false, .value = parse_integer<i64>(word)};
}

[[nodiscard]] constexpr auto parse_op(const std::string_view word) -> Op {
    constexpr auto names
        = std::to_array<std::string_view>({"cpy", "inc", "dec", "jnz", "tgl", "out"});
    return static_cast<Op>(index_of(names, word));
}

[[nodiscard]] constexpr auto parse_program(const std::string_view input)
    -> std::vector<Instruction> {
    return lines(input)
         | std::views::transform([](const std::string_view line) {
               const auto words = split(line, ' ') | std::ranges::to<std::vector>();
               return Instruction{
                   .op = parse_op(words.at(0)),
                   .x  = parse_operand(words.at(1)),
                   .y  = words.size() > 2 ? parse_operand(words.at(2))
                                          : Operand{.is_register = false, .value = 0},
               };
           })
         | std::ranges::to<std::vector>();
}

struct Machine {
    std::vector<Instruction> program;
    Registers                registers{};
    i64                      pc = 0;

    [[nodiscard]] constexpr auto value(const Operand operand) const -> i64 {
        return operand.is_register ? registers.at(static_cast<usize>(operand.value))
                                   : operand.value;
    }

    [[nodiscard]] constexpr auto reg(const Operand operand) -> i64& {
        return registers.at(static_cast<usize>(operand.value));
    }

    [[nodiscard]] constexpr auto at(const i64 offset) const -> std::optional<Instruction> {
        const auto index = pc + offset;
        if (index < 0 or index >= std::ssize(program)) { return std::nullopt; }
        return program.at(static_cast<usize>(index));
    }

    [[nodiscard]] constexpr auto matches(
        const i64 offset,
        const Op  op
    ) const -> std::optional<Instruction> {
        const auto instruction = at(offset);
        if (instruction.has_value() and instruction->op == op) { return instruction; }
        return std::nullopt;
    }

    // `inc/dec a; inc/dec b; jnz b -2`: runs the whole loop at once
    [[nodiscard]] constexpr auto fused_add() -> bool {
        const auto first  = at(0);
        const auto second = at(1);
        const auto jump   = matches(2, Op::jnz);
        if (not first.has_value() or not second.has_value() or not jump.has_value()) {
            return false;
        }
        const auto counter = [](const Instruction& instruction) {
            return (instruction.op == Op::inc or instruction.op == Op::dec)
               and instruction.x.is_register;
        };
        if (not counter(*first)
            or not counter(*second)
            or jump->x != second->x
            or jump->y != back_two
            or first->x == second->x) {
            return false;
        }
        const auto step       = second->op == Op::inc ? 1 : -1;
        const auto iterations = -value(second->x) * step;
        if (iterations <= 0) { return false; }
        reg(first->x)  += (first->op == Op::inc ? 1 : -1) * iterations;
        reg(second->x)  = 0;
        pc             += 3;
        return true;
    }

    // `cpy x c; inc a; dec c; jnz c -2; dec d; jnz d -5`: a += x * d
    [[nodiscard]] constexpr auto fused_multiply() -> bool {
        const auto copy  = matches(0, Op::cpy);
        const auto inc   = matches(1, Op::inc);
        const auto dec_c = matches(2, Op::dec);
        const auto jnz_c = matches(3, Op::jnz);
        const auto dec_d = matches(4, Op::dec);
        const auto jnz_d = matches(5, Op::jnz);
        if (not copy or not inc or not dec_c or not jnz_c or not dec_d or not jnz_d) {
            return false;
        }
        const auto c = copy->y;
        const auto d = dec_d->x;
        if (not c.is_register
            or not inc->x.is_register
            or dec_c->x != c
            or jnz_c->x != c
            or jnz_d->x != d
            or jnz_c->y != back_two
            or jnz_d->y != back_five
            or inc->x == c
            or inc->x == d
            or c == d
            or copy->x == c
            or copy->x == d
            or value(d) <= 0
            or value(copy->x) <= 0) {
            return false;
        }
        reg(inc->x) += value(copy->x) * value(d);
        reg(c)       = 0;
        reg(d)       = 0;
        pc          += 6;
        return true;
    }

    constexpr auto toggle(const i64 offset) -> void {
        const auto index = pc + offset;
        if (index < 0 or index >= std::ssize(program)) { return; }
        auto& op = program.at(static_cast<usize>(index)).op;
        switch (op) {
        case Op::inc: op = Op::dec; break;
        case Op::dec:
        case Op::tgl:
        case Op::out: op = Op::inc; break;
        case Op::jnz: op = Op::cpy; break;
        case Op::cpy: op = Op::jnz; break;
        }
    }

    // Executes until the program halts or emits a signal (returned)
    constexpr auto run() -> std::optional<i64> {
        auto signal = std::optional<i64>{};
        repeat_until([&] {
            const auto instruction = at(0);
            if (not instruction.has_value()) { return true; }
            if (fused_multiply() or fused_add()) { return false; }
            const auto [op, x, y] = *instruction;
            switch (op) {
            case Op::cpy:
                if (y.is_register) { reg(y) = value(x); }
                break;
            case Op::inc:
                if (x.is_register) { ++reg(x); }
                break;
            case Op::dec:
                if (x.is_register) { --reg(x); }
                break;
            case Op::jnz:
                if (value(x) != 0) { pc += value(y) - 1; }
                break;
            case Op::tgl: toggle(value(x)); break;
            case Op::out: signal = value(x); break;
            }
            ++pc;
            return signal.has_value();
        });
        return signal;
    }
};

} // namespace aoc::y2016::assembunny
