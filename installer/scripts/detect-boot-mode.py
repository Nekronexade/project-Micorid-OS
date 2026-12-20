#!/usr/bin/env python3
"""Report whether the current Linux environment was booted with UEFI or BIOS.

This is a read-only preflight check. It does not install or configure a bootloader.
"""
from __future__ import annotations

import argparse
from pathlib import Path


def detect_boot_mode(sys_root: Path = Path("/sys")) -> str:
    """Return 'uefi', 'bios', or 'unknown' based on the supplied sysfs root."""
    firmware_path = sys_root / "firmware"
    if not firmware_path.is_dir():
        return "unknown"

    efi_path = firmware_path / "efi"
    if efi_path.is_dir():
        return "uefi"

    # Only report BIOS when sysfs is present and its firmware directory exists.
    # Missing/inaccessible sysfs must not be mistaken for a BIOS boot.
    return "bios"


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Read-only check of the current system's firmware boot mode."
    )
    parser.add_argument(
        "--sys-root",
        type=Path,
        default=Path("/sys"),
        help="sysfs root to inspect (primarily useful for automated tests)",
    )
    args = parser.parse_args()

    mode = detect_boot_mode(args.sys_root)
    labels = {
        "uefi": "UEFI",
        "bios": "Legacy BIOS",
        "unknown": "Unknown (sysfs firmware information is unavailable)",
    }
    print(f"Firmware boot mode: {labels[mode]}")
    if mode == "unknown":
        print("This check cannot determine the boot mode in the current environment.")
    print("No bootloader or disk settings were changed.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
