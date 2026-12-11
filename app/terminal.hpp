#pragma once

#include "report.hpp"

#include <cstddef>
#include <string_view>

// Whether stdout is a terminal, so progress output should not pollute redirected files
[[nodiscard]] auto terminal_is_tty() -> bool;

[[nodiscard]] auto terminal_style() -> const Style&;

// Writes UTF-8 text to stdout, on consoles and redirected streams alike
auto terminal_write(std::string_view text) -> void;

// The terminal width, unlimited when the output is not a terminal
[[nodiscard]] auto terminal_columns() -> std::size_t;
