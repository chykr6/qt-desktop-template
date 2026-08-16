from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

BUILD_TYPES = {
    "debug": "Debug",
    "release": "Release",
    "relwithdebinfo": "RelWithDebInfo",
    "minsizerel": "MinSizeRel",
}


def repo_root() -> Path:
    return Path(__file__).resolve().parents[1]


def cmake_configure_args(
    *,
    preset: str,
    build_dir: Path | None = None,
    qt_dir: Path | None = None,
    defines: list[str] | None = None,
) -> list[str]:
    args = ["cmake", "--preset", preset]
    if build_dir:
        args += ["-B", str(build_dir)]
    if qt_dir:
        args.append(f"-DCMAKE_PREFIX_PATH={qt_dir}")
    for define in defines or []:
        args.append(f"-D{define}")
    return args


def cmake_build_args(*, preset: str, build_dir: Path | None = None) -> list[str]:
    if build_dir:
        return ["cmake", "--build", str(build_dir)]
    return ["cmake", "--build", "--preset", preset]


def build_translations_args(*, root: Path, qt_dir: Path | None = None) -> list[str]:
    args = [sys.executable, str(root / "tools" / "build_translations.py")]
    if qt_dir:
        args += ["--qt-dir", str(qt_dir)]
    return args


def ctest_args(
    *,
    preset: str,
    build_dir: Path | None = None,
    label: str | None = None,
    exclude_label: str | None = "^ui$",
    list_only: bool = False,
    verbose: bool = False,
) -> list[str]:
    if build_dir:
        args = ["ctest", "--test-dir", str(build_dir)]
        if exclude_label:
            args += ["-LE", exclude_label]
    else:
        test_preset = preset if not exclude_label else _non_ui_preset_name(preset)
        args = ["ctest", "--preset", test_preset]
    if list_only:
        args.append("-N")
    if label:
        args += ["-L", label]
    if verbose:
        args.append("--verbose")
    return args


def ctest_discovery_args(
    *,
    preset: str,
    build_dir: Path | None = None,
    label: str | None = None,
    exclude_label: str | None = "^ui$",
) -> list[str]:
    args = ctest_args(preset=preset, build_dir=build_dir, label=label, exclude_label=exclude_label)
    args.append("--show-only=json-v1")
    return args


def cmake_install_args(*, build_dir: Path, install_dir: Path, config: str) -> list[str]:
    return ["cmake", "--install", str(build_dir), "--prefix", str(install_dir), "--config", config]


def launch_executable_args(executable: Path) -> list[str]:
    return [str(executable)]


def kill_processes_for_executable_args(executable: Path) -> list[str]:
    escaped_path = str(executable).replace("'", "''")
    process_name = executable.name.replace("'", "''")
    command = (
        f"$target = '{escaped_path}'; "
        f"Get-CimInstance Win32_Process -Filter \"Name = '{process_name}'\" | "
        "Where-Object { $_.ExecutablePath -and $_.ExecutablePath -ieq $target } | "
        "Invoke-CimMethod -MethodName Terminate | Out-Null"
    )
    return ["powershell", "-NoProfile", "-Command", command]


def terminate_processes_for_executable(executable: Path, *, dry_run: bool = False) -> int:
    if os.name != "nt":
        return 0
    return run(kill_processes_for_executable_args(executable), dry_run=dry_run)


def preset_from_kit_build_type(kit_prefix: str, build_type: str) -> str:
    return f"{kit_prefix}-{build_type_suffix(build_type)}"


def cmake_config_name(build_type: str) -> str:
    normalized = build_type.lower()
    if normalized not in BUILD_TYPES:
        raise SystemExit(f"Error: unknown build type: {build_type}")
    return BUILD_TYPES[normalized]


def build_type_suffix(build_type: str) -> str:
    return cmake_config_name(build_type).lower()


def load_local_kits(root: Path) -> dict:
    kits_path = root / "tools" / "kits.local.json"
    if not kits_path.exists():
        return {}
    return json.loads(kits_path.read_text(encoding="utf-8"))


def kit_preset_family(kit: dict) -> str:
    qt_family = qt_family_from_kit(kit)
    toolchain = kit.get("toolchain", "msvc" if os.name == "nt" else "")
    arch = kit_arch(kit)
    if toolchain == "mingw":
        return f"{qt_family}-mingw-{arch}"
    return f"{qt_family}-{arch}"


