"""Unit tests for the installer foundation metadata."""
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

    def test_configuration_is_not_active_yet(self):
        self.assertFalse((ROOT / "installer/config/settings.conf").exists())


if __name__ == "__main__":
    unittest.main()
