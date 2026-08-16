from __future__ import annotations

import argparse
import re
import shutil
import sys
from pathlib import Path

try:
    from .common import repo_root
    from .release import package_display_name
except ImportError:
    from common import repo_root
    from release import package_display_name

PRODUCT_NAME_RE = re.compile(r"^[a-z][a-z0-9_]*$")

TEXT_EXTENSIONS = {".cpp", ".h", ".hpp", ".txt", ".qrc", ".qss", ".ts", ".cmake", ".md", ".json", ".nsi", ".rc", ".py", ".svg"}
SKIP_DIR_NAMES = {"__pycache__"}
SKIP_SUFFIXES = {".pyc", ".qm"}


def validate_product_name(product: str) -> str:
    if not PRODUCT_NAME_RE.match(product):
        raise SystemExit(
            "Error: product name must be lowercase snake_case, for example: my_app"
        )
    return product


def build_replacements(
    *,
    source_token: str,
    product: str,
    display_name: str,
    org_name: str,
    org_domain: str,
    config_prefix: str,
    config_prefix_old: str = "qt_desktop_template",
) -> list[tuple[str, str]]:
    # Longer tokens first so overlapping names replace cleanly.
    return [
        (source_token.upper(), product.upper()),
        (source_token, product),
        (config_prefix_old, config_prefix),
        ("Qt Desktop Template", display_name),
        ("Example Organization", org_name),
        ("example.org", org_domain),
    ]


def apply_replacements(text: str, replacements: list[tuple[str, str]]) -> str:
    for old, new in replacements:
        text = text.replace(old, new)
    return text


def replace_path_tokens(rel_path: Path, replacements: list[tuple[str, str]]) -> Path:
    return Path(*[apply_replacements(part, replacements) for part in rel_path.parts])


def is_text_file(path: Path) -> bool:
    if path.suffix in TEXT_EXTENSIONS or path.name == "CMakeLists.txt":
        return True
    if path.suffix:
        return False
    try:
        sample = path.read_bytes()[:8192]
        if b"\0" in sample:
            return False
        sample.decode("utf-8")
        return True
    except UnicodeDecodeError:
        return False
    except OSError:
        return False


def copy_product_tree(
    *,
    source_dir: Path,
    target_dir: Path,
    replacements: list[tuple[str, str]],
) -> list[Path]:
    if not source_dir.is_dir():
        raise SystemExit(f"Error: source product directory not found: {source_dir}")
    created: list[Path] = []
    for source_path in sorted(source_dir.rglob("*")):
        if source_path.is_dir():
            continue
        rel = source_path.relative_to(source_dir)
        if any(part in SKIP_DIR_NAMES for part in rel.parts) or source_path.suffix in SKIP_SUFFIXES:
            continue
        target = target_dir / replace_path_tokens(rel, replacements)
        target.parent.mkdir(parents=True, exist_ok=True)
        if is_text_file(source_path):
            text = source_path.read_text(encoding="utf-8")
            target.write_text(apply_replacements(text, replacements), encoding="utf-8")
        else:
            shutil.copy2(source_path, target)
        created.append(target)
    return created


def verify_no_source_token(text_files: list[Path], source_token: str) -> None:
    for path in text_files:
        content = path.read_text(encoding="utf-8")
        if source_token in content:
            raise SystemExit(
                f"Error: source token '{source_token}' still present in generated file: {path}"
            )


def new_product(args: argparse.Namespace) -> int:
    product = validate_product_name(args.product)
    root = repo_root()
    source_dir = (root / args.source).resolve()
    target_dir = root / "app" / product
    if target_dir.exists() and any(target_dir.iterdir()) and not args.force:
        raise SystemExit(f"Error: target product directory already exists: {target_dir}")

    display_name = args.display_name or package_display_name(product)
    config_prefix = args.config_prefix or product
    replacements = build_replacements(
        source_token=source_dir.name,
        product=product,
        display_name=display_name,
        org_name=args.org_name,
        org_domain=args.org_domain,
        config_prefix=config_prefix,
    )

    if args.dry_run:
        print(f"Would create: {target_dir}")
        print(f"  display name: {display_name}")
        print(f"  org name: {args.org_name}")
        print(f"  org domain: {args.org_domain}")
        print(f"  config/translation prefix: {config_prefix}")
        print(f"  replacements: {replacements}")
        return 0

    if args.force and target_dir.exists():
        shutil.rmtree(target_dir)
    created = copy_product_tree(source_dir=source_dir, target_dir=target_dir, replacements=replacements)
    text_files = [path for path in created if is_text_file(path)]
    verify_no_source_token(text_files, source_dir.name)

    print(f"Created product: {target_dir.relative_to(root)}")
    print(f"  {len(created)} files copied")
    print()
    print("Next steps:")
    print(f"  1. Edit {target_dir.relative_to(root).as_posix()}/ProductOptions.cmake to review product identity.")
    print("  2. Optionally update the version in the root CMakeLists.txt project(...) call.")
    print("  3. Configure a local kit and regenerate presets:")
    print("       python tools\\presets.py generate")
    print(f"  4. Build and test this product:")
    print(f"       python tools\\build.py --kit <kit>-debug --define APP_PRODUCT_DIR=app/{product}")
    print("  5. Run translations build after editing .ts files:")
    print("       python tools\\build_translations.py --kit <kit>")
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Scaffold a new product application from a template product directory."
    )
    subparsers = parser.add_subparsers(dest="command", required=True)

    new_parser = subparsers.add_parser("new", help="Create a new product directory")
    new_parser.add_argument("product", help="New product name in lowercase snake_case, for example my_app")
    new_parser.add_argument("--display-name", help="Human-readable application name (default: derived from product)")
    new_parser.add_argument("--org-name", default="Example Organization")
    new_parser.add_argument("--org-domain", default="example.org")
    new_parser.add_argument("--config-prefix", help="Config file / translation prefix (default: product name)")
    new_parser.add_argument("--source", default="app/template_app", help="Source product directory (default: app/template_app)")
    new_parser.add_argument("--force", action="store_true", help="Replace an existing target directory")
    new_parser.add_argument("--dry-run", action="store_true", help="Only print what would be created")
    args = parser.parse_args(argv)

    if args.command == "new":
        return new_product(args)
    raise SystemExit(f"Error: unknown command: {args.command}")


if __name__ == "__main__":
    sys.exit(main())
