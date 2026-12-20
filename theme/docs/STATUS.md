# Micorid Horizon 0.3 implementation status

Micorid Horizon is the desktop appearance component of Micorid OS. It is not a complete OS installer, ISO pipeline, or release/update system.

## Included in the source package

- Plasma 6 Global Theme metadata, defaults, and native layout script.
- Plasma desktop style assets, dark and light KDE colour schemes, wallpaper package metadata, and rendered 1920x1080 / 3840x2160 wallpapers.
- Aurorae window-decoration prototype with rounded title-bar geometry and left-side window controls. Runtime appearance and hit targets still need VM review.
- Original Micorid emblem, app icon, minimal hicolor app icon theme, and static GRUB/Plymouth assets.
- User-scoped palette engine: Micorid Default, local wallpaper histogram extraction, manual hex accents, five presets, semantic roles, contrast-aware accent foregrounds, per-user JSON persistence, KDE scheme generation, and CLI preview/apply.
- Native KF6 QML System Settings module source under `appearance-kcm/`. It exposes default, preset, manual accent, and wallpaper-derived actions through the palette engine.
- User-level systemd path/service units and a local Plasma config watcher for opt-in wallpaper auto-updates. The palette engine only applies changes while wallpaper mode and the explicit auto-update preference are both active.
- Unit tests for palette roles, contrast, preset values, wallpaper-mode guards, KDE scheme generation, and wallpaper config parsing.
- Debian packaging manifest and build helper that compiles the native KCM into an architecture-specific package.

## Not yet verified

- **Native KCM:** source and CMake integration are present, but the module has not yet been compiled or loaded in System Settings. Build against Debian 13's Qt 6 / KF6 packages and verify plugin discovery, QML imports, Apply/Default behavior, and error reporting.
- **Wallpaper watcher:** the path unit watches Plasma's desktop applet configuration and the oneshot service selects the first configured local image wallpaper. Multi-monitor selection, atomic config replacement behavior, and real Plasma signal timing need VM validation.
- **Package:** the package builder now requires CMake, Extra CMake Modules, Qt 6 development files, and KF6 KCMUtils/I18n development files. The 0.3 package has not yet been built or inspected.
- **Light mode:** the palette engine currently writes the dark Horizon scheme template. Light-mode application is not implemented.
- **GTK:** GTK synchronization is not implemented; GTK apps may ignore KDE colour-scheme changes.
- **Full macOS-like shell behavior:** native Plasma panels and widgets are used. Custom dock magnification, custom app hover animations, and custom menu/button QML are not implemented.
- **Aurorae runtime appearance:** title alignment, hit targets, state transitions, maximized-window edges, and light-scheme appearance need Plasma review.
- **Full icon theme:** only the Micorid OS application icon is supplied; other icons fall back to Breeze and hicolor.
- **SDDM login:** a standalone Micorid greeter source and package mapping are now included. It delegates authentication to SDDM and supports username/password entry and session selection. It has not yet been built or runtime-tested against Debian 13's SDDM/Qt combination; do not activate it until the disposable-VM checks pass. A custom lock-screen QML is not included.
- **Plasma splash:** implementation is still pending.
- **GRUB and Plymouth:** remain visual prototypes. Keep them disabled until boot, recovery, encrypted-volume, shutdown, and resume flows are tested.
- **Applications and defaults:** the curated application set and OS defaults are not defined here.
- **Accessibility/performance:** reduced-motion, screen-reader, multi-display, high-DPI, and 4 GB RAM interaction reviews remain outstanding.
- **Micorid OS integration:** no installer configuration, image profile, ISO build pipeline, or ISO artifact is included.

## Required release checks

1. Run the source validator.
2. Install the documented Qt 6 / KF6 build dependencies and build the architecture-specific Debian package.
3. Inspect the resulting `.deb` contents and metadata.
4. Install and preview in a disposable Debian 13 / Plasma 6.3.6 Wayland VM.
5. Verify System Settings module discovery, palette actions, wallpaper auto-update enable/disable, log-out/reboot persistence, keyboard navigation, scaling, multi-display behavior, and memory use.
6. Keep SDDM, GRUB, and Plymouth disabled until their separate runtime and recovery tests pass.

Do not activate unfinished login or boot settings on a daily-use desktop.
