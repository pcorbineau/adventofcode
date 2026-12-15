#include "terminal.hpp"

#include <algorithm>
#include <cstdio>
#include <io.h>
#include <limits>
#include <string>
#include <string_view>
#include <windows.h>

namespace {

// Stay well below the console heap limit, which rejects very large writes
inline constexpr auto max_console_chunk = std::size_t{1U << 14U};

auto write_console(
    const HANDLE            handle,
    const std::wstring_view text
) -> void {
    for (auto offset = std::size_t{0}; offset < text.size();) {
        auto count = std::min(max_console_chunk, text.size() - offset);
        // Never split a surrogate pair across two writes
        if (offset + count < text.size()
            and text.at(offset + count - 1) >= wchar_t{0xD800}
            and text.at(offset + count - 1) <= wchar_t{0xDBFF}) {
            count -= 1;
        }
        auto written = DWORD{};
        if (WriteConsoleW(
                handle,
                text.data() + offset,
                static_cast<DWORD>(count),
                &written,
                nullptr
            ) == 0
            or written == 0) {
            return;
        }
        offset += written;
    }
}

// Turns on ANSI escapes for the classic console, once; recent terminals already support them
auto enable_virtual_terminal() -> void {
    static const auto enabled = [] {
        const auto handle = GetStdHandle(STD_OUTPUT_HANDLE);
        auto       mode   = DWORD{};
        return GetConsoleMode(handle, &mode) != 0
           and SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
    }();
    static_cast<void>(enabled);
}

} // namespace

auto terminal_is_tty() -> bool { return _isatty(_fileno(stdout)) != 0; }

auto terminal_style() -> const Style& {
    enable_virtual_terminal();
    return terminal_is_tty() ? ansi_style : plain_style;
}

auto terminal_columns() -> std::size_t {
    auto info = CONSOLE_SCREEN_BUFFER_INFO{};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info) != 0) {
        const auto width = static_cast<std::size_t>(info.srWindow.Right - info.srWindow.Left + 1);
        if (width > 0) { return width; }
    }
    return std::numeric_limits<std::size_t>::max();
}

auto terminal_write(const std::string_view text) -> void {
    enable_virtual_terminal();
    const auto handle = GetStdHandle(STD_OUTPUT_HANDLE);
    auto       mode   = DWORD{};
    // std::print writes console output in small chunks and transcodes each on its own, which turns
    // multi-byte characters split across chunks into U+FFFD; convert the whole text at once instead
    if (GetConsoleMode(handle, &mode) != 0) {
        const auto length = MultiByteToWideChar(
            CP_UTF8,
            0,
            text.data(),
            static_cast<int>(text.size()),
            nullptr,
            0
        );
        if (length > 0) {
            auto wide = std::wstring(static_cast<std::size_t>(length), L'\0');
            MultiByteToWideChar(
                CP_UTF8,
                0,
                text.data(),
                static_cast<int>(text.size()),
                wide.data(),
                length
            );
            write_console(handle, wide);
            return;
        }
    }
    static_cast<void>(std::fwrite(text.data(), 1, text.size(), stdout));
    static_cast<void>(std::fflush(stdout));
}
