from __future__ import annotations

import argparse
import os
import re
import shutil
import sys
import zipfile
from pathlib import Path

try:
    from .common import (
        add_common_args,
        hdiutil_dmg_args,
        kit_arch,
        read_project_name,
        read_project_version,
        repo_root,
        run_capture,
        select_build_context,
    )
except ImportError:
    from common import (
        add_common_args,
        hdiutil_dmg_args,
        kit_arch,
        read_project_name,
        read_project_version,
        repo_root,
        run_capture,
        select_build_context,
    )


def package_app_name(project_name: str) -> str:
    words = [word for word in re.split(r"[^A-Za-z0-9]+", project_name) if word]
    if not words:
        raise ValueError("Project name must contain at least one alphanumeric character.")
    return "".join(word[:1].upper() + word[1:] for word in words)


def package_display_name(project_name: str) -> str:
    words = [word for word in re.split(r"[^A-Za-z0-9]+", project_name) if word]
    if not words:
        raise ValueError("Project name must contain at least one alphanumeric character.")
    return " ".join(word[:1].upper() + word[1:] for word in words)


def release_package_stem(project_name: str, version: str, arch: str, platform: str | None = None) -> str:
    platform_part = f"{platform}-" if platform else ""
    return f"{package_app_name(project_name)}-{version}-{platform_part}{arch}"


def release_archive_name(project_name: str, version: str, arch: str, platform: str | None = None) -> str:
    return release_package_stem(project_name, version, arch, platform)


def nsis_product_version(version: str) -> str:
    parts = version.split(".")
    if not 2 <= len(parts) <= 4 or not all(part.isdigit() for part in parts):
        raise ValueError(f"NSIS product version must be 2 to 4 numeric components: {version}")
    return ".".join([*parts, *(["0"] * (4 - len(parts)))])


def zip_directory(source_dir: Path, zip_path: Path) -> None:
    with zipfile.ZipFile(zip_path, "w", compression=zipfile.ZIP_DEFLATED) as archive:
        for path in sorted(source_dir.rglob("*")):
            if path.is_file():
                archive.write(path, source_dir.name / path.relative_to(source_dir))


def find_makensis(explicit_path: Path | None = None) -> Path | None:
    if explicit_path is not None:
        return explicit_path
    found = shutil.which("makensis")
    return Path(found) if found else None


def nsis_setup_args(
    *,
    makensis: Path,
    template_path: Path,
    source_dir: Path,
    output_path: Path,
    project_name: str,
    version: str,
    arch: str,
    executable_name: str,
    file_assoc_ext: str = "",
) -> list[str]:
    return [
        str(makensis),
        f"/DAPP_NAME={package_app_name(project_name)}",
        f"/DAPP_DISPLAY_NAME={package_display_name(project_name)}",
        f"/DPROJECT_NAME={project_name}",
        f"/DAPP_VERSION={version}",
        f"/DNSIS_PRODUCT_VERSION={nsis_product_version(version)}",
        f"/DAPP_ARCH={arch}",
        f"/DEXE_NAME={executable_name}",
        f"/DSOURCE_DIR={source_dir}",
        f"/DOUT_FILE={output_path}",
        f"/DFILE_ASSOC_EXT={file_assoc_ext}",
        str(template_path),
    ]


def create_nsis_setup(
    *,
    template_path: Path,
    source_dir: Path,
    output_path: Path,
    project_name: str,
    version: str,
    arch: str,
    executable_name: str,
    makensis_path: Path | None = None,
    file_assoc_ext: str = "",
    dry_run: bool = False,
) -> int:
    makensis = makensis_path if dry_run and makensis_path is not None else find_makensis(makensis_path)
    if makensis is None:
        print("Error: makensis not found. Install NSIS, for example: scoop install nsis")
        return 1
    if not dry_run and not makensis.exists():
        print(f"Error: makensis not found: {makensis}")
        return 1
    args = nsis_setup_args(
        makensis=makensis,
        template_path=template_path,
        source_dir=source_dir,
        output_path=output_path,
        project_name=project_name,
        version=version,
        arch=arch,
        executable_name=executable_name,
        file_assoc_ext=file_assoc_ext,
    )
    return run_capture(args, echo_output=True, dry_run=dry_run)[0]


