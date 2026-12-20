import importlib.util
import json
from pathlib import Path
import tempfile
import unittest


SCRIPT = Path(__file__).resolve().parents[1] / "scripts" / "generate-defaults.py"
SPEC = importlib.util.spec_from_file_location("generate_defaults", SCRIPT)
MODULE = importlib.util.module_from_spec(SPEC)
assert SPEC.loader is not None
SPEC.loader.exec_module(MODULE)


class DefaultsGeneratorTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.apps = Path(self.temp.name) / "applications"
        self.apps.mkdir()

    def write_desktop(self, desktop_id):
        (self.apps / desktop_id).write_text(
            "[Desktop Entry]\nType=Application\nName=Test\n",
            encoding="utf-8",
        )

    def test_only_selects_installed_applications(self):
        self.write_desktop("org.kde.dolphin.desktop")
        manifest = {
            "categories": [
                {
                    "name": "file-manager",
                    "candidates": ["org.kde.dolphin.desktop"],
                    "mime_types": ["inode/directory"],
                },
                {
                    "name": "web-browser",
                    "candidates": ["firefox-esr.desktop"],
                    "mime_types": ["text/html"],
                },
            ]
        }
        result = MODULE.build_defaults(manifest, MODULE.desktop_ids([self.apps]))
        self.assertEqual(result, {"inode/directory": "org.kde.dolphin.desktop"})
        self.assertNotIn("text/html", result)

    def test_uses_first_installed_candidate(self):
        self.write_desktop("firefox-esr.desktop")
        self.write_desktop("chromium.desktop")
        manifest = {
            "categories": [
                {
                    "name": "browser",
                    "candidates": ["firefox-esr.desktop", "chromium.desktop"],
                    "mime_types": ["text/html", "x-scheme-handler/http"],
                }
            ]
        }
        result = MODULE.build_defaults(manifest, MODULE.desktop_ids([self.apps]))
        self.assertEqual(result["text/html"], "firefox-esr.desktop")
        self.assertEqual(result["x-scheme-handler/http"], "firefox-esr.desktop")

    def test_renders_stable_xdg_format(self):
        output = MODULE.render({"text/plain": "org.kde.kate.desktop"})
        self.assertIn("[Default Applications]\n", output)
        self.assertIn("text/plain=org.kde.kate.desktop;\n", output)

    def test_nested_desktop_ids_are_flattened(self):
        nested = self.apps / "utilities"
        nested.mkdir()
        (nested / "example.desktop").write_text("[Desktop Entry]\n", encoding="utf-8")
        self.assertIn("utilities-example.desktop", MODULE.desktop_ids([self.apps]))


if __name__ == "__main__":
    unittest.main()
