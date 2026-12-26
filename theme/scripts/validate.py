#!/usr/bin/env python3
"""Validate Micorid Horizon source XML, KDE metadata, assets, and packaging."""
from configparser import ConfigParser
from pathlib import Path
import json
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET

THEME = Path(__file__).resolve().parents[1]
SOURCE = THEME / "source"
ERRORS: list[str] = []


def error(message: str) -> None:
    ERRORS.append(message)


def validate_png(path: Path, expected: tuple[int, int] | None = None) -> None:
    try:
        data = path.read_bytes()
    except OSError:
        error(f"Missing PNG: {path.relative_to(THEME)}")
        return
    if len(data) < 24 or data[:8] != b"\x89PNG\r\n\x1a\n":
        error(f"Invalid PNG signature: {path.relative_to(THEME)}")
        return
    dimensions = (int.from_bytes(data[16:20], "big"), int.from_bytes(data[20:24], "big"))
    if expected and dimensions != expected:
        error(f"Unexpected PNG dimensions {dimensions}, expected {expected}: {path.relative_to(THEME)}")


def validate_jpeg(path: Path, expected: tuple[int, int]) -> None:
    identify = shutil.which("magick")
    if not path.is_file() or path.stat().st_size == 0:
        error(f"Missing rendered wallpaper: {path.relative_to(THEME)}")
        return
    if not identify:
        error("ImageMagick 7 is required to verify JPEG dimensions.")
        return
    result = subprocess.run([identify, "identify", "-format", "%wx%h", str(path)], capture_output=True, text=True, check=False)
    if result.returncode:
        error(f"Invalid JPEG {path.relative_to(THEME)}: {result.stderr.strip()}")
    elif result.stdout != f"{expected[0]}x{expected[1]}":
        error(f"Unexpected JPEG dimensions {result.stdout}, expected {expected}: {path.relative_to(THEME)}")