def create_macos_dmg(
    *,
    source_dir: Path,
    output_path: Path,
    volume_name: str,
    dry_run: bool = False,
) -> int:
    return run_capture(
        hdiutil_dmg_args(source_dir=source_dir, output_path=output_path, volume_name=volume_name),
        echo_output=True,
        dry_run=dry_run,
    )[0]


def ensure_clean_git_tree(root: Path, *, allow_dirty: bool) -> int:
    code, output = run_capture(["git", "-c", f"safe.directory={root.as_posix()}", "status", "--short"], echo_output=False)
    if code != 0:
        return code
    if output.strip() and not allow_dirty:
        print("Error: working tree is not clean. Commit or stash changes before release.")
        print(output, end="" if output.endswith("\n") else "\n")
        print("Use --allow-dirty only for local preview packages.")
        return 1
    if output.strip():
        print("Warning: building release package from dirty working tree.")
        print(output, end="" if output.endswith("\n") else "\n")
    return 0


def safe_remove_generated_path(root: Path, path: Path) -> None:
    resolved_root = root.resolve()
    resolved_path = path.resolve()
    allowed_roots = [(root / "release").resolve()]
    if not any(str(resolved_path).startswith(str(allowed)) for allowed in allowed_roots):
        raise SystemExit(f"Error: refusing to remove path outside generated output dirs: {resolved_path}")
    if not str(resolved_path).startswith(str(resolved_root)):
        raise SystemExit(f"Error: refusing to remove path outside repo: {resolved_path}")
    if resolved_path.is_dir():
        shutil.rmtree(resolved_path)
    elif resolved_path.exists():
        resolved_path.unlink()


