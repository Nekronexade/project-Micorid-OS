#!/usr/bin/env python3
"""Check that the experimental live image stays separate from the installer."""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ISO = ROOT / "iso"
ERRORS: list[str] = []


def error(message: str) -> None:
    ERRORS.append(message)


def read_packages(path: Path) -> set[str]:
    if not path.is_file():
        error(f"Missing package list: {path.relative_to(ROOT)}")
        return set()
    packages: set[str] = set()
    for raw in path.read_text(encoding="utf-8").splitlines():
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        packages.update(line.split())
    return packages


def main() -> int:
    base = read_packages(ISO / "config/package-lists/base.list.chroot")
    apps = read_packages(ISO / "config/package-lists/micorid-applications.list.chroot")
    required = {
        "live-boot", "live-config", "live-config-systemd", "user-setup", "plasma-desktop",
        "plasma-workspace", "kwin-wayland", "sddm", "network-manager",
        "firefox-esr", "dolphin", "packagekit", "libpackagekitqt6-1",
        "vlc-plugin-qt", "libkf6kcmutils-bin",
    }
    missing = sorted(required - base - apps)
    if missing:
        error("Missing required live-image packages: " + ", ".join(missing))

    forbidden = {"calamares", "debian-installer-launcher", "live-installer", "partman"}
    present = sorted(forbidden & (base | apps))
    if present:
        error("Installer packages must not be included in the live-only image: " + ", ".join(present))

    includes = ISO / "config/includes.chroot"
    if not (includes / "etc/micorid-release").is_file():
        error("Missing experimental release marker.")
    if not (includes / "usr/share/applications/org.micorid.store.desktop").is_file():
        error("Missing Micorid Store desktop launcher.")
    if not (includes / "etc/skel/.config/kdeglobals").is_file():
        error("Missing safe KDE user defaults.")

    # A live user alone does not guarantee that SDDM opens the desktop.
    # Keep an explicit autologin config in the image and validate it so a
    # future build cannot regress to an unusable graphical login prompt.
    autologin = includes / "etc/sddm.conf.d/99-micorid-live-autologin.conf"
    if not autologin.is_file():
        error("Missing SDDM live-session autologin configuration.")
    else:
        settings = autologin.read_text(encoding="utf-8")
        for setting in ("[Autologin]", "User=micorid", "Session=plasma.desktop"):
            if setting not in settings:
                error(f"SDDM live-session autologin is missing {setting!r}.")

    # Keep the QEMU guest-side smoke test in source control. The workflow
    # stages these files into the live filesystem before building the ISO.
    qemu_test_files = (
        ISO / "tests/qemu/guest/micorid-qemu-bootcheck",
        ISO / "tests/qemu/guest/micorid-qemu-bootcheck.service",
        ISO / "tests/qemu/guest/micorid-qemu-appcheck",
        ISO / "tests/qemu/boot-test.sh",
        ISO / "scripts/verify-live-desktop.hook.chroot",
    )
    for path in qemu_test_files:
        if not path.is_file():
            error(f"Missing QEMU live-boot test component: {path.relative_to(ROOT)}")

    profile = ROOT / "applications/package-profile.json"
    try:
        data = json.loads(profile.read_text(encoding="utf-8"))
        if data.get("base_distribution") != "Debian 13 (Trixie)":
            error("Application profile does not target Debian 13 (Trixie).")
    except (OSError, json.JSONDecodeError) as exc:
        error(f"Cannot read application package profile: {exc}")

    metadata_path = ISO / "metadata.json"
    try:
        metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
        for key in ("installer_enabled", "calamares_enabled", "custom_sddm_enabled", "custom_grub_enabled", "custom_plymouth_enabled"):
            if metadata.get(key) is not False:
                error(f"metadata must explicitly keep {key}=false")
        for key in ("live_user_setup_enabled", "sddm_autologin_enabled", "qemu_boot_test_enabled"):
            if metadata.get(key) is not True:
                error(f"metadata must explicitly set {key}=true")
    except (OSError, json.JSONDecodeError) as exc:
        error(f"Cannot read ISO metadata: {exc}")

    for path in (ISO / "config/package-lists").glob("*.list.chroot"):
        for package in read_packages(path):
            if not re.fullmatch(r"[a-z0-9][a-z0-9+.-]*", package):
                error(f"Invalid package token {package!r} in {path.relative_to(ROOT)}")

    if ERRORS:
        print("Micorid live ISO validation failed:")
        for item in ERRORS:
            print(f"- {item}")
        return 1
    print(f"Validated {len(base)} base packages and {len(apps)} profile packages.")
    print("Live user setup and SDDM autologin are configured; QEMU runtime smoke test is available.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