def qt_family_from_kit(kit: dict) -> str:
    qtver = kit.get("qtver", "")
    lowered = qtver.lower()
    if lowered.startswith("qt5"):
        return "qt5"
    if lowered.startswith("qt6"):
        return "qt6"
    qt_dir = kit.get("qtDir", "")
    if "/5." in qt_dir or "\\5." in qt_dir:
        return "qt5"
    if "/6." in qt_dir or "\\6." in qt_dir:
        return "qt6"
    raise SystemExit("Error: kit must define qtver such as qt5_15_2 or qt6_8_3.")


def kit_arch(kit: dict) -> str:
    arch = kit.get("arch") or kit.get("msvcArch")
    if not arch:
        raise SystemExit("Error: kit must define arch, for example x86 or x64.")
    return arch


def split_kit_build_type(kit_arg: str, kits: dict) -> tuple[str, str, dict]:
    lowered = kit_arg.lower()
    for suffix, build_type in sorted(BUILD_TYPES.items(), key=lambda item: len(item[0]), reverse=True):
        marker = f"-{suffix}"
        if not lowered.endswith(marker):
            continue
        base_kit = kit_arg[: -len(marker)]
        kit = kits.get(base_kit)
        if kit is None:
            raise SystemExit(f"Error: base kit not found in tools/kits.local.json: {base_kit}")
        allowed = [cmake_config_name(item) for item in kit.get("buildTypes", BUILD_TYPES.values())]
        if build_type not in allowed:
            raise SystemExit(f"Error: build type {build_type} is not enabled for kit: {base_kit}")
        return base_kit, build_type, kit
    if kit_arg in kits:
        raise SystemExit(f"Error: --kit must include build type suffix, for example: {kit_arg}-debug")
    raise SystemExit(f"Error: kit not found in tools/kits.local.json: {kit_arg}")


def build_type_from_preset(preset: str) -> str:
    lowered = preset.lower()
    for suffix, build_type in sorted(BUILD_TYPES.items(), key=lambda item: len(item[0]), reverse=True):
        if lowered.endswith(f"-{suffix}"):
            return build_type
    return "Debug"


def select_build_context(args: argparse.Namespace, root: Path) -> tuple[str, Path | None, dict, str]:
    kit: dict = {}
    build_type = build_type_from_preset(args.preset) if getattr(args, "preset", None) else "Debug"
    kit_name = ""
    if getattr(args, "kit", None):
        kit_name, build_type, kit = split_kit_build_type(args.kit, load_local_kits(root))

    if args.preset:
        preset = args.preset
    else:
        if not args.kit:
            raise SystemExit("Error: pass --preset, or pass --kit with build type suffix.")
        preset = args.kit

    qt_dir = getattr(args, "qt_dir", None)
    if qt_dir is None and kit:
        qt_dir_value = kit.get("qtDir")
        if qt_dir_value:
            qt_dir = Path(qt_dir_value)
    return preset, qt_dir, kit, build_type


def select_preset_and_qt_dir(args: argparse.Namespace, root: Path) -> tuple[str, Path | None]:
    preset, qt_dir, _kit, _build_type = select_build_context(args, root)
    return preset, qt_dir


def select_build_dir(args: argparse.Namespace, root: Path, preset: str) -> Path:
    build_dir_arg = getattr(args, "build_dir", None)
    if build_dir_arg:
        return build_dir_arg if build_dir_arg.is_absolute() else root / build_dir_arg
    return load_configure_binary_dir(root, preset)


def run(args: list[str], *, env: dict[str, str] | None = None, dry_run: bool = False) -> int:
    print(format_command(args))
    if dry_run:
        return 0
    completed = subprocess.run(args, env=env, check=False)
    return completed.returncode


def run_capture(
    args: list[str],
    *,
    env: dict[str, str] | None = None,
    dry_run: bool = False,
    echo_output: bool = True,
) -> tuple[int, str]:
    print(format_command(args))
    if dry_run:
        return 0, ""
    completed = subprocess.run(args, env=env, check=False, capture_output=True, text=True)
    output = completed.stdout + completed.stderr
    if output and echo_output:
        print(output, end="" if output.endswith("\n") else "\n")
    return completed.returncode, output


def format_command(args: list[str]) -> str:
    return " ".join(_quote(arg) for arg in args)


