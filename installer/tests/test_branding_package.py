"""End-to-end tests for the inactive Calamares branding Debian package."""
import importlib.util
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "installer/scripts/build-branding-package.py"
SPEC = importlib.util.spec_from_file_location("build_branding_package", SCRIPT)
BUILDER = importlib.util.module_from_spec(SPEC)
assert SPEC and SPEC.loader
SPEC.loader.exec_module(BUILDER)

EXPECTED_PAYLOAD = {
    "./etc/calamares/branding/micorid-horizon/branding.desc",
    "./etc/calamares/branding/micorid-horizon/micorid-horizon-app-icon.svg",
    "./etc/calamares/branding/micorid-horizon/micorid-horizon-boot-logo.svg",
}
EXPECTED_DIRECTORIES = {
    "./",
    "./etc/",
    "./etc/calamares/",
    "./etc/calamares/branding/",
    "./etc/calamares/branding/micorid-horizon/",
}


@unittest.skipUnless(shutil.which("dpkg-deb"), "dpkg-deb is required for package tests")
class BrandingPackageTests(unittest.TestCase):
    def test_builds_valid_package_with_only_expected_branding_files(self):
        with tempfile.TemporaryDirectory() as temporary:
            package = BUILDER.build_package(Path(temporary))
            self.assertTrue(package.is_file())
            self.assertEqual(package.name, "micorid-calamares-branding_0.1.0_all.deb")

            def field(name):
                return subprocess.run(
                    ["dpkg-deb", "-f", str(package), name],
                    check=True, capture_output=True, text=True,
                ).stdout.strip()

            self.assertEqual(field("Package"), "micorid-calamares-branding")
            self.assertEqual(field("Version"), "0.1.0")
            self.assertEqual(field("Architecture"), "all")
            self.assertIn("calamares (>= 3.3.14-1)", field("Depends"))

            listing = subprocess.run(
                ["dpkg-deb", "--contents", str(package)],
                check=True, capture_output=True, text=True,
            ).stdout
            files = set()
            directories = set()
            unexpected_entries = []
            for line in listing.splitlines():
                columns = line.split()
                if len(columns) < 6:
                    continue
                mode, path = columns[0], columns[-1]
                if mode.startswith("d"):
                    directories.add(path)
                elif mode.startswith("-"):
                    files.add(path)
                else:
                    unexpected_entries.append((mode, path))

            self.assertEqual(files, EXPECTED_PAYLOAD)
            self.assertEqual(directories, EXPECTED_DIRECTORIES)
            self.assertEqual(unexpected_entries, [])

            control_dir = Path(temporary) / "control"
            subprocess.run(
                ["dpkg-deb", "--control", str(package), str(control_dir)],
                check=True, capture_output=True, text=True,
            )
            self.assertEqual({path.name for path in control_dir.iterdir()}, {"control"})

    def test_refuses_to_overwrite_existing_package(self):
        with tempfile.TemporaryDirectory() as temporary:
            output = Path(temporary)
            package = output / "micorid-calamares-branding_0.1.0_all.deb"
            package.write_bytes(b"keep this file")
            with self.assertRaises(FileExistsError):
                BUILDER.build_package(output)
            self.assertEqual(package.read_bytes(), b"keep this file")

    def test_force_replaces_only_the_named_package_output(self):
        with tempfile.TemporaryDirectory() as temporary:
            output = Path(temporary)
            package = output / "micorid-calamares-branding_0.1.0_all.deb"
            package.write_bytes(b"old package")
            result = BUILDER.build_package(output, force=True)
            self.assertEqual(result, package)
            self.assertNotEqual(package.read_bytes(), b"old package")


if __name__ == "__main__":
    unittest.main()
