# Micorid OS

Micorid OS is an independent Debian-based Linux distribution project. This repository contains the distribution's project material and the **Micorid Horizon** desktop appearance component for KDE Plasma.

## Micorid Horizon

Horizon 0.2 is an optional theme package targeting KDE Plasma 6.3.6 on Wayland. It provides an original Micorid visual identity, dark and light KDE colour schemes, wallpapers, a user-scoped adaptive palette engine, a Plasma Global Theme/layout prototype, an Aurorae window-decoration prototype, and supporting assets.

It is a theme component, not a complete operating system image or installer. The palette engine supports local wallpaper-derived, manual, default, and preset palettes. The graphical Appearance page and automatic Plasma wallpaper-change adapter remain pending. Installing its package does not activate the theme or change SDDM, GRUB, Plymouth, or initramfs configuration.

## Build

From the repository root:

```sh
python3 theme/scripts/render-assets.py
python3 theme/scripts/validate.py
python3 theme/scripts/build-package.py
```

Rendering requires ImageMagick 7 with SVG support. Packaging requires `dpkg-deb`. The scripts do not install dependencies or change the active desktop configuration.

## Palette engine\n\nSee [the palette engine guide](theme/color-engine/README.md) for user-scoped preview, preset, manual-colour, wallpaper extraction, and apply commands.\n\n## Safe preview

Follow [the isolated preview guide](theme/preview/README.md) in a disposable Debian 13 / KDE Plasma 6.3.6 Wayland virtual machine. Do not apply the Global Theme to a daily-use desktop during development.

## Project status

See [Horizon implementation status](theme/docs/STATUS.md), [the visual specification](theme/design/visual-spec.md), and [the adaptive colour design](theme/design/dynamic-color-system.md). Features marked as planned or unverified are not represented as implemented.
