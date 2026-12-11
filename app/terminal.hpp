#pragma once

#include "report.hpp"

#include <sys/ioctl.h>

#include <cstddef>
#include <limits>
#include <unistd.h>

[[nodiscard]] inline auto terminal_style() -> const Style& {
    return isatty(STDOUT_FILENO) != 0 ? ansi_style : plain_style;
}

// The terminal width, unlimited when the output is not a terminal
[[nodiscard]] inline auto terminal_columns() -> std::size_t {
    auto size = winsize{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg): ioctl is the only way to query it
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 and size.ws_col > 0) { return size.ws_col; }
    return std::numeric_limits<std::size_t>::max();
}
