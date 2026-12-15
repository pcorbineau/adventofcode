#include "terminal.hpp"

#include <sys/ioctl.h>

#include <cstdio>
#include <limits>
#include <string_view>
#include <unistd.h>

auto terminal_supports_ansi() -> bool { return isatty(STDOUT_FILENO) != 0; }

auto terminal_style() -> const Style& {
    return terminal_supports_ansi() ? ansi_style : plain_style;
}

auto terminal_columns() -> std::size_t {
    auto size = winsize{};
    // NOLINTNEXTLINE(cppcoreguidelines-pro-type-vararg): ioctl is the only way to query it
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 and size.ws_col > 0) { return size.ws_col; }
    return std::numeric_limits<std::size_t>::max();
}

auto terminal_write(const std::string_view text) -> void {
    static_cast<void>(std::fwrite(text.data(), 1, text.size(), stdout));
    static_cast<void>(std::fflush(stdout));
}
