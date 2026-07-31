from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

try:
    from .common import BUILD_TYPES, build_type_suffix, cmake_config_name, load_local_kits, repo_root
except ImportError:
    from common import BUILD_TYPES, build_type_suffix, cmake_config_name, load_local_kits, repo_root


def generate_user_presets(kits: dict) -> dict:
    configure_presets: list[dict] = []
    build_presets: list[dict] = []
    test_presets: list[dict] = []

    for kit_name in sorted(kits):
        kit = kits[kit_name]
        qt_dir = kit.get("qtDir")
        if not qt_dir:
            raise SystemExit(f"Error: kit missing qtDir: {kit_name}")
        for build_type in _kit_build_types(kit):
            suffix = build_type_suffix(build_type)
            preset_name = f"{kit_name}-{suffix}"
            configure_presets.append(
                {
                    "name": preset_name,
                    "inherits": ["qtapp-base", f"qtapp-{suffix}"],
                    "displayName": _display_name(kit_name, build_type),
                    "binaryDir": f"${{sourceDir}}/build/{kit_name}-{build_type}",
                    "cacheVariables": {
                        "CMAKE_PREFIX_PATH": qt_dir,
                        "CMAKE_EXPORT_COMPILE_COMMANDS": "ON",
                        "APP_LOG_OWN_CONSOLE": _own_console_value(build_type),
                    },
                }
            )
            build_presets.append(
                {
                    "name": preset_name,
                    "configurePreset": preset_name,
                }
            )
            test_presets.append(_test_preset(preset_name, non_ui=False))
            test_presets.append(_test_preset(preset_name, non_ui=True))

    return {
        "version": 5,
        "configurePresets": configure_presets,
        "buildPresets": build_presets,
        "testPresets": test_presets,
    }


def write_user_presets(root: Path, presets: dict) -> Path:
    path = root / "CMakeUserPresets.json"
    path.write_text(json.dumps(presets, indent=2) + "\n", encoding="utf-8")
    return path


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Generate local CMakeUserPresets.json from tools/kits.local.json.")
    parser.add_argument("command", choices=("generate",))
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args(argv)

    root = repo_root()
    presets = generate_user_presets(load_local_kits(root))
    if args.dry_run:
        print(json.dumps(presets, indent=2))
        return 0
    path = write_user_presets(root, presets)
    print(f"Wrote {path}")
    return 0


def _kit_build_types(kit: dict) -> list[str]:
    return [cmake_config_name(item) for item in kit.get("buildTypes", BUILD_TYPES.values())]


def _display_name(kit_name: str, build_type: str) -> str:
    return f"{kit_name} {build_type}"


def _own_console_value(build_type: str) -> str:
    return "OFF" if build_type in ("Release", "MinSizeRel") else "ON"


def _test_preset(configure_preset: str, *, non_ui: bool) -> dict:
    name = f"{configure_preset}-non-ui" if non_ui else configure_preset
    preset = {
        "name": name,
        "configurePreset": configure_preset,
        "output": {
            "outputOnFailure": True,
        },
    }
    if non_ui:
        preset["filter"] = {
            "exclude": {
                "label": "^ui$",
            }
        }
    return preset


if __name__ == "__main__":
    sys.exit(main())
