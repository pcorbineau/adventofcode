#pragma once

#include "report.hpp"

#include <cstddef>
#include <cstdio>
#include <limits>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <io.h>
#include <windows.h>
#else
#include <sys/ioctl.h>

#include <unistd.h>
#endif

[[nodiscard]] inline auto terminal_style() -> const Style& {
#ifdef _WIN32
    // Turn on ANSI escapes for the classic console; recent terminals already support them
    const auto handle = GetStdHandle(STD_OUTPUT_HANDLE);
    auto       mode   = DWORD{};
    if (GetConsoleMode(handle, &mode) != 0) {
        SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
    return _isatty(_fileno(stdout)) != 0 ? ansi_style : plain_style;
#else
    return isatty(STDOUT_FILENO) != 0 ? ansi_style : plain_style;
#endif
}

// The terminal width, unlimited when the output is not a terminal
[[nodiscard]] inline auto terminal_columns() -> std::size_t {
#ifdef _WIN32
    auto info = CONSOLE_SCREEN_BUFFER_INFO{};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info) != 0) {
        const auto width = static_cast<std::size_t>(info.srWindow.Right - info.srWindow.Left + 1);
        if (width > 0) { return width; }
    }
#else
    auto size = winsize{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg): ioctl is the only way to query it
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 and size.ws_col > 0) { return size.ws_col; }
#endif
    return std::numeric_limits<std::size_t>::max();
}
