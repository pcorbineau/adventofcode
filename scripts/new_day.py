#!/usr/bin/env python3
"""Scaffold a new Advent of Code day.

Usage: python3 scripts/new_day.py <year> <day>

A new year gets a copy of the core headers (every non-day header) of the latest
existing year, with the namespace renamed.
"""

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
YEARS = ROOT / "years"
TEMPLATES = ROOT / "scripts" / "templates"
DAY_HEADER = re.compile(r"^day\d\d\.hpp$")


def render(template: str, year: int, name: str) -> str:
    text = (TEMPLATES / template).read_text()
    return text.replace("{{year}}", str(year)).replace("{{name}}", name)


def write_new(path: Path, content: str) -> None:
    if path.exists():
        print(f"skip   {path.relative_to(ROOT)} (already exists)")
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content)
    print(f"create {path.relative_to(ROOT)}")


def include_dir(year: int) -> Path:
    return YEARS / str(year) / "include" / f"aoc{year}"


def copy_core(year: int) -> None:
    sources = sorted(int(p.name) for p in YEARS.glob("[0-9][0-9][0-9][0-9]") if p.name != str(year))
    if not sources:
        sys.exit("error: no existing year to copy the core headers from")
    source = sources[-1]
    for header in sorted(include_dir(source).glob("*.hpp")):
        if DAY_HEADER.match(header.name):
            continue
        text = header.read_text().replace(f"aoc{source}", f"aoc{year}")
        write_new(include_dir(year) / header.name, text)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("year", type=int)
    parser.add_argument("day", type=int)
    args = parser.parse_args()
    if args.year < 2015:
        sys.exit("error: Advent of Code started in 2015")
    if not 1 <= args.day <= 25:
        sys.exit("error: day must be between 1 and 25")

    year, name = args.year, f"day{args.day:02}"
    if not include_dir(year).is_dir():
        copy_core(year)

    write_new(include_dir(year) / f"{name}.hpp", render("day.hpp.in", year, name))
    write_new(
        YEARS / str(year) / "tests" / f"{name}_test.cpp", render("day_test.cpp.in", year, name)
    )

    print(
        f"\nDone. Re-run `cmake --preset <preset-name>` to register the day and download its input.\n"
        f"Once solved, uncomment the puzzle input checks in {name}.hpp and {name}_test.cpp."
    )


if __name__ == "__main__":
    main()