def main() -> int:
    for svg in sorted(SOURCE.rglob("*.svg")):
        try:
            root = ET.parse(svg).getroot()
            ids = [element.attrib["id"] for element in root.iter() if "id" in element.attrib]
            if len(ids) != len(set(ids)):
                error(f"Duplicate SVG IDs: {svg.relative_to(THEME)}")
        except (ET.ParseError, OSError) as exc:
            error(f"Invalid SVG {svg.relative_to(THEME)}: {exc}")

    json_files = sorted(SOURCE.rglob("*.json"))
    for path in json_files:
        try:
            json.loads(path.read_text(encoding="utf-8"))
        except (json.JSONDecodeError, OSError) as exc:
            error(f"Invalid JSON {path.relative_to(THEME)}: {exc}")

    global_manifest = SOURCE / "plasma/look-and-feel/org.micorid.horizon/manifest.json"
    try:
        data = json.loads(global_manifest.read_text(encoding="utf-8"))
        if data.get("KPackageStructure") != "Plasma/LookAndFeel":
            error("Global Theme manifest is missing Plasma/LookAndFeel KPackageStructure.")
        plugin = data.get("KPlugin", {})
        for key in ("Id", "Name", "Version", "License"):
            if not plugin.get(key):
                error(f"Global Theme KPlugin is missing {key}.")
    except (json.JSONDecodeError, OSError) as exc:
        error(f"Cannot inspect Global Theme manifest: {exc}")

    # Aurorae expects engine-specific SVG element IDs, not generic CSS hover IDs.
    aurorae = SOURCE / "aurorae/MicoridHorizon"
    frame_ids = set()
    try:
        frame_root = ET.parse(aurorae / "decoration.svg").getroot()
        frame_ids = {element.attrib["id"] for element in frame_root.iter() if "id" in element.attrib}
        for part in ("topleft", "top", "topright", "left", "center", "right", "bottomleft", "bottom", "bottomright"):
            if f"decoration-{part}" not in frame_ids:
                error(f"Aurorae frame is missing decoration-{part}.")
            if f"decoration-inactive-{part}" not in frame_ids:
                error(f"Aurorae frame is missing decoration-inactive-{part}.")
    except (ET.ParseError, OSError) as exc:
        error(f"Cannot inspect Aurorae frame SVG: {exc}")
    for button in ("close", "minimize", "maximize", "restore"):
        button_path = aurorae / f"{button}.svg"
        try:
            root = ET.parse(button_path).getroot()
            ids = {element.attrib["id"] for element in root.iter() if "id" in element.attrib}
            for state in ("active", "inactive", "hover", "pressed", "deactivated"):
                if f"{state}-center" not in ids:
                    error(f"Aurorae {button} button is missing {state}-center state.")
        except (ET.ParseError, OSError) as exc:
            error(f"Cannot inspect Aurorae {button} SVG: {exc}")
    try:
        aurorae_rc = ConfigParser(interpolation=None, strict=True)
        aurorae_rc.read(aurorae / "MicoridHorizonrc", encoding="utf-8")
        if aurorae_rc.get("General", "LeftButtons", fallback="") != "XIA":
            error("Aurorae buttons must be ordered Close, Minimize, Maximize on the left.")
        if aurorae_rc.getint("General", "Animation", fallback=0) <= 0:
            error("Aurorae hover and focus state transitions need a non-zero Animation duration.")
        metadata = ConfigParser(interpolation=None, strict=True)
        metadata.read(aurorae / "metadata.desktop", encoding="utf-8")
        if metadata.get("DesktopEntry", "X-KDE-PluginInfo-Name", fallback="") != aurorae.name:
            error("Aurorae plugin metadata name must match its theme directory.")
    except Exception as exc:
        error(f"Invalid Aurorae metadata/configuration: {exc}")

    for path in sorted((SOURCE / "color-schemes").glob("Micorid-Horizon-0.1-*.colors")):
        parser = ConfigParser(interpolation=None, strict=True)
        try:
            parser.read(path, encoding="utf-8")
            for group in ("Colors:Window", "Colors:View", "Colors:Selection", "General", "WM"):
                if not parser.has_section(group):
                    error(f"Missing [{group}] in {path.relative_to(THEME)}")
        except Exception as exc:
            error(f"Invalid KDE color scheme {path.relative_to(THEME)}: {exc}")

    manifest = THEME / "packaging/install-manifest.tsv"
    seen_destinations: set[str] = set()
    for number, line in enumerate(manifest.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        fields = line.split("\t")
        if len(fields) != 2:
            error(f"Install manifest line {number} is not tab-separated.")
            continue
        source_rel, destination = (item.strip() for item in fields)
        source = (THEME / source_rel).resolve()
        if not source.is_relative_to(THEME) or not source.exists():
            error(f"Install manifest source missing or unsafe at line {number}: {source_rel}")
        if destination in seen_destinations:
            error(f"Duplicate package destination: {destination}")
        seen_destinations.add(destination)
        if "micorid-symbol.svg" in source_rel:
            error("Deprecated M-shaped draft must not be included in the package.")

    image_dir = SOURCE / "wallpapers/MicoridHorizon/contents/images"
    for variant in ("dark", "light", "minimal", "login"):
        for width, height in ((3840, 2160), (1920, 1080)):
            image = image_dir / f"micorid-horizon-{variant}-{width}x{height}.jpg"
            validate_jpeg(image, (width, height))
    for size in (16, 24, 32, 48, 64, 128, 256, 512):
        validate_png(SOURCE / f"icons/Micorid-Horizon/{size}x{size}/apps/micorid-os.png", (size, size))
    for image in (
        SOURCE / "identity/raster/micorid-horizon-boot-logo.png",
        SOURCE / "boot/grub/micorid-horizon/micorid-horizon-background.png",
        SOURCE / "boot/plymouth/micorid-horizon/micorid-horizon-boot.png",
        SOURCE / "boot/plymouth/micorid-horizon/progress-track.png",
        SOURCE / "boot/plymouth/micorid-horizon/progress-fill.png",
    ):
        validate_png(image)
    validate_png(THEME / "preview/desktop-concept.png", (1920, 1080))

    node = shutil.which("node")
    layout = SOURCE / "plasma/look-and-feel/org.micorid.horizon/contents/layouts/org.kde.plasma.desktop-layout.js"
    if node:
        result = subprocess.run([node, "--check", str(layout)], capture_output=True, text=True, check=False)
        if result.returncode:
            error(f"Plasma layout JavaScript syntax error: {result.stderr.strip()}")

    engine = THEME / "color-engine/horizon_palette.py"
    if not engine.is_file():
        error("Missing user-scoped Horizon palette engine.")
    else:
        syntax = subprocess.run(
            [sys.executable, "-c", "import sys; from pathlib import Path; compile(Path(sys.argv[1]).read_text(), sys.argv[1], 'exec')", str(engine)],
            capture_output=True, text=True, check=False,
        )
        if syntax.returncode:
            error(f"Palette engine Python syntax error: {syntax.stderr.strip()}")
        tests = subprocess.run(
            [sys.executable, "-m", "unittest", "discover", "-s", str(THEME / "color-engine/tests"), "-v"],
            capture_output=True, text=True, check=False,
        )
        if tests.returncode:
            error(f"Palette engine unit tests failed: {tests.stderr.strip()} {tests.stdout.strip()}")
    manifest_lines = manifest.read_text(encoding="utf-8").splitlines()
    for relative in ("color-engine/horizon_palette.py", "color-engine/wallpaper_watch.py"):
        if not any(line.startswith(relative + "\t") for line in manifest_lines):
            error(f"Palette engine component is missing from the Debian install manifest: {relative}")

    watcher = THEME / "color-engine/wallpaper_watch.py"
    if not watcher.is_file():
        error("Missing Plasma wallpaper-change watcher.")
    else:
        syntax = subprocess.run(
            [sys.executable, "-c", "import sys; from pathlib import Path; compile(Path(sys.argv[1]).read_text(), sys.argv[1], 'exec')", str(watcher)],
            capture_output=True, text=True, check=False,
        )
        if syntax.returncode:
            error(f"Wallpaper watcher Python syntax error: {syntax.stderr.strip()}")
    for relative in (
        "appearance-kcm/CMakeLists.txt",
        "appearance-kcm/src/CMakeLists.txt",
        "appearance-kcm/src/appearance.cpp",
        "appearance-kcm/src/appearance.h",
        "appearance-kcm/src/kcm_micorid_horizon.json",
        "appearance-kcm/src/ui/main.qml",
        "source/systemd/user/micorid-horizon-wallpaper.path",
        "source/systemd/user/micorid-horizon-wallpaper.service",
    ):
        if not (THEME / relative).is_file():
            error(f"Missing Horizon 0.3 controller component: {relative}")
    if not any(line.startswith("source/systemd/user/micorid-horizon-wallpaper.path\t") for line in manifest.read_text(encoding="utf-8").splitlines()):
        error("Wallpaper path unit is missing from the Debian install manifest.")
    if not any(line.startswith("source/systemd/user/micorid-horizon-wallpaper.service\t") for line in manifest.read_text(encoding="utf-8").splitlines()):
        error("Wallpaper service unit is missing from the Debian install manifest.")

    # Validate the optional SDDM greeter source without activating it.
    sddm_dir = SOURCE / "sddm"
    sddm_metadata = ConfigParser(interpolation=None, strict=True)
    try:
        sddm_metadata.read(sddm_dir / "metadata.desktop", encoding="utf-8")
        if sddm_metadata.get("SddmGreeterTheme", "MainScript", fallback="") != "Main.qml":
            error("SDDM theme metadata must point to Main.qml.")
        if sddm_metadata.get("SddmGreeterTheme", "Type", fallback="") != "sddm-theme":
            error("SDDM theme metadata must declare Type=sddm-theme.")
    except Exception as exc:
        error(f"Invalid SDDM theme metadata: {exc}")
    sddm_main = sddm_dir / "Main.qml"
    if not sddm_main.is_file():
        error("Missing Micorid SDDM Main.qml.")
    else:
        qml = sddm_main.read_text(encoding="utf-8")
        for required in ("SddmComponents", "sddm.login(", "sessionModel", "passwordField", "onLoginFailed"):
            if required not in qml:
                error(f"SDDM greeter is missing required integration: {required}")
    if not any(line.startswith("source/sddm\t") for line in manifest.read_text(encoding="utf-8").splitlines()):
        error("SDDM greeter is missing from the Debian install manifest.")

    if ERRORS:
        print("Micorid Horizon validation failed:")
        for item in ERRORS:
            print(f"- {item}")
        return 1
    print(f"Validated {len(list(SOURCE.rglob('*.svg')))} SVG files, {len(json_files)} JSON files, two KDE color schemes, install manifest, and rendered assets.")
    if not node:
        print("Note: Node.js not found; Plasma layout JavaScript syntax check was skipped.")
    print("The native Horizon KCM still requires a KF6/Qt6 build and a disposable Plasma 6.3.6 VM runtime review.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