def forwarded_common_args(args: argparse.Namespace) -> list[str]:
    forwarded: list[str] = []
    if args.preset:
        forwarded += ["--preset", args.preset]
    if args.kit:
        forwarded += ["--kit", args.kit]
    if args.qt_dir:
        forwarded += ["--qt-dir", str(args.qt_dir)]
    if args.build_dir:
        forwarded += ["--build-dir", str(args.build_dir)]
    for define in args.define:
        forwarded += ["--define", define]
    if args.dry_run:
        forwarded.append("--dry-run")
    return forwarded


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Build a local release package without creating git tags.")
    add_common_args(parser)
    parser.add_argument("--version", required=True)
    parser.add_argument("--label", default="app")
    parser.add_argument("--lean", action="store_true")
    parser.add_argument("--skip-tests", action="store_true")
    parser.add_argument("--allow-dirty", action="store_true")
    parser.add_argument("--zip-only", action="store_true", help="Only create the portable zip package.")
    parser.add_argument("--setup-only", action="store_true", help="Only create the NSIS setup package.")
    parser.add_argument("--dmg-only", action="store_true", help="Only create the macOS dmg package.")
    parser.add_argument("--keep-staging", action="store_true", help="Keep release/staging output for debugging.")
    parser.add_argument("--makensis", type=Path, help="Path to makensis.exe for NSIS setup packages.")
    parser.add_argument(
        "--file-assoc-ext",
        default="",
        help="Optional file extension to register per-user in the NSIS setup, for example .myapp",
    )
    args = parser.parse_args(argv)

    tools_dir = Path(__file__).resolve().parent
    if str(tools_dir) not in sys.path:
        sys.path.insert(0, str(tools_dir))
    from install import main as install_main
    from test import main as test_main

    root = repo_root()
    project_name = read_project_name(root)
    project_version = read_project_version(root)
    if project_version != args.version:
        print(f"Error: CMake project version is {project_version}, expected {args.version}.")
        print("Update CMakeLists.txt before packaging.")
        return 1

    preset, _qt_dir, kit, build_type = select_build_context(args, root)
    if build_type != "Release":
        print(f"Error: release packages must use a Release kit/preset, got {build_type}.")
        return 1
    package_platform = "macos" if sys.platform == "darwin" else None
    if sum(1 for enabled in (args.zip_only, args.setup_only, args.dmg_only) if enabled) > 1:
        print("Error: pass at most one of --zip-only, --setup-only, or --dmg-only.")
        return 1
    if args.setup_only and os.name != "nt":
        print("Error: --setup-only is only supported on Windows.")
        return 1
    if args.dmg_only and sys.platform != "darwin":
        print("Error: --dmg-only is only supported on macOS.")
        return 1
    build_zip = not args.setup_only and not args.dmg_only
    build_setup = os.name == "nt" and not args.zip_only
    build_dmg = sys.platform == "darwin" and not args.zip_only
    arch = kit_arch(kit) if kit else ("x86" if "x86" in preset.lower() else "x64")
    package_stem = release_package_stem(project_name, args.version, arch, package_platform)
    release_dir = root / "release"
    staging_root = release_dir / "staging"
    staging_dir = staging_root / package_stem
    zip_path = release_dir / f"{package_stem}.zip"
    setup_path = release_dir / f"{package_stem}-Setup.exe"
    dmg_path = release_dir / f"{package_stem}.dmg"
    nsis_template = root / "tools" / "installer" / "portable_setup.nsi"
    executable_name = f"{project_name}.exe" if os.name == "nt" else project_name

    git_code = ensure_clean_git_tree(root, allow_dirty=args.allow_dirty)
    if git_code != 0:
        return git_code

    if not args.dry_run:
        safe_remove_generated_path(root, staging_dir)
        if build_zip:
            safe_remove_generated_path(root, zip_path)
        if build_setup:
            safe_remove_generated_path(root, setup_path)
        if build_dmg:
            safe_remove_generated_path(root, dmg_path)
        release_dir.mkdir(parents=True, exist_ok=True)
        staging_root.mkdir(parents=True, exist_ok=True)

    common_args = forwarded_common_args(args)
    if not args.skip_tests:
        test_args = common_args + ["--label", args.label]
        test_code = test_main(test_args)
        if test_code != 0:
            return test_code

    install_args = common_args + ["--install-dir", str(staging_dir), "--clean", "--skip-tests"]
    if args.lean:
        install_args.append("--lean")
    install_code = install_main(install_args)
    if install_code != 0:
        return install_code
    if args.dry_run:
        if build_zip:
            print(f"Zip package: {zip_path}")
        if build_setup:
            setup_code = create_nsis_setup(
                template_path=nsis_template,
                source_dir=staging_dir,
                output_path=setup_path,
                project_name=project_name,
                version=args.version,
                arch=arch,
                executable_name=executable_name,
                makensis_path=args.makensis or Path("makensis"),
                file_assoc_ext=args.file_assoc_ext,
                dry_run=True,
            )
            if setup_code != 0:
                return setup_code
            print(f"Setup package: {setup_path}")
        if build_dmg:
            dmg_code = create_macos_dmg(
                source_dir=staging_dir,
                output_path=dmg_path,
                volume_name=f"{package_display_name(project_name)} {args.version}",
                dry_run=True,
            )
            if dmg_code != 0:
                return dmg_code
            print(f"DMG package: {dmg_path}")
        return 0

    if build_zip:
        zip_directory(staging_dir, zip_path)
    if build_setup:
        setup_code = create_nsis_setup(
            template_path=nsis_template,
            source_dir=staging_dir,
            output_path=setup_path,
            project_name=project_name,
            version=args.version,
            arch=arch,
            executable_name=executable_name,
            makensis_path=args.makensis,
            file_assoc_ext=args.file_assoc_ext,
            dry_run=args.dry_run,
        )
        if setup_code != 0:
            return setup_code
    if build_dmg:
        dmg_code = create_macos_dmg(
            source_dir=staging_dir,
            output_path=dmg_path,
            volume_name=f"{package_display_name(project_name)} {args.version}",
            dry_run=args.dry_run,
        )
        if dmg_code != 0:
            return dmg_code
    if not args.keep_staging:
        safe_remove_generated_path(root, staging_dir)
        if staging_root.exists():
            try:
                next(staging_root.iterdir())
            except StopIteration:
                staging_root.rmdir()
    tag_name = f"v{args.version}"
    if build_zip:
        print(f"Zip package: {zip_path}")
    if build_setup:
        print(f"Setup package: {setup_path}")
    if build_dmg:
        print(f"DMG package: {dmg_path}")
    print("Next manual git commands:")
    print(f"  git tag -a {tag_name} -m \"{package_display_name(project_name)} {args.version}\"")
    print(f"  git push origin {tag_name}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
