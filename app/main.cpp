#include "run.hpp"

#include <cstddef>

// NOLINTNEXTLINE(bugprone-exception-escape): an uncaught exception aborting is fine here
auto main(
    const int         argc,
    const char* const argv[]
) -> int {
    return run({argv, static_cast<std::size_t>(argc)});
}
