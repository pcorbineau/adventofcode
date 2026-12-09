#pragma once

#include <aoc/types.hpp>

#include <string>
#include <string_view>

namespace aoc {

// Next term of a look-and-say sequence ("1211" -> "111221"). Hot when iterated: raw pointers
// keep it fast in unoptimised builds.
#if defined(__GNUC__) and not defined(__clang__)
[[gnu::optimize("O2")]]
#endif
[[nodiscard]] constexpr auto look_and_say(const std::string_view digits) -> std::string {
    auto        said = std::string(digits.size() * 2, '\0');
    // NOLINTBEGIN(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    const char* read = digits.data();
    const char* end  = read + digits.size();
    char*       out  = said.data();
    while (read != end) {
        const char* run = read;
        while (run != end and *run == *read) { ++run; }
        *out++ = static_cast<char>('0' + (run - read));
        *out++ = *read;
        read   = run;
    }
    said.resize(static_cast<usize>(out - said.data()));
    // NOLINTEND(cppcoreguidelines-pro-bounds-pointer-arithmetic)
    return said;
}

} // namespace aoc
