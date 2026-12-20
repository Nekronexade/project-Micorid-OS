"""Tests for the Micorid Calamares branding component."""
from pathlib import Path
import unittest
import xml.etree.ElementTree as ET

import yaml

ROOT = Path(__file__).resolve().parents[2]
BRANDING = ROOT / "installer/config/branding/micorid-horizon"


class CalamaresBrandingTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.descriptor = yaml.safe_load(
            (BRANDING / "branding.desc").read_text(encoding="utf-8")
        )

    def test_descriptor_has_expected_component_identity(self):
        self.assertEqual(self.descriptor["componentName"], "micorid-horizon")
        self.assertEqual(self.descriptor["strings"]["productName"], "Micorid OS")
        self.assertEqual(self.descriptor["strings"]["shortProductName"], "Micorid")

    def test_descriptor_uses_local_artwork_files(self):
        images = self.descriptor["images"]
        self.assertIn("productIcon", images)
        self.assertIn("productLogo", images)
        self.assertIn("productWelcome", images)
        for relative_path in images.values():
            with self.subTest(image=relative_path):
                self.assertTrue((BRANDING / relative_path).is_file())

    def test_branding_svg_assets_are_well_formed(self):
        for filename in (
            "micorid-horizon-app-icon.svg",
            "micorid-horizon-boot-logo.svg",
        ):
            with self.subTest(asset=filename):
                root = ET.parse(BRANDING / filename).getroot()
                self.assertTrue(root.tag.endswith("svg"))

    def test_palette_matches_micorid_horizon(self):
        style = self.descriptor["style"]
        self.assertEqual(style["SidebarBackground"], "#0B1420")
        self.assertEqual(style["SidebarBackgroundCurrent"], "#55D8C8")

    def test_component_is_not_enabled(self):
        metadata = yaml.safe_load(
            (ROOT / "installer/metadata.json").read_text(encoding="utf-8")
        )
        self.assertTrue(metadata["brandingComponentImplemented"])
        self.assertFalse(metadata["brandingEnabled"])
        self.assertFalse(metadata["installerEnabled"])


if __name__ == "__main__":
    unittest.main()
