# Micorid Horizon 0.2 implementation status

Micorid Horizon is the desktop appearance component of Micorid OS. This package is not a complete operating system, installer, ISO pipeline, or release/update system.

## Implemented in the source package

- Plasma 6 Global Theme metadata, defaults, and native layout script packaged for the standard `/usr/share/plasma/look-and-feel/org.micorid.horizon/` location. Its `Plasma/LookAndFeel` structure is present for Global Themes discovery; package installation does not activate it. The settings UI has not been visually checked.
- Plasma desktop style assets, dark and light KDE color schemes, wallpaper package metadata and rendered 1920x1080 / 3840x2160 wallpapers.
- Aurorae decoration with rounded title-bar geometry, left-side Close / Minimize / Maximize controls, state-specific inactive, hover, pressed and disabled artwork, and Aurorae's 110 ms hover/active-state transition setting. The controls are native Aurorae buttons, so their actions remain wired to KWin.
- Original Micorid emblem, app icon, a minimal hicolor app icon theme, and static GRUB/Plymouth assets.
- GTK 3/4 appearance presets as documentation-only samples, plus safe data-only Debian packaging and static validation/build helpers.

## Still incomplete or unverified

- **Aurorae runtime appearance:** SVG structure and metadata are statically validated, but title alignment, hit targets, state transitions, maximized-window edges, and light-scheme appearance have not been reviewed in Plasma. The button states are smoothly transitioned by Aurorae; SVG itself does not animate the individual glyph paths.
- **Full icon theme:** only the Micorid OS application icon is supplied. Folder, device, status, file-type, and symbolic icons are not implemented; other icons fall back to Breeze and hicolor through `index.theme` inheritance.
- **Login and lock screen:** there is no SDDM greeter or custom lock-screen QML. Existing Breeze authentication components should remain in use.
- **Splash:** no Plasma splash QML is implemented.
- **Boot themes:** GRUB needs boot testing for font availability, scaling, and recovery menus. Plymouth remains a visual prototype and lacks encrypted-volume prompts and shutdown/resume handling; do not select it on a system that needs those flows.
- **Desktop interactions:** the layout uses native Plasma panels, Kickoff, system tray, digital clock, and Icons-Only Task Manager. It does not implement custom dock magnification, app-specific hover animation, or custom menu/button QML. Native widgets retain their standard behavior and accessibility.
- **Applications and defaults:** Breeze remains the supported Qt/GTK styling baseline. GTK presets are not applied automatically. The Global Theme layout provides pinned launchers, but the curated application set and OS defaults are not defined here.
- **Accessibility/performance:** no reduced-motion, screen-reader, multi-display, high-DPI, or 4 GB RAM interaction review has been run.
- **Micorid OS integration:** this repository contains no OS installer configuration, image profile, ISO build pipeline, or ISO artifact. Therefore no ISO integration or new ISO has been produced.

## Next review

Run static validation and package integrity checks from the repository root. Later, preview on a disposable Debian 13 / Plasma 6.3.6 Wayland system following `preview/README.md`. Do not activate it on the main desktop during development. Boot/login components require separate VM tests before any distribution image selects them.
