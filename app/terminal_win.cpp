#include "terminal.hpp"

#include <cstdio>
#include <io.h>
#include <limits>
#include <windows.h>

auto terminal_style() -> const Style& {
    // Turn on ANSI escapes for the classic console; recent terminals already support them
    const auto handle = GetStdHandle(STD_OUTPUT_HANDLE);
    auto       mode   = DWORD{};
    if (GetConsoleMode(handle, &mode) != 0) {
        SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
    return _isatty(_fileno(stdout)) != 0 ? ansi_style : plain_style;
}

auto terminal_columns() -> std::size_t {
    auto info = CONSOLE_SCREEN_BUFFER_INFO{};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info) != 0) {
        const auto width = static_cast<std::size_t>(info.srWindow.Right - info.srWindow.Left + 1);
        if (width > 0) { return width; }
    }
    return std::numeric_limits<std::size_t>::max();
}
