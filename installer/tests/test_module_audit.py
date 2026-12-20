"""Unit tests for Calamares package module inventory parsing."""
import importlib.util
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "installer/scripts/audit-calamares-modules.py"
SPEC = importlib.util.spec_from_file_location("calamares_module_audit", SCRIPT)
AUDIT = importlib.util.module_from_spec(SPEC)
assert SPEC and SPEC.loader
SPEC.loader.exec_module(AUDIT)


class ModuleInventoryTests(unittest.TestCase):
    def test_extracts_python_and_compiled_module_names(self):
        paths = [
            "/usr/lib/x86_64-linux-gnu/calamares/modules/welcome/module.desc",
            "/usr/lib/x86_64-linux-gnu/calamares/modules/bootloader/module.desc",
            "/usr/lib/x86_64-linux-gnu/calamares/modules/fstab/module.desc",
            "/usr/lib/x86_64-linux-gnu/calamares/modules/users/libcalamares_viewmodule_users.so",
            "/usr/lib/x86_64-linux-gnu/calamares/modules/unpackfs/libcalamares_jobmodule_unpackfs.so",
            "/usr/share/calamares/example.txt",
        ]
        self.assertEqual(
            AUDIT.parse_module_names(paths),
            {"welcome", "bootloader", "fstab", "users", "unpackfs"},
        )

    def test_ignores_unrelated_and_malformed_paths(self):
        paths = [
            "/usr/lib/calamares/modules/not-a-plugin.so",
            "/usr/lib/calamares/modules/libcalamares_viewmodule_.so",
            "/usr/lib/calamares/branding/default/module.desc",
            "/usr/share/calamares/branding/default/branding.desc",
        ]
        self.assertEqual(AUDIT.parse_module_names(paths), set())


if __name__ == "__main__":
    unittest.main()
