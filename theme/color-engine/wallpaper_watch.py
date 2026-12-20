#!/usr/bin/env python3
"""Apply the current wallpaper palette after Plasma's wallpaper config changes."""
from configparser import ConfigParser
from pathlib import Path
import subprocess
import sys
from urllib.parse import unquote, urlparse

CONFIG = Path.home() / ".config/plasma-org.kde.plasma.desktop-appletsrc"
ENGINE = Path("/usr/share/micorid-horizon/color-engine/horizon_palette.py")


def wallpaper_paths(config_path=CONFIG):
    parser = ConfigParser(interpolation=None)
    parser.optionxform = str
    try:
        with config_path.open(encoding="utf-8") as handle:
            parser.read_file(handle)
    except (OSError, UnicodeError):
        return []
    candidates = []
    for section in parser.sections():
        if "[Wallpaper][org.kde.image][General]" not in section:
            continue
        image = parser.get(section, "Image", fallback="").strip()
        if not image:
            continue
        parsed = urlparse(image)
        path = unquote(parsed.path) if parsed.scheme == "file" else image
        candidate = Path(path).expanduser()
        if candidate.is_file() and candidate.suffix.lower() in {".png", ".jpg", ".jpeg", ".webp", ".bmp"}:
            candidates.append(candidate)
    return candidates


def main():
    if not ENGINE.is_file():
        print(f"Palette engine not found: {ENGINE}", file=sys.stderr)
        return 1
    paths = wallpaper_paths()
    if not paths:
        print("No readable local Plasma image wallpaper was found.")
        return 0
    # The first configured image is used consistently on multi-monitor desktops.
    result = subprocess.run(
        [sys.executable, str(ENGINE), "wallpaper-changed", str(paths[0])],
        check=False,
    )
    return result.returncode


if __name__ == "__main__":
    raise SystemExit(main())
