#pragma once

#include <span>

// Parses `args`, runs or lists the selected solutions and returns the exit code
[[nodiscard]] auto run(std::span<const char* const> args) -> int;