def resolve_qt_dir(qt_dir: Path | None, *, dry_run: bool = False, preset: str | None = None) -> Path | None:
    if qt_dir is None:
        return None
    if dry_run:
        return qt_dir
    resolved = qt_dir.resolve()
    if not resolved.exists():
        raise SystemExit(f"Error: Qt directory not found: {resolved}")
    if not (resolved / "bin").exists():
        raise SystemExit(f"Error: Qt bin directory not found: {resolved / 'bin'}")
    validate_qt_matches_preset(resolved, preset)
    return resolved


def expected_qt_major_for_preset(preset: str | None) -> int | None:
    if not preset:
        return None
    lowered = preset.lower()
    if "qt5" in lowered:
        return 5
    if "qt6" in lowered:
        return 6
    return None


def validate_qt_matches_preset(qt_dir: Path, preset: str | None) -> None:
    expected_major = expected_qt_major_for_preset(preset)
    if expected_major is None:
        return
    version = query_qt_version(qt_dir)
    actual_major = int(version.split(".", 1)[0])
    if actual_major != expected_major:
        raise SystemExit(
            f"Error: preset '{preset}' expects Qt {expected_major}, but --qt-dir is Qt {version}: {qt_dir}"
        )


def query_qt_version(qt_dir: Path) -> str:
    qmake = qt_dir / "bin" / "qmake.exe"
    if not qmake.exists():
        qmake = qt_dir / "bin" / "qmake"
    if not qmake.exists():
        raise SystemExit(f"Error: qmake not found under Qt directory: {qt_dir}")
    result = subprocess.run([str(qmake), "-query", "QT_VERSION"], capture_output=True, text=True, check=False)
    if result.returncode != 0 or not result.stdout.strip():
        raise SystemExit(f"Error: could not query Qt version from: {qmake}")
    return result.stdout.strip()


def qt_env(qt_dir: Path | None, kit: dict | None = None, preset: str | None = None) -> dict[str, str]:
    kit = kit or {}
    env = os.environ.copy()
    env["VSLANG"] = "1033"
    if qt_dir:
        env["PATH"] = f"{qt_dir / 'bin'}{os.pathsep}{env.get('PATH', '')}"
        platforms = qt_dir / "plugins" / "platforms"
        if platforms.exists():
            env["QT_QPA_PLATFORM_PLUGIN_PATH"] = str(platforms)
    compiler_bin_dir = kit.get("compilerBinDir")
    if compiler_bin_dir:
        env["PATH"] = f"{compiler_bin_dir}{os.pathsep}{env.get('PATH', '')}"
    toolchain = kit.get("toolchain", "msvc" if os.name == "nt" else "")
    arch = kit.get("msvcArch") or kit.get("arch") or _arch_from_qt_preset_hint(preset or env.get("QTAPP_PRESET_HINT", ""))
    if os.name == "nt":
        if toolchain == "msvc":
            env = import_msvc_env(env, arch)
        elif toolchain == "mingw":
            env.setdefault("CC", "gcc")
            env.setdefault("CXX", "g++")
    return env


def import_msvc_env(env: dict[str, str], arch: str) -> dict[str, str]:
    if os.name != "nt":
        return env
    vswhere = Path(env.get("ProgramFiles(x86)", r"C:\Program Files (x86)")) / "Microsoft Visual Studio" / "Installer" / "vswhere.exe"
    if not vswhere.exists():
        return env
    result = subprocess.run(
        [
            str(vswhere),
            "-latest",
            "-products",
            "*",
            "-requires",
            "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
            "-property",
            "installationPath",
        ],
        capture_output=True,
        text=True,
        env=env,
        check=False,
    )
    if result.returncode != 0 or not result.stdout.strip():
        return env
    vsdevcmd = Path(result.stdout.strip()) / "Common7" / "Tools" / "VsDevCmd.bat"
    if not vsdevcmd.exists():
        return env
    command = vsdevcmd_shell_command(vsdevcmd, arch)
    env_result = subprocess.run(command, capture_output=True, text=True, env=env, check=False, shell=True)
    if env_result.returncode != 0:
        return env
    updated = dict(env)
    for line in env_result.stdout.splitlines():
        key, sep, value = line.partition("=")
        if sep:
            updated[key] = value
    updated["CXX"] = "cl"
    return updated


def load_configure_binary_dir(root: Path, preset: str) -> Path:
    for presets_path in (root / "CMakeUserPresets.json", root / "CMakePresets.json"):
        if not presets_path.exists():
            continue
        data = json.loads(presets_path.read_text(encoding="utf-8"))
        for item in data.get("configurePresets", []):
            if item.get("name") == preset:
                raw = item.get("binaryDir", "")
                expanded = raw.replace("${sourceDir}", str(root)).replace("${presetName}", preset)
                path = Path(expanded)
                return path if path.is_absolute() else root / path
    raise SystemExit(f"Error: configure preset not found: {preset}")


