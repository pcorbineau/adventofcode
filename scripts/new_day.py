#!/usr/bin/env python3
"""Scaffold a new Advent of Code day.

Usage: python3 scripts/new_day.py <day>
"""

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
YEAR = 2026

TEMPLATES = ROOT / "scripts" / "templates"


def render(template: str, name: str) -> str:
    return (TEMPLATES / template).read_text().replace("{{name}}", name)


def write_new(path: Path, content: str) -> None:
    if path.exists():
        print(f"skip   {path.relative_to(ROOT)} (already exists)")
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content)
    print(f"create {path.relative_to(ROOT)}")


def insert_after_last(path: Path, pattern: str, line: str) -> None:
    """Insert `line` after the last line matching `pattern`, unless already present."""
    lines = path.read_text().splitlines(keepends=True)
    if any(l.rstrip("\n") == line for l in lines):
        print(
            f"skip   {path.relative_to(ROOT)} ({line.strip()!r} already present)"
        )
        return
    regex = re.compile(pattern)
    idx = max((i for i, l in enumerate(lines) if regex.search(l)), default=None)
    if idx is None:
        sys.exit(f"error: no line matching {pattern!r} in {path}")
    lines.insert(idx + 1, line + "\n")
    path.write_text("".join(lines))
    print(f"update {path.relative_to(ROOT)} (+ {line.strip()!r})")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("day", type=int)
    day = parser.parse_args().day
    if not 1 <= day <= 25:
        sys.exit("error: day must be between 1 and 25")

    name = f"day{day:02}"
    libs = ROOT / "libs"

    # 1. Library
    write_new(libs / name / "CMakeLists.txt", render("CMakeLists.txt.in", name))
    write_new(
        libs / name / "include" / "aoc2026" / f"{name}.hpp",
        render("day.hpp.in", name),
    )

    # 2. Register in libs/
    insert_after_last(
        libs / "CMakeLists.txt",
        r"^add_subdirectory\(day\d+\)",
        f"add_subdirectory({name})",
    )
    insert_after_last(libs / "CMakeLists.txt", r"^\s+day\d+$", f"\t{name}")
    insert_after_last(
        libs / "include" / "aoc2026" / "days.hpp",
        r"^#include <aoc2026/day\d+\.hpp>",
        f"#include <aoc2026/{name}.hpp>",
    )

    # 3. Tests
    write_new(
        libs / "tests" / f"{name}_test.cpp", render("day_test.cpp.in", name)
    )
    tests_cmake = libs / "tests" / "CMakeLists.txt"
    insert_after_last(
        tests_cmake,
        r"/day\d+_test\.cpp$",
        f"\t${{CMAKE_CURRENT_SOURCE_DIR}}/{name}_test.cpp",
    )
    insert_after_last(tests_cmake, r"^\s+day\d+$", f"\t{name}")

    # 4. App
    insert_after_last(
        ROOT / "app" / "CMakeLists.txt",
        r"^aoc_download_input\(",
        f"aoc_download_input({YEAR} {day})",
    )
    insert_after_last(
        ROOT / "app" / "main.cpp", r"^AOC_DAY\(", f"AOC_DAY({day}, {name})"
    )

    print(
        f"\nDone. Re-run `cmake --preset <preset-name>` to download the input for day {day}."
    )


if __name__ == "__main__":
    main()
