# Advent of Code

My [Advent of Code](https://adventofcode.com) solutions in C++23, every year in one project.

Coding rules: see [RULES.md](RULES.md).

## Build

Requires CMake, Conan 2 and a C++23 compiler.

```sh
conan install . --build=missing
cmake --preset conan-release
cmake --build --preset conan-release
```

Puzzle inputs are downloaded at configure time and embedded in the binaries: copy `.env.example` to `.env` and set your `AOC_SESSION` cookie.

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
years/<year>/include/aoc<year>/dayNN.hpp   solution of a day (namespace aoc<year>::dayNN)
years/<year>/include/aoc<year>/*.hpp       core helpers of the year (namespace aoc<year>)
years/<year>/tests/dayNN_test.cpp          tests of a day
app/                                       the `aoc` runner
cmake/                                     input download, formatting and static analysis
```

Years and days are discovered by CMake: there is nothing to register by hand.

## Adding a new day

```sh
python3 scripts/new_day.py 2025 2
```

It creates `dayNN.hpp` and `dayNN_test.cpp` from the templates in `scripts/templates/` (a new year also gets a copy of the latest year's core headers). Then fill in the puzzle example and expected results in the `tests` namespace of the new header, implement `part1` / `part2`, and re-run CMake configure.

## Formatting and static analysis

```sh
cmake --build --preset conan-release --target format           # or format-check
cmake --build --preset conan-release --target static-analysis  # clang-tidy + cppcheck
```
