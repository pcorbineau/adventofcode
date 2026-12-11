#pragma once

#include "report.hpp"

#include <cstddef>

[[nodiscard]] auto terminal_style() -> const Style&;

// The terminal width, unlimited when the output is not a terminal
[[nodiscard]] auto terminal_columns() -> std::size_t;
