import json
from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]


class StandardPackageProfileTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.profile = json.loads((ROOT / "package-profile.json").read_text(encoding="utf-8"))
        cls.defaults = json.loads((ROOT / "defaults.json").read_text(encoding="utf-8"))

    def test_office_components_are_in_standard_install_profile(self):
        groups = {group["id"]: group for group in self.profile["groups"]}
        office = groups["office"]
        self.assertTrue(office["install_by_default"])
        self.assertEqual(
            office["packages"],
            [
                "libreoffice-writer",
                "libreoffice-calc",
                "libreoffice-impress",
                "libreoffice-qt6",
                "libreoffice-style-breeze",
            ],
        )

    def test_vlc_has_its_qt_gui_plugin_in_standard_install_profile(self):
        groups = {group["id"]: group for group in self.profile["groups"]}
        everyday = groups["everyday-desktop"]["packages"]
        self.assertIn("vlc", everyday)
        self.assertIn("vlc-plugin-qt", everyday)

    def test_full_suite_metapackage_and_extras_are_not_default(self):
        packages = {
            package
            for group in self.profile["groups"]
            for package in group["packages"]
        }
        self.assertNotIn("libreoffice", packages)
        self.assertNotIn("libreoffice-base", packages)
        self.assertNotIn("libreoffice-draw", packages)
        self.assertNotIn("libreoffice-math", packages)

    def test_office_file_types_have_matching_preferred_apps(self):
        categories = {category["name"]: category for category in self.defaults["categories"]}
        expected = {
            "word-processor": "libreoffice-writer.desktop",
            "spreadsheet": "libreoffice-calc.desktop",
            "presentation": "libreoffice-impress.desktop",
        }
        for category_name, desktop_id in expected.items():
            self.assertEqual(categories[category_name]["candidates"], [desktop_id])
            self.assertTrue(categories[category_name]["mime_types"])


if __name__ == "__main__":
    unittest.main()
