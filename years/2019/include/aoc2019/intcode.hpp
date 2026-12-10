#pragma once
#include <aoc/iterate.hpp>
#include <aoc/text.hpp>

#include <algorithm>
#include <array>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc::y2019 {

// The opcode is the last two decimal digits
inline constexpr auto opcode_modulus = i64{100};

[[nodiscard]] constexpr auto parse_program(const std::string_view input) -> std::vector<i64> {
    return split(strip(input), ',') | to_integer<i64> | std::ranges::to<std::vector>();
}

// Intcode computer: runs until it outputs a value, needs an input or halts
class Intcode {
  public:
    enum class State : u8 { output, input, halted };

    constexpr explicit Intcode(std::vector<i64> program) : memory_{std::move(program)} {}

    [[nodiscard]] constexpr auto at(const i64 address) -> i64& {
        const auto index = static_cast<usize>(address);
        if (index >= memory_.size()) { memory_.resize(index + 1); }
        return memory_.at(index);
    }

    constexpr auto push(const i64 value) -> void { inputs_.push_back(value); }

    constexpr auto push_text(const std::string_view text) -> void {
        std::ranges::for_each(text, [this](const char c) { push(i64{c}); });
    }

    [[nodiscard]] constexpr auto output() const noexcept -> i64 { return output_; }

    constexpr auto run() -> State {
        auto state = State::halted;
        repeat_until([&] { return step(state); });
        return state;
    }

    // Every output until it halts or needs a missing input
    [[nodiscard]] constexpr auto outputs() -> std::vector<i64> {
        auto values = std::vector<i64>{};
        repeat_until([&] {
            if (run() != State::output) { return true; }
            values.push_back(output_);
            return false;
        });
        return values;
    }

  private:
    [[nodiscard]] constexpr auto address(const i64 parameter) -> i64 {
        // Instruction digits: ...CBA DE, opcode DE then the mode of parameter 1, 2, 3
        constexpr auto divisors
            = std::array<i64, 4>{0, opcode_modulus, opcode_modulus * 10, opcode_modulus * 100};
        const auto mode     = (at(ip_) / divisors.at(static_cast<usize>(parameter))) % 10;
        const auto position = ip_ + parameter;
        if (mode == 1) { return position; }
        if (mode == 2) { return relative_base_ + at(position); }
        return at(position);
    }

    [[nodiscard]] constexpr auto param(const i64 parameter) -> i64 {
        return at(address(parameter));
    }

    // Third parameter of a 4-wide instruction
    constexpr auto write(const i64 value) -> void {
        at(address(3))  = value;
        ip_            += 4;
    }

    // True when `state` is set and the run stops
    [[nodiscard]] constexpr auto step(State& state) -> bool {
        switch (at(ip_) % opcode_modulus) {
        case 1: write(param(1) + param(2)); return false;
        case 2: write(param(1) * param(2)); return false;
        case 3:
            if (next_input_ == inputs_.size()) {
                state = State::input;
                return true;
            }
            at(address(1))  = inputs_.at(next_input_++);
            ip_            += 2;
            return false;
        case 4:
            output_  = param(1);
            ip_     += 2;
            state    = State::output;
            return true;
        case 5: ip_ = param(1) != 0 ? param(2) : ip_ + 3; return false;
        case 6: ip_ = param(1) == 0 ? param(2) : ip_ + 3; return false;
        case 7: write(param(1) < param(2) ? 1 : 0); return false;
        case 8: write(param(1) == param(2) ? 1 : 0); return false;
        case 9:
            relative_base_ += param(1);
            ip_            += 2;
            return false;
        default: state = State::halted; return true;
        }
    }

    std::vector<i64> memory_;
    std::vector<i64> inputs_;
    usize            next_input_{0};
    i64              ip_{0};
    i64              relative_base_{0};
    i64              output_{0};
};

// Every output of the program fed with `inputs`
[[nodiscard]] constexpr auto run_program(
    const std::string_view  input,
    const std::vector<i64>& inputs
) -> std::vector<i64> {
    auto computer = Intcode{parse_program(input)};
    std::ranges::for_each(inputs, [&](const i64 value) { computer.push(value); });
    return computer.outputs();
}

} // namespace aoc::y2019
