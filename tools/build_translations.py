from __future__ import annotations

import argparse
import shutil
import subprocess
import sys
from pathlib import Path

try:
    from .common import load_local_kits, repo_root, split_kit_build_type
except ImportError:
    from common import load_local_kits, repo_root, split_kit_build_type


def translations(root: Path) -> list[tuple[Path, Path]]:
    result = []
    for source_path in sorted((root / "app").glob("*/translations/*.ts")):
        product_dir = source_path.parents[1]
        result.append((source_path, product_dir / "resources" / "i18n" / f"{source_path.stem}.qm"))
    return result


def qt_dir_from_args(args: argparse.Namespace, root: Path) -> Path | None:
    if args.qt_dir:
        return args.qt_dir
    if args.kit:
        _kit_name, _build_type, kit = split_kit_build_type(args.kit, load_local_kits(root))
        qt_dir = kit.get("qtDir")
        if qt_dir:
            return Path(qt_dir)
    return None


def lrelease_path(qt_dir: Path | None) -> Path:
    if not qt_dir:
        executable_name = "lrelease.exe" if sys.platform.startswith("win") else "lrelease"
        resolved = shutil.which(executable_name)
        if resolved:
            return Path(resolved)
        raise SystemExit("Error: lrelease not found on PATH. Pass --qt-dir or --kit.")
    executable = qt_dir / "bin" / ("lrelease.exe" if sys.platform.startswith("win") else "lrelease")
    if not executable.exists():
        raise SystemExit(f"Error: lrelease not found: {executable}")
    return executable


def main() -> int:
    parser = argparse.ArgumentParser(description="Build Qt translation resources.")
    parser.add_argument("--kit")
    parser.add_argument("--qt-dir", type=Path)
    args = parser.parse_args()

    root = repo_root()
    lrelease = lrelease_path(qt_dir_from_args(args, root))
    for source_path, output_path in translations(root):
        output_path.parent.mkdir(parents=True, exist_ok=True)
        command = [str(lrelease), str(source_path), "-qm", str(output_path)]
        print(" ".join(command))
        completed = subprocess.run(command, check=False)
        if completed.returncode != 0:
            return completed.returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