def remove_build_dir(root: Path, preset: str) -> None:
    build_dir = load_configure_binary_dir(root, preset)
    remove_build_dir_path(root, build_dir)


def remove_build_dir_path(root: Path, build_dir: Path) -> None:
    if not build_dir.exists():
        return
    resolved_root = root.resolve()
    resolved_build = build_dir.resolve()
    has_build_component = any(part.lower().startswith("build") for part in resolved_build.parts)
    if not str(resolved_build).startswith(str(resolved_root)) and not has_build_component:
        raise SystemExit(f"Error: refusing to remove build dir outside repo: {resolved_build}")
    shutil.rmtree(resolved_build)


def parse_project_name(text: str) -> str:
    match = re.search(r"^\s*project\s*\(\s*([^\s\)]+)", text, flags=re.MULTILINE)
    if not match:
        raise ValueError("Could not parse project name from CMakeLists.txt")
    return match.group(1)


def parse_project_version(text: str) -> str:
    match = re.search(r"^\s*project\s*\([^\)]*\bVERSION\s+([0-9]+(?:\.[0-9]+){1,3})", text, flags=re.MULTILINE)
    if not match:
        raise ValueError("Could not parse project version from CMakeLists.txt")
    return match.group(1)


def parse_ctest_test_names(text: str) -> list[str]:
    stripped = text.lstrip()
    if stripped.startswith("{"):
        data = json.loads(stripped)
        return [item["name"] for item in data.get("tests", []) if "name" in item]
    names: list[str] = []
    for line in text.splitlines():
        match = re.search(r"Test\s+#\d+:\s+(\S+)", line)
        if match:
            names.append(match.group(1))
    return names


def build_ctest_targets(
    *,
    preset: str,
    build_preset: str | None = None,
    build_dir: Path | None = None,
    label: str | None = None,
    exclude_label: str | None = "^ui$",
    env: dict[str, str] | None = None,
    dry_run: bool = False,
) -> int:
    list_code, output = run_capture(
        ctest_discovery_args(preset=preset, build_dir=build_dir, label=label, exclude_label=exclude_label),
        env=env,
        dry_run=dry_run,
        echo_output=False,
    )
    if list_code != 0:
        return list_code
    targets = parse_ctest_test_names(output)
    if not targets:
        return 0
    args = cmake_build_args(preset=build_preset or preset, build_dir=build_dir) + ["--target", *targets]
    return run(args, env=env, dry_run=dry_run)


def read_project_name(root: Path) -> str:
    return parse_project_name((root / "CMakeLists.txt").read_text(encoding="utf-8"))


def read_project_version(root: Path) -> str:
    return parse_project_version((root / "CMakeLists.txt").read_text(encoding="utf-8"))


def windeployqt_args(
    *,
    deploy_tool: Path,
    executable: Path,
    lean: bool,
    supported_options: set[str] | None = None,
) -> list[str]:
    args = [str(deploy_tool), "--no-translations", "--no-system-d3d-compiler", "--no-opengl-sw"]
    if lean:
        lean_args = [
            ("--no-system-dxc-compiler", None),
            ("--no-compiler-runtime", None),
            ("--skip-plugin-types", "generic,networkinformation,tls,iconengines,imageformats"),
        ]
        for option, value in lean_args:
            if supported_options is None or option in supported_options:
                args.append(option)
                if value is not None:
                    args.append(value)
    args.append(str(executable))
    return args


def macdeployqt_args(*, deploy_tool: Path, app_bundle: Path) -> list[str]:
    return [str(deploy_tool), str(app_bundle)]


def hdiutil_dmg_args(*, source_dir: Path, output_path: Path, volume_name: str) -> list[str]:
    return [
        "hdiutil",
        "create",
        "-volname",
        volume_name,
        "-srcfolder",
        str(source_dir),
        "-ov",
        "-format",
        "UDZO",
        str(output_path),
    ]


