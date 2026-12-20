"""Tests for safe, build-root-only Calamares branding staging."""
import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "installer/scripts/stage-branding.py"
SPEC = importlib.util.spec_from_file_location("stage_branding", SCRIPT)
STAGER = importlib.util.module_from_spec(SPEC)
assert SPEC and SPEC.loader
SPEC.loader.exec_module(STAGER)


class BrandingStagingTests(unittest.TestCase):
    def test_stages_all_declared_files_under_output_root(self):
        with tempfile.TemporaryDirectory() as temp:
            output = Path(temp) / "package-root"
            staged = STAGER.stage_branding(output)
            self.assertEqual(len(staged), 3)
            for path in staged:
                self.assertTrue(path.is_file())
                self.assertTrue(path.is_relative_to(output.resolve()))
            self.assertTrue((output / "etc/calamares/branding/micorid-horizon/branding.desc").is_file())

    def test_refuses_to_overwrite_without_force(self):
        with tempfile.TemporaryDirectory() as temp:
            output = Path(temp)
            target = output / "etc/calamares/branding/micorid-horizon/branding.desc"
            target.parent.mkdir(parents=True)
            target.write_text("keep existing", encoding="utf-8")
            with self.assertRaises(FileExistsError):
                STAGER.stage_branding(output)
            self.assertEqual(target.read_text(encoding="utf-8"), "keep existing")

    def test_force_replaces_existing_staged_file(self):
        with tempfile.TemporaryDirectory() as temp:
            output = Path(temp)
            target = output / "etc/calamares/branding/micorid-horizon/branding.desc"
            target.parent.mkdir(parents=True)
            target.write_text("old", encoding="utf-8")
            STAGER.stage_branding(output, force=True)
            self.assertNotEqual(target.read_text(encoding="utf-8"), "old")

    def test_rejects_path_traversal_in_manifest(self):
        with tempfile.TemporaryDirectory() as temp:
            manifest = Path(temp) / "bad.json"
            plan = json.loads(STAGER.DEFAULT_MANIFEST.read_text(encoding="utf-8"))
            plan["files"][0]["destination"] = "etc/calamares/branding/../../outside.txt"
            manifest.write_text(json.dumps(plan), encoding="utf-8")
            with self.assertRaises(ValueError):
                STAGER.stage_branding(Path(temp) / "out", manifest)

    def test_rejects_source_outside_branding_directory(self):
        with tempfile.TemporaryDirectory() as temp:
            manifest = Path(temp) / "bad.json"
            plan = json.loads(STAGER.DEFAULT_MANIFEST.read_text(encoding="utf-8"))
            plan["files"][0]["source"] = "README.md"
            manifest.write_text(json.dumps(plan), encoding="utf-8")
            with self.assertRaises(ValueError):
                STAGER.stage_branding(Path(temp) / "out", manifest)

    def test_manifest_keeps_activation_disabled(self):
        plan = STAGER.load_plan(STAGER.DEFAULT_MANIFEST)
        self.assertFalse(plan["activation"]["enabled"])
        self.assertFalse(plan["activation"]["installerEnabled"])


if __name__ == "__main__":
    unittest.main()
