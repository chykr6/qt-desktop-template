import argparse
import tempfile
import unittest
from pathlib import Path

from tools.common import (
    cmake_configure_args,
    load_configure_binary_dir,
    parse_project_name,
    parse_project_version,
)
from tools.presets import generate_user_presets
from tools.release import package_app_name, package_display_name, release_package_stem


class PythonToolsTest(unittest.TestCase):
    def test_cmake_configure_args_forward_defines(self):
        args = cmake_configure_args(
            preset="qt5-x64-debug",
            qt_dir=Path("C:/Qt/5.15.2/msvc2019_64"),
            defines=["APP_PRODUCT_SOURCE_DIR=app/example_app"],
        )
        self.assertIn("-DAPP_PRODUCT_SOURCE_DIR=app/example_app", args)

    def test_parse_project_metadata(self):
        cmake = "project(example_app VERSION 1.2.3 LANGUAGES CXX)\n"
        self.assertEqual(parse_project_name(cmake), "example_app")
        self.assertEqual(parse_project_version(cmake), "1.2.3")

    def test_package_names_are_generic(self):
        self.assertEqual(package_app_name("example_app"), "ExampleApp")
        self.assertEqual(package_display_name("example_app"), "Example App")
        self.assertEqual(release_package_stem("example_app", "1.2.3", "x64"), "ExampleApp-1.2.3-x64")

    def test_generated_presets_cover_all_build_types(self):
        presets = generate_user_presets(
            {
                "qt6_x64": {
                    "qtver": "qt6_8_3",
                    "qtDir": "C:/Qt/6.8.3/msvc2022_64",
                    "arch": "x64",
                    "buildTypes": ["Debug", "Release", "RelWithDebInfo", "MinSizeRel"],
                }
            }
        )
        names = {item["name"] for item in presets["configurePresets"]}
        self.assertEqual(
            names,
            {"qt6_x64-debug", "qt6_x64-release", "qt6_x64-relwithdebinfo", "qt6_x64-minsizerel"},
        )

    def test_load_configure_binary_dir_expands_source_dir(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            (root / "CMakePresets.json").write_text(
                '{"version": 5, "configurePresets": [{"name": "debug", "binaryDir": "${sourceDir}/build/debug"}]}',
                encoding="utf-8",
            )
            self.assertEqual(load_configure_binary_dir(root, "debug"), root / "build" / "debug")


if __name__ == "__main__":
    unittest.main()
