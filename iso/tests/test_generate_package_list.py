import importlib.util
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts/generate-package-list.py"
SPEC = importlib.util.spec_from_file_location("generate_package_list", SCRIPT)
MODULE = importlib.util.module_from_spec(SPEC)
assert SPEC and SPEC.loader
SPEC.loader.exec_module(MODULE)


class PackageProfileTests(unittest.TestCase):
    def test_standard_profile_includes_default_packages(self):
        profile = {
            "schema_version": 1,
            "base_distribution": "Debian 13 (Trixie)",
            "groups": [
                {"id": "desktop", "install_by_default": True, "packages": ["firefox-esr", "dolphin"]},
                {"id": "optional", "install_by_default": False, "packages": ["gimp"]},
            ],
            "excluded_by_default": ["libreoffice-base"],
        }
        self.assertEqual(MODULE.packages_from_profile(profile), ["dolphin", "firefox-esr"])

    def test_duplicate_packages_are_deduplicated(self):
        profile = {
            "schema_version": 1,
            "base_distribution": "Debian 13 (Trixie)",
            "groups": [
                {"install_by_default": True, "packages": ["kate", "dolphin"]},
                {"install_by_default": True, "packages": ["kate"]},
            ],
        }
        self.assertEqual(MODULE.packages_from_profile(profile), ["dolphin", "kate"])

    def test_rejects_wrong_debian_release(self):
        profile = {"schema_version": 1, "base_distribution": "Debian 12", "groups": [{"install_by_default": True, "packages": ["kate"]}]}
        with self.assertRaises(ValueError):
            MODULE.packages_from_profile(profile)

    def test_rejects_invalid_package_names(self):
        profile = {
            "schema_version": 1,
            "base_distribution": "Debian 13 (Trixie)",
            "groups": [{"install_by_default": True, "packages": ["kate;rm -rf"]}],
        }
        with self.assertRaises(ValueError):
            MODULE.packages_from_profile(profile)

    def test_rejects_conflicting_exclusion(self):
        profile = {
            "schema_version": 1,
            "base_distribution": "Debian 13 (Trixie)",
            "groups": [{"install_by_default": True, "packages": ["libreoffice-base"]}],
            "excluded_by_default": ["libreoffice-base"],
        }
        with self.assertRaises(ValueError):
            MODULE.packages_from_profile(profile)


if __name__ == "__main__":
    unittest.main()
