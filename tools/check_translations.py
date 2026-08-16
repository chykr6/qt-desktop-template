from __future__ import annotations

import argparse
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

from common import repo_root


def find_translation_files(root: Path) -> list[Path]:
    return sorted((root / "app").glob("*/translations/*.ts"))


def translation_state(message: ET.Element) -> str:
    translation = message.find("translation")
    if translation is None:
        return "missing"
    return translation.get("type", "finished")


def check_file(path: Path) -> tuple[int, int, int, int]:
    tree = ET.parse(path)
    total = 0
    unfinished = 0
    vanished = 0
    missing = 0
    for message in tree.getroot().iterfind("./context/message"):
        total += 1
        state = translation_state(message)
        if state == "unfinished":
            unfinished += 1
        elif state == "vanished":
            vanished += 1
        elif state == "missing":
            missing += 1
    return total, unfinished, vanished, missing


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Report Qt translation completion status.")
    parser.add_argument("files", nargs="*", type=Path, help="TS files to check (default: all product translations).")
    parser.add_argument("--fail-on-unfinished", action="store_true", help="Return non-zero if unfinished entries remain.")
    args = parser.parse_args(argv)

    root = repo_root()
    files = args.files or find_translation_files(root)
    total_unfinished = 0
    total_missing = 0

    for item in files:
        path = item if item.is_absolute() else root / item
        if not path.exists():
            print(f"Error: translation file not found: {path}", file=sys.stderr)
            return 2
        total, unfinished, vanished, missing = check_file(path)
        total_unfinished += unfinished
        total_missing += missing
        try:
            relative = path.relative_to(root)
        except ValueError:
            relative = path
        status = "OK" if unfinished == 0 and missing == 0 else "WARNING"
        print(f"{status}: {relative}: total={total} unfinished={unfinished} missing={missing} vanished={vanished}")

    if args.fail_on_unfinished and (total_unfinished > 0 or total_missing > 0):
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
