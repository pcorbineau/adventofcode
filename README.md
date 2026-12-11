# Advent of Code

My [Advent of Code](https://adventofcode.com) solutions in C++23, every year in one project.

Coding rules: see [RULES.md](RULES.md).

## Build

Requires CMake, Conan 2, Ninja and a C++23 compiler (Python 3.10+ and ccache are optional but speed things up).

```sh
conan install . --build=missing -c tools.cmake.cmaketoolchain:generator=Ninja
cmake --preset conan-release
cmake --build --preset conan-release
```

Puzzle inputs are downloaded at configure time and embedded in the binaries: copy `.env.example` to `.env` and set your `AOC_SESSION` cookie. They are downloaded once, concurrently, to `~/.cache/adventofcode/inputs` (`AOC_INPUTS_DIR` to change it) and shared by every build directory.

Build speed: ccache is used automatically when found, the tests share a precompiled header (`-DAOC_USE_PCH=OFF` to disable) and the `aoc` runner compiles one source per year in parallel.

Sanitizer builds can be enabled with `-DAOC_SANITIZE=address,undefined` (or any comma-separated `-fsanitize=` list such as `thread` or `leak`), preferably in a separate build directory. `-DAOC_TSAN=ON` remains an alias for `-DAOC_SANITIZE=thread`. With GCC, UBSan is disabled for the test binaries because of [GCC bug 71962](https://gcc.gnu.org/bugzilla/show_bug.cgi?id=71962); the `aoc` runner remains fully instrumented.

## Run

```sh
./build/Release/app/aoc                 # every day of every year
./build/Release/app/aoc 2025            # every day of 2025
./build/Release/app/aoc 2025 1 3        # days 1 and 3 of 2025
./build/Release/app/aoc 2024 2025 5     # every day of 2024, day 5 of 2025
./build/Release/app/aoc --list          # solved days per year
ctest --preset conan-release            # every test
ctest --preset conan-release -R "^2025" # tests of 2025
```

## Layout

```
core/include/aoc/*.hpp                     helpers shared by every year (namespace aoc)
years/<year>/include/aoc<year>/dayNN.hpp   solution of a day (namespace aoc::y<year>::dayNN)
years/<year>/tests/dayNN_test.cpp          tests of a day
app/                                       the `aoc` runner
cmake/                                     input download, formatting and static analysis
```

Years and days are discovered by CMake: there is nothing to register by hand.

## Adding a new day

```sh
python3 scripts/new_day.py 2025 2
```

It creates `dayNN.hpp` and `dayNN_test.cpp` from the templates in `scripts/templates/`. Then fill in the puzzle example and expected results in the `tests` namespace of the new header, implement `part1` / `part2`, and re-run CMake configure.

## Formatting and static analysis

```sh
cmake --build --preset conan-release --target format           # or format-check
cmake --build --preset conan-release --target static-analysis  # clang-tidy + cppcheck
```
