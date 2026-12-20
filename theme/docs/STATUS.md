# Micorid Horizon 0.2 implementation status

Micorid Horizon is the desktop appearance component of Micorid OS. This package is not a complete operating system, installer, ISO pipeline, or release/update system.

## Included in the source package

- Plasma 6 Global Theme metadata, defaults, and native layout script for the standard `/usr/share/plasma/look-and-feel/org.micorid.horizon/` location. Package installation does not activate it.
- Plasma desktop style assets, dark and light KDE colour schemes, wallpaper package metadata, and rendered 1920x1080 / 3840x2160 wallpapers.
- Aurorae window-decoration prototype with rounded title-bar geometry, left-side Close / Minimize / Maximize controls, state-specific artwork, and a 110 ms state-transition setting. Runtime appearance and hit targets still need VM review.
- Original Micorid emblem, app icon, minimal hicolor app icon theme, and static GRUB/Plymouth assets.
- GTK 3/4 appearance presets as documentation-only samples, plus data-only Debian packaging and static validation/build helpers.
- A documented adaptive-colour design for future wallpaper-derived, manual, and preset palettes. This is a specification, not an implemented feature.

## Not included or not yet verified

- **Dedicated Micorid Settings app:** no custom Appearance/Colours control panel is included.
- **Adaptive colours:** no wallpaper extraction, automatic wallpaper-change updates, manual colour picker, preset selector UI, or intensity slider is implemented.
- **Full macOS-like shell behavior:** the layout uses native Plasma panels, Kickoff, system tray, digital clock, and Icons-Only Task Manager. It does not implement custom dock magnification, custom app hover animations, or custom menu/button QML.
- **Aurorae runtime appearance:** SVG structure and metadata are statically validated, but title alignment, hit targets, state transitions, maximized-window edges, and light-scheme appearance have not been reviewed in Plasma.
- **Full icon theme:** only the Micorid OS application icon is supplied. Folder, device, status, file-type, and symbolic icons are not implemented; other icons fall back to Breeze and hicolor through `index.theme` inheritance.
- **Login and lock screen:** there is no SDDM greeter or custom lock-screen QML. Existing Breeze authentication components should remain in use.
- **Splash:** no Plasma splash QML is implemented.
- **Boot themes:** GRUB needs boot testing for font availability, scaling, and recovery menus. Plymouth remains a visual prototype and lacks encrypted-volume prompts and shutdown/resume handling; do not select it on a system that needs those flows.
- **Applications and defaults:** Breeze remains the supported Qt/GTK styling baseline. GTK presets are not applied automatically. The Global Theme layout provides pinned launchers, but the curated application set and OS defaults are not defined here.
- **Accessibility/performance:** no reduced-motion, screen-reader, multi-display, high-DPI, or 4 GB RAM interaction review has been run.
- **Micorid OS integration:** this repository contains no OS installer configuration, image profile, ISO build pipeline, or ISO artifact. No ISO integration or new ISO has been produced.

## Required release checks

1. Run the source validator and package builder from the repository root.
2. Inspect the resulting `.deb` contents and metadata.
3. Preview on a disposable Debian 13 / Plasma 6.3.6 Wayland VM, following `preview/README.md`.
4. Check keyboard navigation, scaling, multiple displays, Breeze fallback, and memory use.
5. Keep SDDM, GRUB, and Plymouth disabled until their separate runtime and recovery tests pass.

Do not activate the Global Theme or alter login/boot settings on a daily-use desktop during development.
