"""Submit an answer: python3 scripts/submit.py <year> <day> <level> <answer>.

Reads AOC_SESSION from the environment or `.env`. Waits and retries when
AoC says an answer was given too recently.
"""

import html
import os
import re
import sys
import time
import urllib.parse
import urllib.request
from pathlib import Path

USER_AGENT = "github.com/pcorbineau/adventofcode submit.py"


def session() -> str:
    if token := os.environ.get("AOC_SESSION"):
        return token
    env = Path(__file__).resolve().parent.parent / ".env"
    for line in env.read_text().splitlines():
        key, _, value = line.partition("=")
        if key.strip() == "AOC_SESSION":
            return value.strip().strip("\"'")
    sys.exit("AOC_SESSION not set")


def post(year: int, day: int, level: int, answer: str) -> str:
    request = urllib.request.Request(
        f"https://adventofcode.com/{year}/day/{day}/answer",
        data=urllib.parse.urlencode({"level": level, "answer": answer}).encode(),
        headers={"Cookie": f"session={session()}", "User-Agent": USER_AGENT},
    )
    with urllib.request.urlopen(request) as response:
        page = response.read().decode()
    article = re.search(r"<article>(.*?)</article>", page, re.DOTALL)
    return html.unescape(re.sub(r"<[^>]+>", "", article.group(1) if article else page)).strip()


def main() -> None:
    year, day, level, answer = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
    while True:
        message = post(year, day, level, answer)
        wait = re.search(r"You have (?:(\d+)m )?(\d+)s left to wait", message)
        if "too recently" not in message or not wait:
            break
        time.sleep(int(wait.group(1) or 0) * 60 + int(wait.group(2)) + 2)
    print(message)
    sys.exit(0 if "That's the right answer" in message or "Congratulations" in message else 1)


if __name__ == "__main__":
    main()