def deploy_windows_qt(
    *,
    qt_dir: Path | None,
    install_dir: Path,
    executable_name: str,
    lean: bool,
    env: dict[str, str],
    dry_run: bool = False,
) -> int:
    if os.name != "nt":
        print("Qt deploy skipped: no platform deploy step configured.")
        return 0
    if qt_dir is None:
        raise SystemExit("Error: --qt-dir is required for Windows Qt deploy.")
    executable = install_dir / executable_name
    if not executable.exists() and not dry_run:
        raise SystemExit(f"Error: installed executable not found: {executable}")
    deploy_tool = qt_dir / "bin" / "windeployqt.exe"
    if not deploy_tool.exists():
        raise SystemExit(f"Error: windeployqt not found: {deploy_tool}")
    supported_options = None
    if lean:
        _help_code, help_output = run_capture([str(deploy_tool), "--help"], env=env, echo_output=False)
        if help_output:
            supported_options = set(re.findall(r"--[A-Za-z0-9-]+", help_output))
    args = windeployqt_args(deploy_tool=deploy_tool, executable=executable, lean=lean, supported_options=supported_options)
    code = run(args, env=env, dry_run=dry_run)
    if code != 0:
        return code
    if dry_run:
        return 0
    _write_qt_conf(install_dir)
    _flatten_bin_dlls(install_dir)
    return 0


def deploy_macos_qt(
    *,
    qt_dir: Path | None,
    install_dir: Path,
    app_bundle_name: str,
    env: dict[str, str],
    dry_run: bool = False,
) -> int:
    if sys.platform != "darwin":
        print("Qt deploy skipped: no platform deploy step configured.")
        return 0
    if qt_dir is None:
        raise SystemExit("Error: --qt-dir is required for macOS Qt deploy.")
    app_bundle = install_dir / app_bundle_name
    if not app_bundle.exists() and not dry_run:
        raise SystemExit(f"Error: installed app bundle not found: {app_bundle}")
    deploy_tool = qt_dir / "bin" / "macdeployqt"
    if not deploy_tool.exists():
        raise SystemExit(f"Error: macdeployqt not found: {deploy_tool}")
    return run(macdeployqt_args(deploy_tool=deploy_tool, app_bundle=app_bundle), env=env, dry_run=dry_run)


def deploy_platform_qt(
    *,
    qt_dir: Path | None,
    install_dir: Path,
    project_name: str,
    lean: bool,
    env: dict[str, str],
    dry_run: bool = False,
) -> int:
    if os.name == "nt":
        return deploy_windows_qt(
            qt_dir=qt_dir,
            install_dir=install_dir,
            executable_name=f"{project_name}.exe",
            lean=lean,
            env=env,
            dry_run=dry_run,
        )
    if sys.platform == "darwin":
        return deploy_macos_qt(
            qt_dir=qt_dir,
            install_dir=install_dir,
            app_bundle_name=f"{project_name}.app",
            env=env,
            dry_run=dry_run,
        )
    print("Qt deploy skipped: no platform deploy step configured.")
    return 0


def add_common_args(parser: argparse.ArgumentParser, *, include_build_dir: bool = True) -> None:
    parser.add_argument("--preset")
    parser.add_argument("--kit")
    parser.add_argument("--qt-dir", type=Path)
    if include_build_dir:
        parser.add_argument("--build-dir", type=Path)
    parser.add_argument("--define", action="append", default=[], metavar="KEY=VALUE")
    parser.add_argument("--dry-run", action="store_true")


def _quote(value: str) -> str:
    if not value or any(ch.isspace() for ch in value):
        return f'"{value}"'
    return value


def vsdevcmd_shell_command(vsdevcmd: Path, arch: str) -> str:
    return f'"{vsdevcmd}" -arch={arch} -host_arch=x64 >nul && set'


def _non_ui_preset_name(preset: str) -> str:
    return preset if preset.endswith("-non-ui") else f"{preset}-non-ui"


def _arch_from_qt_preset_hint(preset: str) -> str:
    return "x86" if "x86" in preset.lower() else "x64"


def _write_qt_conf(install_dir: Path) -> None:
    nested = install_dir / "bin" / "qt.conf"
    root = install_dir / "qt.conf"
    if nested.exists():
        shutil.move(str(nested), str(root))
    root.write_text("[Paths]\nPrefix=.\nPlugins=plugins\nTranslations=i18n\n", encoding="ascii")


def _flatten_bin_dlls(install_dir: Path) -> None:
    bin_dir = install_dir / "bin"
    if not bin_dir.exists():
        return
    for dll in bin_dir.glob("*.dll"):
        shutil.move(str(dll), str(install_dir / dll.name))
    try:
        next(bin_dir.iterdir())
    except StopIteration:
        bin_dir.rmdir()
