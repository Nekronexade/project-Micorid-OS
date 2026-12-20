# Micorid OS

Micorid OS is an independent Debian-based Linux distribution project. This repository contains the distribution's project material and **Micorid Horizon**, its KDE Plasma desktop experience.

## Micorid Horizon 0.3

Horizon 0.3 builds on the original visual identity and user-scoped adaptive palette engine with a native KDE System Settings module. The controller provides Micorid Default, five curated presets, manual accent colours, wallpaper-derived colours, and an opt-in user-level wallpaper watcher.

The wallpaper watcher is a systemd **user** path/service pair. It monitors Plasma's wallpaper configuration and invokes the existing palette engine only when wallpaper mode and the explicit auto-update preference are both active. It does not run as root or upload wallpaper data. On multi-monitor desktops, the current prototype uses the first configured local image wallpaper.

Horizon remains a desktop component, not a complete OS installer or ISO. SDDM, GRUB, and Plymouth assets are not automatically activated.

## Build

From the repository root:

```sh
python3 theme/scripts/render-assets.py
python3 theme/scripts/validate.py
python3 theme/scripts/build-package.py
```

Asset rendering requires ImageMagick 7 with SVG support. Package building requires `dpkg-deb`, CMake, Extra CMake Modules, Qt 6 development files, and KDE Frameworks 6 development files including KCMUtils and I18n. The build script compiles the native settings module into the package staging tree; it does not install the package or alter the active desktop.

## Palette engine

See [the palette engine guide](theme/color-engine/README.md) for CLI preview, presets, manual colour, wallpaper extraction, and application.

## Safe preview

Follow [the isolated preview guide](theme/preview/README.md) in a disposable Debian 13 / KDE Plasma 6.3.6 Wayland virtual machine. Do not apply the Global Theme to a daily-use desktop during development.

## Project status

See [Horizon implementation status](theme/docs/STATUS.md), [the visual specification](theme/design/visual-spec.md), and [the adaptive colour design](theme/design/dynamic-color-system.md). Features marked unverified still require a real KF6 build and Plasma VM review.
