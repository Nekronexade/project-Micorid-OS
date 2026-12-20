#!/usr/bin/env python3
"""Build an inactive Micorid Horizon Calamares branding .deb in an output directory."""
from __future__ import annotations

import argparse
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
INSTALLER = ROOT / "installer"
STAGER = INSTALLER / "scripts" / "stage-branding.py"
CONTROL_TEMPLATE = INSTALLER / "package" / "control"
PACKAGE_NAME = "micorid-calamares-branding"
PACKAGE_VERSION = "0.1.0"
DEFAULT_OUTPUT_DIR = ROOT / "dist"


def build_package(output_dir: Path, force: bool = False) -> Path:
    """Build the package without installing it or changing the host system."""
    dpkg_deb = shutil.which("dpkg-deb")
    if not dpkg_deb:
        raise RuntimeError("dpkg-deb is required. Install Debian's dpkg-dev package in the build environment.")

    if not STAGER.is_file() or not CONTROL_TEMPLATE.is_file():
        raise RuntimeError("Branding staging script or Debian control template is missing.")

    output_dir = output_dir.resolve()
    output_dir.mkdir(parents=True, exist_ok=True)
    output_path = output_dir / f"{PACKAGE_NAME}_{PACKAGE_VERSION}_all.deb"
    if output_path.exists():
        if not force:
            raise FileExistsError(f"Refusing to overwrite {output_path}. Use --force to replace it.")
        output_path.unlink()

    with tempfile.TemporaryDirectory(prefix="micorid-branding-package-") as temporary:
        package_root = Path(temporary) / "package-root"
        package_root.mkdir()
        subprocess.run(
            [sys.executable, str(STAGER), "--output-root", str(package_root)],
            check=True,
        )
        debian_dir = package_root / "DEBIAN"
        debian_dir.mkdir()
        shutil.copyfile(CONTROL_TEMPLATE, debian_dir / "control")

        # The package contains data files only. No maintainer scripts, services,
        # triggers, installer launcher, or active Calamares settings are added.
        subprocess.run(
            [dpkg_deb, "--build", "--root-owner-group", str(package_root), str(output_path)],
            check=True,
        )

    if not output_path.is_file() or output_path.stat().st_size == 0:
        raise RuntimeError("dpkg-deb did not produce a non-empty package.")
    return output_path


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Build the inactive Micorid Horizon Calamares branding .deb."
    )
    parser.add_argument(
        "--output-dir", type=Path, default=DEFAULT_OUTPUT_DIR,
        help="Directory for the .deb file (default: repository dist/).",
    )
    parser.add_argument(
        "--force", action="store_true",
        help="Replace this exact package output if it already exists.",
    )
    args = parser.parse_args()

    try:
        package = build_package(args.output_dir, args.force)
    except (FileExistsError, RuntimeError, OSError, subprocess.CalledProcessError) as exc:
        print(f"Branding package build failed: {exc}", file=sys.stderr)
        return 1

    print(f"Built package: {package}")
    print("The package was not installed. Calamares and its branding remain inactive.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
