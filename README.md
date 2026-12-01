# AOC2026

My [Advent of Code 2026](https://adventofcode.com/2026) solutions in C++23.

## Build

Requires CMake, Conan 2 and a C++23 compiler.

```sh
conan install . --build=missing
cmake --preset conan-release
cmake --build --preset conan-release
```

Puzzle inputs are downloaded at configure time: copy `.env.example` to `.env` and set your `AOC_SESSION` cookie.

## Run

```sh
./build/Release/app/aoc2026 1               # run day 1
ctest --preset conan-release                # run tests
```
