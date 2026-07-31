from __future__ import annotations

import argparse
import os
import sys
from pathlib import Path

from common import (
    add_common_args,
    cmake_install_args,
    deploy_platform_qt,
    cmake_config_name,
    qt_env,
    read_project_name,
    repo_root,
    resolve_qt_dir,
    run,
    select_build_dir,
    select_build_context,
)
from build import main as build_main


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Install and deploy a Qt application.")
    add_common_args(parser)
    parser.add_argument("--install-dir", type=Path)
    parser.add_argument("--skip-build", action="store_true")
    parser.add_argument("--skip-tests", action="store_true")
    parser.add_argument("--clean", action="store_true")
    parser.add_argument("--lean", action="store_true")
    args = parser.parse_args(argv)

    root = repo_root()
    preset, qt_dir_arg, kit, build_type = select_build_context(args, root)
    build_dir = select_build_dir(args, root, preset)
    qt_dir = resolve_qt_dir(qt_dir_arg, dry_run=args.dry_run, preset=preset)
    os.environ["QTAPP_PRESET_HINT"] = preset
    env = qt_env(qt_dir, kit, preset)
    if not args.skip_build:
        build_args = ["--preset", preset]
        if args.build_dir:
            build_args += ["--build-dir", str(args.build_dir)]
        if qt_dir_arg:
            build_args += ["--qt-dir", str(qt_dir_arg)]
        for define in args.define:
            build_args += ["--define", define]
        if args.skip_tests:
            build_args.append("--skip-tests")
        if args.clean:
            build_args.append("--clean")
        if args.dry_run:
            build_args.append("--dry-run")
        build_code = build_main(build_args)
        if build_code != 0:
            return build_code
    project_name = read_project_name(root)
    install_dir = args.install_dir or (root / "release" / "staging" / project_name)
    if not install_dir.is_absolute():
        install_dir = root / install_dir
    install_code = run(cmake_install_args(build_dir=build_dir, install_dir=install_dir, config=cmake_config_name(build_type)), env=env, dry_run=args.dry_run)
    if install_code != 0 or args.dry_run:
        return install_code
    return deploy_platform_qt(qt_dir=qt_dir, install_dir=install_dir, project_name=project_name, lean=args.lean, env=env)


if __name__ == "__main__":
    sys.exit(main())
