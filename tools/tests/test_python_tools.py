import shutil
import unittest
from pathlib import Path

from tools.common import (
    cmake_configure_args,
    load_configure_binary_dir,
    parse_project_name,
    parse_project_version,
    repo_root,
)
from tools.presets import generate_user_presets
from tools.release import (
    nsis_setup_args,
    package_app_name,
    package_display_name,
    release_package_stem,
)
from tools.scaffold import (
    build_replacements,
    copy_product_tree,
    validate_product_name,
)


def fixture_dir(name: str) -> Path:
    root = repo_root() / "build" / "test-tmp" / name
    shutil.rmtree(root, ignore_errors=True)
    root.mkdir(parents=True, exist_ok=True)
    return root


class PythonToolsTest(unittest.TestCase):
    def test_cmake_configure_args_forward_defines(self):
        args = cmake_configure_args(
            preset="qt5-x64-debug",
            qt_dir=Path("C:/Qt/5.15.2/msvc2019_64"),
            defines=["APP_PRODUCT_DIR=app/example_app"],
        )
        self.assertIn("-DAPP_PRODUCT_DIR=app/example_app", args)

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

    def test_nsis_setup_args_file_assoc_optional(self):
        common = dict(
            makensis=Path("makensis"),
            template_path=Path("tools/installer/portable_setup.nsi"),
            source_dir=Path("release/staging/app"),
            output_path=Path("release/app-1.0.0-x64-Setup.exe"),
            project_name="example_app",
            version="1.0.0",
            arch="x64",
            executable_name="example_app.exe",
        )
        args = nsis_setup_args(**common)
        self.assertIn("/DFILE_ASSOC_EXT=", args)
        args_with_assoc = nsis_setup_args(**common, file_assoc_ext=".myapp")
        self.assertIn("/DFILE_ASSOC_EXT=.myapp", args_with_assoc)

    def test_load_configure_binary_dir_expands_source_dir(self):
        # Use a fixed fixture dir under the ignored build/ tree instead of
        # tempfile.mkdtemp: mkdtemp creates 0o700 dirs that some sandboxed
        # Windows environments refuse to write into.
        root = fixture_dir("presets-fixture")
        try:
            (root / "CMakePresets.json").write_text(
                '{"version": 5, "configurePresets": [{"name": "debug", "binaryDir": "${sourceDir}/build/debug"}]}',
                encoding="utf-8",
            )
            self.assertEqual(load_configure_binary_dir(root, "debug"), root / "build" / "debug")
        finally:
            shutil.rmtree(root, ignore_errors=True)

    def test_scaffold_rejects_invalid_product_names(self):
        for invalid in ("MyApp", "my-app", "my app", "1my_app", "my_app!"):
            with self.assertRaises(SystemExit):
                validate_product_name(invalid)
        self.assertEqual(validate_product_name("my_app"), "my_app")

    def test_scaffold_copies_and_replaces_product_tree(self):
        source_dir = repo_root() / "app" / "template_app"
        target_dir = fixture_dir("scaffold-out") / "app" / "example_app"
        replacements = build_replacements(
            source_token="template_app",
            product="example_app",
            display_name="Example App",
            org_name="Example Org",
            org_domain="example.org",
            config_prefix="example_app",
        )
        created = copy_product_tree(source_dir=source_dir, target_dir=target_dir, replacements=replacements)

        self.assertTrue((target_dir / "CMakeLists.txt").exists())
        self.assertTrue((target_dir / "main.cpp").exists())
        self.assertTrue((target_dir / "app_shell" / "main_window.cpp").exists())
        self.assertTrue((target_dir / "product" / "about" / "about_dialog.cpp").exists())
        self.assertTrue((target_dir / "resources" / "resources.qrc").exists())
        self.assertTrue((target_dir / "translations" / "example_app_zh-CN.ts").exists())
        self.assertTrue((target_dir / "ProductOptions.cmake").exists())
        self.assertTrue((target_dir / "tests" / "CMakeLists.txt").exists())
        self.assertTrue((target_dir / "tests" / "test_example_app_preferences.cpp").exists())
        self.assertFalse(any("__pycache__" in part for path in created for part in path.parts))

        options = (target_dir / "ProductOptions.cmake").read_text(encoding="utf-8")
        self.assertIn('set(APP_DISPLAY_NAME "Example App")', options)
        self.assertIn('set(APP_ORGANIZATION_NAME "Example Org")', options)
        self.assertIn('set(APP_ORGANIZATION_DOMAIN "example.org")', options)
        self.assertIn('set(APP_CONFIG_FILE_NAME "example_app.ini")', options)
        self.assertIn('set(APP_TRANSLATION_PREFIX "example_app")', options)

        header = (target_dir / "product" / "about" / "about_dialog.h").read_text(encoding="utf-8")
        self.assertIn("EXAMPLE_APP_ABOUT_DIALOG_H", header)

        for path in created:
            if path.suffix in {".cpp", ".h", ".cmake", ".qrc", ".ts", ".qss", ".rc", ".txt", ".md"}:
                content = path.read_text(encoding="utf-8")
                self.assertNotIn("template_app", content, f"leftover token in {path}")


if __name__ == "__main__":
    unittest.main()
