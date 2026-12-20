#!/usr/bin/env python3
"""Validate the Micorid installer foundation without running an installer."""
from __future__ import annotations

import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[2]
INSTALLER = ROOT / "installer"
CONFIG = INSTALLER / "config"
BRANDING = CONFIG / "branding" / "micorid-horizon"
ERRORS: list[str] = []


def require(condition: bool, message: str) -> None:
    if not condition:
        ERRORS.append(message)


def read_json(path: Path, description: str) -> dict:
    try:
        value = json.loads(path.read_text(encoding="utf-8"))
        require(isinstance(value, dict), f"{description} must contain a JSON object.")
        return value if isinstance(value, dict) else {}
    except (OSError, json.JSONDecodeError) as exc:
        require(False, f"Cannot read {description}: {exc}")
        return {}


def main() -> int:
    metadata = read_json(INSTALLER / "metadata.json", "installer metadata")

    require(metadata.get("project") == "Micorid OS", "Project name must be Micorid OS.")
    require(metadata.get("component") == "installer", "Component must be installer.")
    require(metadata.get("baseDistribution") == "Debian 13 (Trixie)", "Base distribution must be Debian 13 Trixie.")
    require(metadata.get("framework") == "Calamares", "Installer framework must be Calamares.")
    require(metadata.get("frameworkVersion") == "3.3.14-1", "Initial Calamares package version must be recorded.")
    require(metadata.get("configurationDestination") == "/etc/calamares", "Configuration must be distribution-owned under /etc/calamares.")
    require(metadata.get("installerEnabled") is False, "Installer must remain disabled until live-VM validation.")
    require(metadata.get("configurationPlanImplemented") is True, "Configuration planning milestone must be recorded.")
    require(metadata.get("brandingManifestImplemented") is True, "Branding design manifest must be recorded.")
    require(metadata.get("brandingComponentImplemented") is True, "Calamares branding component must be recorded.")
    require(metadata.get("brandingPackageBuildImplemented") is True, "Inactive Calamares branding package builder must be recorded as implemented.")
    require(metadata.get("brandingEnabled") is False, "Calamares branding must remain inactive until live-VM review.")
    require(metadata.get("configurationEnabled") is False, "Calamares configuration must remain inactive.")
    require(metadata.get("diskOperationsImplemented") is False, "Disk operations must not be claimed as implemented.")
    require(metadata.get("firmwareModeDetectionImplemented") is True, "Read-only firmware mode detection must be recorded as implemented.")
    require(metadata.get("uefiInstallationImplemented") is False, "UEFI installation must not be claimed as implemented.")
    require(metadata.get("userCreationImplemented") is False, "User creation must not be claimed as implemented.")
    require(metadata.get("isoIntegrationImplemented") is False, "ISO integration must not be claimed as implemented.")
    require(metadata.get("testingPolicy") == "disposable-virtual-machine-only", "Early installation tests must use disposable virtual machines.")

    for relative in (
        "README.md",
        "docs/ARCHITECTURE.md",
        "config/README.md",
        "config/module-plan.json",
        "config/branding.json",
        "scripts/detect-boot-mode.py",
        "tests/test_detect_boot_mode.py",
        "module-audit.json",
        "scripts/audit-calamares-modules.py",
        "tests/test_module_audit.py",
        "tests/test_branding.py",
        "package/branding-files.json",
        "package/control",
        "scripts/stage-branding.py",
        "scripts/build-branding-package.py",
        "tests/test_branding_staging.py",
        "tests/test_branding_package.py",
    ):
        require((INSTALLER / relative).is_file(), f"Missing installer file: {relative}")

    for relative in ("branding.desc", "micorid-horizon-app-icon.svg", "micorid-horizon-boot-logo.svg"):
        require((BRANDING / relative).is_file(), f"Missing Calamares branding asset: {relative}")

    audit = read_json(INSTALLER / "module-audit.json", "Calamares module audit manifest")
    require(audit.get("framework") == "Calamares", "Module audit must target Calamares.")
    require(audit.get("targetDistribution") == "Debian 13 (Trixie)", "Module audit must target Debian 13 Trixie.")
    available_ids = set(audit.get("requiredModules", []))
    require(bool(available_ids), "Module audit must list required module IDs.")
    audit_policy = audit.get("modulePolicy", {})
    require(audit_policy.get("configurationEnabled") is False, "Module audit must not enable installer configuration.")
    require(audit_policy.get("diskOperationsEnabled") is False, "Module audit must not enable disk operations.")
    require(audit_policy.get("bootloaderInstallationEnabled") is False, "Module audit must not enable bootloader installation.")

    plan = read_json(CONFIG / "module-plan.json", "Calamares module plan")
    require(plan.get("framework") == "Calamares", "Module plan must target Calamares.")
    require(plan.get("frameworkVersion") == metadata.get("frameworkVersion"), "Module plan and installer metadata versions must match.")
    require(plan.get("targetDistribution") == metadata.get("baseDistribution"), "Module plan and installer target distributions must match.")
    require(plan.get("status") == "planning-only", "Module plan must remain planning-only.")
    for key in ("configurationEnabled", "installerEnabled", "diskOperationsEnabled", "bootloaderInstallationEnabled"):
        require(plan.get(key) is False, f"Module plan must keep {key} disabled.")

    view_modules = plan.get("proposedViewModules", [])
    job_modules = plan.get("proposedJobModules", [])
    require(bool(view_modules), "Module plan must include proposed view modules.")
    require(bool(job_modules), "Module plan must include proposed job modules.")
    planned_ids: set[str] = set()
    for group_name, modules in (("view", view_modules), ("job", job_modules)):
        require(isinstance(modules, list), f"Proposed {group_name} modules must be a list.")
        if isinstance(modules, list):
            for item in modules:
                require(isinstance(item, dict), f"Each proposed {group_name} module must be an object.")
                if isinstance(item, dict):
                    module_id = item.get("id")
                    require(isinstance(module_id, str) and bool(module_id), f"Each proposed {group_name} module needs an ID.")
                    if isinstance(module_id, str):
                        require(module_id in available_ids, f"Planned module '{module_id}' is not in the audited module list.")
                        require(module_id not in planned_ids, f"Module '{module_id}' is listed more than once.")
                        planned_ids.add(module_id)
                    require(isinstance(item.get("purpose"), str) and bool(item.get("purpose")), f"Each proposed {group_name} module needs a plain-language purpose.")

    branding = read_json(CONFIG / "branding.json", "installer branding manifest")
    require(branding.get("project") == "Micorid OS", "Branding manifest must name Micorid OS.")
    require(branding.get("status") == "design-only", "Branding manifest must remain design-only.")
    require(branding.get("enabled") is False, "Installer branding manifest must remain inactive.")
    require(branding.get("productName") == "Micorid OS", "Branding manifest must name Micorid OS.")
    require(isinstance(branding.get("visualDirection"), dict), "Branding manifest must describe the visual direction.")
    require(isinstance(branding.get("assetRequirements"), dict), "Branding manifest must list artwork requirements.")
    require(bool(branding.get("accessibility")), "Branding manifest must include accessibility requirements.")

    staging = read_json(INSTALLER / "package/branding-files.json", "branding staging manifest")
    require(staging.get("component") == "micorid-horizon", "Branding staging manifest must name the Horizon component.")
    require(staging.get("status") == "staging-only", "Branding staging manifest must remain staging-only.")
    require(staging.get("destinationRoot") == "etc/calamares/branding/micorid-horizon", "Branding staging destination must use the Micorid-owned Calamares branding path.")
    activation = staging.get("activation", {})
    require(activation.get("enabled") is False, "Branding staging must not enable the component.")
    require(activation.get("installerEnabled") is False, "Branding staging must not enable the installer.")

    # This milestone may contain a branding component, but no active installer
    # settings file or launcher. The component is not selected by Calamares yet.
    require(not (CONFIG / "settings.conf").exists(), "Do not add an active Calamares settings.conf before live-VM review.")

    if ERRORS:
        print("Micorid installer configuration validation failed:")
        for error in ERRORS:
            print(f"- {error}")
        return 1

    print("Micorid installer configuration and branding assets validated.")
    print("The branding component is not activated; Calamares remains inactive and no disk operations are enabled.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
