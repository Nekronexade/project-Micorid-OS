"""Tests for the read-only firmware boot mode detector."""
import importlib.util
from pathlib import Path
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "installer/scripts/detect-boot-mode.py"
SPEC = importlib.util.spec_from_file_location("detect_boot_mode", SCRIPT)
DETECTOR = importlib.util.module_from_spec(SPEC)
assert SPEC and SPEC.loader
SPEC.loader.exec_module(DETECTOR)


class BootModeDetectionTests(unittest.TestCase):
    def test_detects_uefi_when_efi_sysfs_directory_exists(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "firmware/efi").mkdir(parents=True)
            self.assertEqual(DETECTOR.detect_boot_mode(root), "uefi")

    def test_detects_legacy_bios_when_firmware_exists_without_efi(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "firmware").mkdir()
            self.assertEqual(DETECTOR.detect_boot_mode(root), "bios")

    def test_unknown_when_sysfs_firmware_information_is_missing(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.assertEqual(DETECTOR.detect_boot_mode(root), "unknown")


if __name__ == "__main__":
    unittest.main()
