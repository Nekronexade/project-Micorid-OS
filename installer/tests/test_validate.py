"""Unit tests for the installer foundation and inactive configuration plan."""
import importlib.util
import json
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "installer/scripts/validate.py"
SPEC = importlib.util.spec_from_file_location("installer_validate", SCRIPT)
VALIDATOR = importlib.util.module_from_spec(SPEC)
assert SPEC and SPEC.loader
SPEC.loader.exec_module(VALIDATOR)


class InstallerFoundationTests(unittest.TestCase):
    def test_metadata_declares_safe_inactive_foundation(self):
        metadata = json.loads((ROOT / "installer/metadata.json").read_text(encoding="utf-8"))
        self.assertEqual(metadata["framework"], "Calamares")
        self.assertEqual(metadata["configurationDestination"], "/etc/calamares")
        self.assertFalse(metadata["installerEnabled"])
        self.assertTrue(metadata["configurationPlanImplemented"])
        self.assertTrue(metadata["brandingManifestImplemented"])
        self.assertTrue(metadata["brandingComponentImplemented"])
        self.assertTrue(metadata["brandingPackagingPlanImplemented"])
        self.assertFalse(metadata["brandingEnabled"])
        self.assertFalse(metadata["configurationEnabled"])
        self.assertFalse(metadata["diskOperationsImplemented"])
        self.assertTrue(metadata["firmwareModeDetectionImplemented"])
        self.assertFalse(metadata["uefiInstallationImplemented"])
        self.assertFalse(metadata["userCreationImplemented"])
        self.assertFalse(metadata["isoIntegrationImplemented"])

    def test_module_audit_is_inventory_only(self):
        audit = json.loads((ROOT / "installer/module-audit.json").read_text(encoding="utf-8"))
        self.assertEqual(audit["framework"], "Calamares")
        self.assertTrue(audit["requiredModules"])
        self.assertFalse(audit["modulePolicy"]["configurationEnabled"])
        self.assertFalse(audit["modulePolicy"]["diskOperationsEnabled"])
        self.assertFalse(audit["modulePolicy"]["bootloaderInstallationEnabled"])

    def test_module_plan_only_references_audited_modules(self):
        audit = json.loads((ROOT / "installer/module-audit.json").read_text(encoding="utf-8"))
        plan = json.loads((ROOT / "installer/config/module-plan.json").read_text(encoding="utf-8"))
        available = set(audit["requiredModules"])
        planned = {item["id"] for key in ("proposedViewModules", "proposedJobModules") for item in plan[key]}
        self.assertEqual(planned, available)
        self.assertEqual(plan["status"], "planning-only")
        self.assertFalse(plan["configurationEnabled"])
        self.assertFalse(plan["installerEnabled"])
        self.assertFalse(plan["diskOperationsEnabled"])
        self.assertFalse(plan["bootloaderInstallationEnabled"])

    def test_branding_manifest_is_design_only(self):
        branding = json.loads((ROOT / "installer/config/branding.json").read_text(encoding="utf-8"))
        self.assertEqual(branding["project"], "Micorid OS")
        self.assertEqual(branding["status"], "design-only")
        self.assertFalse(branding["enabled"])
        self.assertTrue(branding["accessibility"])

    def test_calamares_branding_component_is_present_but_inactive(self):
        branding_dir = ROOT / "installer/config/branding/micorid-horizon"
        self.assertTrue((branding_dir / "branding.desc").is_file())
        self.assertTrue((branding_dir / "micorid-horizon-app-icon.svg").is_file())
        self.assertTrue((branding_dir / "micorid-horizon-boot-logo.svg").is_file())
        metadata = json.loads((ROOT / "installer/metadata.json").read_text(encoding="utf-8"))
        self.assertTrue(metadata["brandingComponentImplemented"])
        self.assertFalse(metadata["brandingEnabled"])

    def test_configuration_is_not_active_yet(self):
        self.assertFalse((ROOT / "installer/config/settings.conf").exists())


if __name__ == "__main__":
    unittest.main()
