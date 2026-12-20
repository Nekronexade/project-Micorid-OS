#!/usr/bin/env python3
"""Render tracked vector masters to static runtime images using ImageMagick."""
from pathlib import Path
import shutil
import subprocess
import sys
import os

THEME = Path(__file__).resolve().parents[1]
SOURCE = THEME / "source"
WALLPAPER_DIR = SOURCE / "wallpapers/MicoridHorizon/contents/images"
ICON_DIR = SOURCE / "icons/Micorid-Horizon"


def main() -> int:
    magick = shutil.which("magick")
    if not magick:
        print("ImageMagick 7 'magick' was not found; no assets were written.", file=sys.stderr)
        return 2

    jobs: list[tuple[Path, Path, list[str]]] = []
    names = ("dark", "light", "minimal", "login")
    for name in names:
        source = WALLPAPER_DIR / f"micorid-horizon-{name}.svg"
        for width, height in ((3840, 2160), (1920, 1080)):
            target = WALLPAPER_DIR / f"micorid-horizon-{name}-{width}x{height}.jpg"
            args = ["-background", "#0B1420", str(source), "-resize", f"{width}x{height}!", "-strip", "-quality", "89", "-interlace", "Plane"]
            jobs.append((source, target, args))

    icon_svg = ICON_DIR / "scalable/apps/micorid-os.svg"
    for size in (16, 24, 32, 48, 64, 128, 256, 512):
        target = ICON_DIR / f"{size}x{size}/apps/micorid-os.png"
        jobs.append((icon_svg, target, [str(icon_svg), "-resize", f"{size}x{size}!", "-strip"]))

    raster_dir = SOURCE / "identity/raster"
    logo_jobs = (
        (SOURCE / "identity/micorid-emblem-dark.svg", raster_dir / "micorid-emblem-dark.png", ["-resize", "256x256!"]),
        (SOURCE / "identity/micorid-emblem-light.svg", raster_dir / "micorid-emblem-light.png", ["-resize", "256x256!"]),
        (SOURCE / "identity/micorid-emblem-mono-dark.svg", raster_dir / "micorid-emblem-mono-dark.png", ["-resize", "256x256!"]),
        (SOURCE / "identity/micorid-emblem-mono-light.svg", raster_dir / "micorid-emblem-mono-light.png", ["-resize", "256x256!"]),
        (SOURCE / "identity/micorid-horizon-app-icon.svg", raster_dir / "micorid-horizon-app-icon.png", ["-resize", "512x512!"]),
        (SOURCE / "identity/micorid-horizon-boot-logo.svg", raster_dir / "micorid-horizon-boot-logo.png", ["-resize", "720x220!"]),
    )
    for source, target, transform in logo_jobs:
        jobs.append((source, target, [str(source), *transform, "-strip"]))

    minimal = WALLPAPER_DIR / "micorid-horizon-minimal.svg"
    grub_bg = SOURCE / "boot/grub/micorid-horizon/micorid-horizon-background.png"
    jobs.append((minimal, grub_bg, ["-background", "#0B1420", str(minimal), "-resize", "1920x1080!", "-strip"]))

    ply_dir = SOURCE / "boot/plymouth/micorid-horizon"
    boot_svg = SOURCE / "identity/micorid-horizon-boot-logo.svg"
    jobs.append((boot_svg, ply_dir / "micorid-horizon-boot.png", [str(boot_svg), "-resize", "540x165!", "-strip"]))
    jobs.append((minimal, ply_dir / "progress-track.png", []))
    jobs.append((minimal, ply_dir / "progress-fill.png", []))
    preview_svg = THEME / "preview/desktop-concept.svg"
    jobs.append((preview_svg, THEME / "preview/desktop-concept.png", ["-background", "#0B1420", str(preview_svg), "-resize", "1920x1080!", "-strip"]))

    # Fail before writing anything if a destination exists or an input is missing.
    missing = [str(src) for src, _, _ in jobs if not src.is_file()]
    if missing:
        print("Missing source assets:\n  " + "\n  ".join(missing), file=sys.stderr)
        return 2
    existing = [str(dst) for _, dst, _ in jobs if dst.exists()]
    jobs = [(src, dst, args) for src, dst, args in jobs if not dst.exists()]
    if existing:
        print(f"Preserving {len(existing)} existing rendered assets; no existing output will be overwritten.")

    profile_root = THEME / "preview/render-profile"
    render_env = os.environ.copy()
    render_env.update({
        "HOME": str(profile_root / "home"),
        "XDG_CONFIG_HOME": str(profile_root / "config"),
        "XDG_CACHE_HOME": str(profile_root / "cache"),
        "XDG_DATA_HOME": str(profile_root / "data"),
        "TMPDIR": str(profile_root / "tmp"),
        "MAGICK_TEMPORARY_PATH": str(profile_root / "tmp"),
    })
    for destination in (raster_dir, grub_bg.parent, ply_dir):
        destination.mkdir(parents=True, exist_ok=True)
    (profile_root / "tmp").mkdir(parents=True, exist_ok=True)

    for source, target, args in jobs:
        if target.name in ("progress-track.png", "progress-fill.png"):
            continue
        target.parent.mkdir(parents=True, exist_ok=True)
        command = [magick, *args, str(target)]
        result = subprocess.run(command, check=False, env=render_env)
        if result.returncode:
            print(f"Rendering failed for {target}", file=sys.stderr)
            return result.returncode

    # Tiny static progress assets used by the optional Plymouth script.
    for filename, color in (("progress-track.png", "#344A55"), ("progress-fill.png", "#55D8C8")):
        target = ply_dir / filename
        if target.exists():
            continue
        result = subprocess.run([magick, "-size", "512x4", f"xc:{color}", str(target)], check=False, env=render_env)
        if result.returncode:
            print(f"Rendering failed for {target}", file=sys.stderr)
            return result.returncode

    print(f"Rendered {len(jobs)} new static assets under {THEME}.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
