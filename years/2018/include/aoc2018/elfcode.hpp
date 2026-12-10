#pragma once
#include <aoc/types.hpp>

#include <array>
#include <string_view>

namespace aoc::y2018 {

// Device of days 16, 19 and 21
using Registers = std::array<Result, 6>;

inline constexpr auto opcode_names = std::to_array<std::string_view>({
    "addr",
    "addi",
    "mulr",
    "muli",
    "banr",
    "bani",
    "borr",
    "bori",
    "setr",
    "seti",
    "gtir",
    "gtri",
    "gtrr",
    "eqir",
    "eqri",
    "eqrr",
});

struct Instruction {
    usize  opcode; // index in opcode_names
    Result a;
    Result b;
    Result c;
};

[[nodiscard]] constexpr auto execute(
    const Instruction& instruction,
    Registers          registers
) -> Registers {
    const auto [opcode, a, b, c] = instruction;
    const auto reg  = [&](const Result index) { return registers.at(static_cast<usize>(index)); };
    auto&      out  = registers.at(static_cast<usize>(c));
    const auto bits = [](const Result value) { return static_cast<u64>(value); };
    switch (opcode) {
    case 0:  out = reg(a) + reg(b); break;
    case 1:  out = reg(a) + b; break;
    case 2:  out = reg(a) * reg(b); break;
    case 3:  out = reg(a) * b; break;
    case 4:  out = static_cast<Result>(bits(reg(a)) & bits(reg(b))); break;
    case 5:  out = static_cast<Result>(bits(reg(a)) & bits(b)); break;
    case 6:  out = static_cast<Result>(bits(reg(a)) | bits(reg(b))); break;
    case 7:  out = static_cast<Result>(bits(reg(a)) | bits(b)); break;
    case 8:  out = reg(a); break;
    case 9:  out = a; break;
    case 10: out = a > reg(b) ? 1 : 0; break;
    case 11: out = reg(a) > b ? 1 : 0; break;
    case 12: out = reg(a) > reg(b) ? 1 : 0; break;
    case 13: out = a == reg(b) ? 1 : 0; break;
    case 14: out = reg(a) == b ? 1 : 0; break;
    default: out = reg(a) == reg(b) ? 1 : 0; break;
    }
    return registers;
}

} // namespace aoc::y2018
