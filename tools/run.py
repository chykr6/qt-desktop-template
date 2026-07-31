from __future__ import annotations

import argparse
import os
import subprocess
import sys

from pathlib import Path

from common import launch_executable_args, read_project_name, repo_root, select_build_dir, select_preset_and_qt_dir


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Run executable from a CMake preset build directory.")
    parser.add_argument("--preset")
    parser.add_argument("--kit")
    parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)

    root = repo_root()
    preset, _ = select_preset_and_qt_dir(args, root)
    project_name = read_project_name(root)
    executable_name = f"{project_name}.exe" if os.name == "nt" else project_name
    build_dir = select_build_dir(args, root, preset)
    executable = build_dir / executable_name
    if args.dry_run:
        print(str(executable))
        return 0
    if not executable.exists():
        print(f"Error: executable not found: {executable}", file=sys.stderr)
        return 1
    launch_kwargs: dict[str, object] = {"close_fds": True}
    if os.name == "nt":
        launch_kwargs["creationflags"] = subprocess.CREATE_NEW_PROCESS_GROUP | subprocess.DETACHED_PROCESS
    subprocess.Popen(launch_executable_args(executable), **launch_kwargs)
    return 0


if __name__ == "__main__":
    sys.exit(main())
