from __future__ import annotations

import argparse
import os
import sys

from common import (
    add_common_args,
    build_ctest_targets,
    build_translations_args,
    cmake_build_args,
    cmake_configure_args,
    ctest_args,
    deploy_windows_qt,
    qt_env,
    read_project_name,
    remove_build_dir,
    remove_build_dir_path,
    repo_root,
    resolve_qt_dir,
    run,
    select_build_dir,
    select_build_context,
    terminate_processes_for_executable,
)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Configure and build with CMake presets.")
    add_common_args(parser)
    parser.add_argument("--skip-tests", action="store_true")
    parser.add_argument("--test-preset")
    parser.add_argument("--clean", action="store_true")
    parser.add_argument("--deploy", action="store_true")
    args = parser.parse_args(argv)

    root = repo_root()
    preset, qt_dir_arg, kit, _build_type = select_build_context(args, root)
    build_dir = select_build_dir(args, root, preset)
    project_name = read_project_name(root)
    executable_name = f"{project_name}.exe" if os.name == "nt" else project_name
    executable = build_dir / executable_name
    qt_dir = resolve_qt_dir(qt_dir_arg, dry_run=args.dry_run, preset=preset)
    terminate_processes_for_executable(executable, dry_run=args.dry_run)
    if args.clean and not args.dry_run:
        if args.build_dir:
            remove_build_dir_path(root, build_dir)
        else:
            remove_build_dir(root, preset)
    os.environ["QTAPP_PRESET_HINT"] = preset
    env = qt_env(qt_dir, kit, preset)
    translation_code = run(build_translations_args(root=root, qt_dir=qt_dir), env=env, dry_run=args.dry_run)
    if translation_code != 0:
        return translation_code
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
    build_code = run(cmake_build_args(preset=preset, build_dir=build_dir if args.build_dir else None), env=env, dry_run=args.dry_run)
    if build_code != 0:
        return build_code
    if args.deploy:
        deploy_code = deploy_windows_qt(
            qt_dir=qt_dir,
            install_dir=build_dir,
            executable_name=executable_name,
            lean=False,
            env=env,
            dry_run=args.dry_run,
        )
        if deploy_code != 0:
            return deploy_code
    if args.skip_tests:
        return build_code
    test_preset = args.test_preset or preset
    test_build_code = build_ctest_targets(
        preset=test_preset,
        build_preset=preset,
        build_dir=build_dir if args.build_dir else None,
        env=env,
        dry_run=args.dry_run,
    )
    if test_build_code != 0:
        return test_build_code
    return run(ctest_args(preset=test_preset, build_dir=build_dir if args.build_dir else None), env=env, dry_run=args.dry_run)


if __name__ == "__main__":
    sys.exit(main())
