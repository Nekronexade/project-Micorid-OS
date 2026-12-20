#!/usr/bin/env python3
"""Copy Micorid's Calamares branding into a disposable package staging root."""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import shutil
import sys

INSTALLER = Path(__file__).resolve().parents[1]
DEFAULT_MANIFEST = INSTALLER / "package" / "branding-files.json"
SOURCE_ROOT = INSTALLER
ALLOWED_SOURCE_PREFIX = Path("config/branding/micorid-horizon")
ALLOWED_DESTINATION_PREFIX = Path("etc/calamares/branding/micorid-horizon")


def safe_relative_path(value: object, label: str) -> Path:
    if not isinstance(value, str) or not value:
        raise ValueError(f"{label} must be a non-empty relative path.")
    path = Path(value)
    if path.is_absolute() or ".." in path.parts or not path.parts:
        raise ValueError(f"{label} must stay inside its allowed directory.")
    return path


def load_plan(manifest_path: Path) -> dict:
    try:
        plan = json.loads(manifest_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        raise ValueError(f"Cannot read branding staging manifest: {exc}") from exc
    if not isinstance(plan, dict):
        raise ValueError("Branding staging manifest must be a JSON object.")
    if plan.get("component") != "micorid-horizon":
        raise ValueError("Unexpected branding component name.")
    if plan.get("status") != "staging-only":
        raise ValueError("Branding staging plan must remain staging-only.")
    activation = plan.get("activation", {})
    if not isinstance(activation, dict) or activation.get("enabled") is not False:
        raise ValueError("Branding activation must remain disabled.")
    if activation.get("installerEnabled") is not False:
        raise ValueError("Installer activation must remain disabled.")
    entries = plan.get("files")
    if not isinstance(entries, list) or not entries:
        raise ValueError("Branding staging manifest must list files.")
    return plan


def stage_branding(output_root: Path, manifest_path: Path = DEFAULT_MANIFEST, force: bool = False) -> list[Path]:
    plan = load_plan(manifest_path)
    output_root = output_root.resolve()
    operations: list[tuple[Path, Path]] = []

    for entry in plan["files"]:
        if not isinstance(entry, dict):
            raise ValueError("Each branding file entry must be an object.")
        source_rel = safe_relative_path(entry.get("source"), "Source path")
        destination_rel = safe_relative_path(entry.get("destination"), "Destination path")
        if source_rel.parts[:len(ALLOWED_SOURCE_PREFIX.parts)] != ALLOWED_SOURCE_PREFIX.parts:
            raise ValueError("Source path is outside the Micorid Horizon branding directory.")
        if destination_rel.parts[:len(ALLOWED_DESTINATION_PREFIX.parts)] != ALLOWED_DESTINATION_PREFIX.parts:
            raise ValueError("Destination path is outside the Micorid Calamares branding directory.")

        source = (SOURCE_ROOT / source_rel).resolve()
        if not source.is_relative_to(SOURCE_ROOT.resolve()) or not source.is_file():
            raise ValueError(f"Branding source file is missing or outside the source tree: {source_rel}")
        destination = (output_root / destination_rel).resolve()
        if not destination.is_relative_to(output_root):
            raise ValueError("Destination path escapes the supplied staging root.")
        operations.append((source, destination))

    existing = [destination for _, destination in operations if destination.exists()]
    if existing and not force:
        names = ", ".join(str(path.relative_to(output_root)) for path in existing)
        raise FileExistsError(f"Refusing to overwrite staged files: {names}. Use --force to replace them.")

    # Validate every entry before creating or copying anything, avoiding partial staging.
    for source, destination in operations:
        destination.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, destination)

    return [destination for _, destination in operations]


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Stage Micorid Horizon Calamares branding inside a disposable build directory."
    )
    parser.add_argument("--output-root", required=True, type=Path,
                        help="Build/package root. Files are copied below this directory, never to the live system.")
    parser.add_argument("--manifest", type=Path, default=DEFAULT_MANIFEST,
                        help="Optional branding staging manifest.")
    parser.add_argument("--force", action="store_true",
                        help="Allow replacing files already present in the staging directory.")
    args = parser.parse_args()

    try:
        staged = stage_branding(args.output_root, args.manifest, args.force)
    except (ValueError, FileExistsError) as exc:
        print(f"Branding staging failed: {exc}", file=sys.stderr)
        return 1

    print(f"Staged {len(staged)} Micorid Horizon branding files under {args.output_root.resolve()}.")
    print("No live system files were changed and Calamares remains inactive.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
