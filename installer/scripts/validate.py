#!/usr/bin/env python3
"""Validate the Micorid installer foundation without running an installer."""
from __future__ import annotations

import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
INSTALLER = ROOT / "installer"
ERRORS: list[str] = []


def require(condition: bool, message: str) -> None:
    if not condition:
        ERRORS.append(message)


def main() -> int:
    metadata_path = INSTALLER / "metadata.json"
    try:
        metadata = json.loads(metadata_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"Cannot read installer metadata: {exc}", file=sys.stderr)
        return 1

    require(metadata.get("project") == "Micorid OS", "Project name must be Micorid OS.")
    require(metadata.get("component") == "installer", "Component must be installer.")
    require(metadata.get("baseDistribution") == "Debian 13 (Trixie)", "Base distribution must be Debian 13 Trixie.")
    require(metadata.get("framework") == "Calamares", "Installer framework must be Calamares.")
    require(metadata.get("frameworkVersion") == "3.3.14-1", "Initial Calamares package version must be recorded.")
    require(metadata.get("configurationDestination") == "/etc/calamares", "Configuration must be distribution-owned under /etc/calamares.")
    require(metadata.get("installerEnabled") is False, "Installer must remain disabled until live-VM validation.")
    require(metadata.get("diskOperationsImplemented") is False, "Disk operations must not be claimed as implemented.")
    require(metadata.get("firmwareModeDetectionImplemented") is True, "Read-only firmware mode detection must be recorded as implemented.")
    require(metadata.get("uefiInstallationImplemented") is False, "UEFI installation must not be claimed as implemented.")
    require(metadata.get("userCreationImplemented") is False, "User creation must not be claimed as implemented.")
    require(metadata.get("isoIntegrationImplemented") is False, "ISO integration must not be claimed as implemented.")
    require(metadata.get("testingPolicy") == "disposable-virtual-machine-only", "Early installation tests must use disposable virtual machines.")

    for relative in ("README.md", "docs/ARCHITECTURE.md", "config/README.md", "scripts/detect-boot-mode.py", "tests/test_detect_boot_mode.py", "module-audit.json", "scripts/audit-calamares-modules.py", "tests/test_module_audit.py"):
        require((INSTALLER / relative).is_file(), f"Missing installer documentation: {relative}")

    audit_path = INSTALLER / "module-audit.json"
    try:
        audit = json.loads(audit_path.read_text(encoding="utf-8"))
        require(audit.get("framework") == "Calamares", "Module audit must target Calamares.")
        require(audit.get("targetDistribution") == "Debian 13 (Trixie)", "Module audit must target Debian 13 Trixie.")
        require(bool(audit.get("requiredModules")), "Module audit must list required module IDs.")
        policy = audit.get("modulePolicy", {})
        require(policy.get("configurationEnabled") is False, "Module audit must not enable installer configuration.")
        require(policy.get("diskOperationsEnabled") is False, "Module audit must not enable disk operations.")
        require(policy.get("bootloaderInstallationEnabled") is False, "Module audit must not enable bootloader installation.")
    except (OSError, json.JSONDecodeError) as exc:
        require(False, f"Cannot read Calamares module audit manifest: {exc}")

    # An active settings file would make this foundation look deployable before
    # its module sequence and destructive operations have been reviewed.
    require(not (INSTALLER / "config/settings.conf").exists(), "Do not add an active Calamares settings.conf before module review.")

    if ERRORS:
        print("Micorid installer foundation validation failed:")
        for error in ERRORS:
            print(f"- {error}")
        return 1

    print("Micorid installer foundation validated.")
    print("This check does not launch Calamares or test disk, account, bootloader, or installation operations.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
