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


def translation_groups(root: Path) -> list[tuple[Path, list[Path]]]:
    """Return [(product_dir, [ts_files...])] for every product with translations."""
    groups: list[tuple[Path, list[Path]]] = []
    for product_dir in sorted((root / "app").iterdir()):
        if not product_dir.is_dir():
            continue
        ts_files = sorted(product_dir.glob("translations/*.ts"))
        if ts_files:
            groups.append((product_dir, ts_files))
    return groups


def qt_dir_from_args(args: argparse.Namespace, root: Path) -> Path | None:
    if args.qt_dir:
        return args.qt_dir
    if args.kit:
        _kit_name, _build_type, kit = split_kit_build_type(args.kit, load_local_kits(root))
        qt_dir = kit.get("qtDir")
        if qt_dir:
            return Path(qt_dir)
    return None


def lupdate_path(qt_dir: Path | None) -> Path:
    if not qt_dir:
        executable_name = "lupdate.exe" if sys.platform.startswith("win") else "lupdate"
        resolved = shutil.which(executable_name)
        if resolved:
            return Path(resolved)
        raise SystemExit("Error: lupdate not found on PATH. Pass --qt-dir or --kit.")
    executable = qt_dir / "bin" / ("lupdate.exe" if sys.platform.startswith("win") else "lupdate")
    if not executable.exists():
        raise SystemExit(f"Error: lupdate not found: {executable}")
    return executable


def main() -> int:
    parser = argparse.ArgumentParser(description="Update Qt TS translation files with lupdate.")
    parser.add_argument("--kit")
    parser.add_argument("--qt-dir", type=Path)
    args = parser.parse_args()

    root = repo_root()
    lupdate = lupdate_path(qt_dir_from_args(args, root))
    for product_dir, ts_files in translation_groups(root):
        command = [str(lupdate)]
        command.extend(["-extensions", "cpp,h"])
        command.append(str(product_dir))
        command.extend(["-ts"])
        command.extend(str(path) for path in ts_files)
        print(" ".join(command))
        completed = subprocess.run(command, check=False)
        if completed.returncode != 0:
            return completed.returncode
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
