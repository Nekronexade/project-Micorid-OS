#!/usr/bin/env python3
"""Inspect the installed Debian Calamares package without launching it."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
MANIFEST = ROOT / "installer/module-audit.json"
PLUGIN_PATTERN = re.compile(r"libcalamares_(?:viewmodule|jobmodule)_([A-Za-z0-9_]+)\\.so$")


def parse_module_names(package_paths: list[str]) -> set[str]:
    """Extract module IDs from module descriptors and compiled plugin files.

    Calamares modules are not all compiled shared libraries. Debian also ships
    Python modules whose module identity is represented by module.desc.
    """
    found: set[str] = set()
    for item in package_paths:
        path = Path(item)
        parts = path.parts
        if path.name == "module.desc" and len(parts) >= 3 and parts[-3] == "modules":
            found.add(parts[-2])
            continue
        match = PLUGIN_PATTERN.search(path.name)
        if match:
            found.add(match.group(1))
    return found


def inspect_package() -> tuple[str, set[str]]:
    version_result = subprocess.run(
        ["dpkg-query", "-W", "-f=${Version}", "calamares"],
        check=True, capture_output=True, text=True,
    )
    files_result = subprocess.run(
        ["dpkg-query", "-L", "calamares"],
        check=True, capture_output=True, text=True,
    )
    return version_result.stdout.strip(), parse_module_names(files_result.stdout.splitlines())


def main() -> int:
    parser = argparse.ArgumentParser(
        description="List and check Calamares modules installed by Debian's package."
    )
    parser.add_argument(
        "--manifest", type=Path, default=MANIFEST,
        help="module audit manifest (defaults to the repository manifest)",
    )
    parser.add_argument(
        "--report-only", action="store_true",
        help="print discovered package information without enforcing required modules",
    )
    args = parser.parse_args()

    try:
        manifest = json.loads(args.manifest.read_text(encoding="utf-8"))
        version, modules = inspect_package()
    except (OSError, json.JSONDecodeError, subprocess.CalledProcessError) as exc:
        print(f"Calamares package audit could not run: {exc}", file=sys.stderr)
        return 2

    expected_version = manifest["expectedVersion"]
    required = set(manifest["requiredModules"])
    missing = sorted(required - modules)

    print(f"Calamares package version: {version}")
    print(f"Expected Debian baseline: {expected_version}")
    print(f"Discovered module IDs ({len(modules)}):")
    for name in sorted(modules):
        print(f"  - {name}")

    if version != expected_version:
        print("WARNING: installed package version differs from the recorded baseline.")
    if missing:
        print("Missing required module IDs:")
        for name in missing:
            print(f"  - {name}")
    else:
        print("All required module IDs are present.")

    print("This audit only inventories installed module descriptors and plugin files.")
    print("It does not launch Calamares, validate module configuration, or perform installation work.")

    if args.report_only:
        return 0
    return 1 if missing else 0


if __name__ == "__main__":
    raise SystemExit(main())
