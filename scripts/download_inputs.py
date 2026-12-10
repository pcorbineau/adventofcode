#!/usr/bin/env python3
"""Download Advent of Code inputs concurrently, skipping the ones already present.

Usage: python3 scripts/download_inputs.py <list-file>

Each line of <list-file> is "<year> <day> <output path>". The session cookie and
User-Agent are read from the AOC_SESSION / AOC_USER_AGENT environment variables
(never from the command line, which other users can see).
"""

import argparse
import os
import sys
import urllib.error
import urllib.request
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

# Kept low: AoC asks automated tools to limit their requests
MAX_WORKERS = 6


def download(year: int, day: int, output: Path, session: str, user_agent: str) -> str | None:
    url = f"https://adventofcode.com/{year}/day/{day}/input"
    request = urllib.request.Request(
        url, headers={"Cookie": f"session={session}", "User-Agent": user_agent}
    )
    try:
        with urllib.request.urlopen(request, timeout=30) as response:
            data = response.read()
    except (urllib.error.URLError, TimeoutError) as error:
        return f"Failed to download {url}: {error}"
    output.parent.mkdir(parents=True, exist_ok=True)
    # Write then rename: an interrupted download never leaves a truncated input
    partial = output.with_suffix(".part")
    partial.write_bytes(data)
    partial.replace(output)
    print(f"-- Downloaded AoC input: {url}")
    return None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("list_file", type=Path)
    args = parser.parse_args()

    session = os.environ.get("AOC_SESSION", "")
    user_agent = os.environ.get("AOC_USER_AGENT", "adventofcode AoC input downloader")
    jobs = []
    for line in args.list_file.read_text().splitlines():
        year, day, output = line.split(" ", 2)
        if not Path(output).exists():
            jobs.append((int(year), int(day), Path(output)))
    if not jobs or not session:
        return 0

    with ThreadPoolExecutor(max_workers=MAX_WORKERS) as pool:
        errors = pool.map(lambda job: download(*job, session, user_agent), jobs)
        for error in filter(None, errors):
            print(error, file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
