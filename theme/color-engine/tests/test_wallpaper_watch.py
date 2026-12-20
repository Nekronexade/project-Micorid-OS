import importlib.util
import tempfile
import unittest
from pathlib import Path

MODULE = Path(__file__).resolve().parents[1] / "wallpaper_watch.py"
spec = importlib.util.spec_from_file_location("wallpaper_watch", MODULE)
watcher = importlib.util.module_from_spec(spec)
spec.loader.exec_module(watcher)


class WallpaperWatchTests(unittest.TestCase):
    def test_reads_local_image_wallpaper(self):
        with tempfile.TemporaryDirectory() as directory:
            image = Path(directory) / "wallpaper.jpg"
            image.write_bytes(b"test")
            config = Path(directory) / "plasmarc"
            config.write_text(
                "[Containments][2][Wallpaper][org.kde.image][General]\n"
                f"Image=file://{image}\n",
                encoding="utf-8",
            )
            self.assertEqual(watcher.wallpaper_paths(config), [image])

    def test_ignores_missing_and_non_image_paths(self):
        with tempfile.TemporaryDirectory() as directory:
            config = Path(directory) / "plasmarc"
            config.write_text(
                "[Containments][2][Wallpaper][org.kde.image][General]\n"
                "Image=file:///does/not/exist.png\n",
                encoding="utf-8",
            )
            self.assertEqual(watcher.wallpaper_paths(config), [])

    def test_ignores_non_image_wallpaper_plugins(self):
        with tempfile.TemporaryDirectory() as directory:
            image = Path(directory) / "wallpaper.jpg"
            image.write_bytes(b"test")
            config = Path(directory) / "plasmarc"
            config.write_text(
                "[Containments][2][Wallpaper][org.kde.color][General]\n"
                f"Image=file://{image}\n",
                encoding="utf-8",
            )
            self.assertEqual(watcher.wallpaper_paths(config), [])


if __name__ == "__main__":
    unittest.main()
