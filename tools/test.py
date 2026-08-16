from __future__ import annotations

import argparse
import os
import sys

from common import (
    add_common_args,
    build_ctest_targets,
    build_translations_args,
    cmake_configure_args,
    ctest_args,
    qt_env,
    repo_root,
    resolve_qt_dir,
    run,
    select_build_dir,
    select_build_context,
)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Run CTest with a CMake test preset.")
    add_common_args(parser)
    parser.add_argument("--label")
    parser.add_argument("--include-ui", action="store_true")
    parser.add_argument("--list", action="store_true")
    parser.add_argument("--verbose", action="store_true")
    args = parser.parse_args(argv)

    root = repo_root()
    preset, qt_dir_arg, kit, _build_type = select_build_context(args, root)
    build_dir = select_build_dir(args, root, preset)
    qt_dir = resolve_qt_dir(qt_dir_arg, dry_run=args.dry_run, preset=preset)
    os.environ["QTAPP_PRESET_HINT"] = preset
    env = qt_env(qt_dir, kit, preset)
    exclude_label = None if args.include_ui else "^ui$"
    if args.define:
        configure_code = run(
            cmake_configure_args(
                preset=preset,
                build_dir=build_dir if args.build_dir else None,
                qt_dir=qt_dir,
                defines=args.define,
            ),
            env=env,
            dry_run=args.dry_run,
        )
        if configure_code != 0:
            return configure_code
    if not args.list:
        translation_code = run(build_translations_args(root=root, qt_dir=qt_dir), env=env, dry_run=args.dry_run)
        if translation_code != 0:
            return translation_code
        build_code = build_ctest_targets(
            preset=preset,
            build_dir=build_dir if args.build_dir else None,
            label=args.label,
            exclude_label=exclude_label,
            env=env,
            dry_run=args.dry_run,
        )
        if build_code != 0:
            return build_code
    return run(
        ctest_args(
            preset=preset,
            build_dir=build_dir if args.build_dir else None,
            label=args.label,
            exclude_label=exclude_label,
            list_only=args.list,
            verbose=args.verbose,
        ),
        env=env,
        dry_run=args.dry_run,
    )


if __name__ == "__main__":
    sys.exit(main())
