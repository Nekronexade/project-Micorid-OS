# Micorid Horizon 0.2

Micorid Horizon is the optional KDE Plasma desktop appearance component for Micorid OS. It targets KDE Plasma 6.3.6 on Wayland and uses an original geometric Micorid emblem with a midnight-navy, aurora-teal and warm-pearl visual identity.

This 0.2 package contains editable SVG assets, static wallpaper exports, dark and light KDE colour schemes, a Plasma Global Theme and native layout prototype, an Aurorae window-decoration prototype, icon assets, a Debian package/build helper, and notes for unfinished login and boot integration.

**Horizon 0.2 is a theme prototype, not a complete macOS-style desktop shell.** It uses native Plasma widgets and their standard behavior. Custom dock magnification, bespoke app controls, a dedicated Appearance settings app, and live wallpaper-derived colour updates are not implemented in this package.

Installing or building the theme package does not activate any desktop, SDDM, GRUB, or Plymouth setting. The package does not replace Debian's `apt`/`dpkg` package management or provide an ISO/update system.

## Source map

- `design/` — identity, palette, type, layout, wallpaper, and adaptive-colour specifications.
- `source/identity/`, `source/wallpapers/`, `source/icons/` — original vector masters and hicolor assets.
- `source/plasma/` — Plasma 6 Global Theme, native panel layout, and desktop style.
- `source/aurorae/` — SVG window decoration.
- `source/color-schemes/` — dark and light KDE colour schemes.
- `source/gtk/` — copyable appearance presets; never installed to active GTK configuration paths.
- `source/boot/`, `source/sddm/`, `source/lockscreen/` — assets and status notes; activation components are incomplete.
- `packaging/` — install manifest, Debian metadata, compatibility and rollback docs.
- `scripts/` — safe local validation, asset rendering, and package build tools.
- `preview/` — isolated preview instructions; do not run on the active desktop.

## Build and validate

From the repository root:

```sh
python3 theme/scripts/render-assets.py
python3 theme/scripts/validate.py
python3 theme/scripts/build-package.py
```

Rendering requires ImageMagick 7 (`magick`) with SVG support. Packaging requires `dpkg-deb`. These tools must already be available; scripts do not install them. The build writes under `build/` and `dist/` and refuses to overwrite existing outputs. It does not use `sudo`, install packages, or modify desktop configuration.

See [implementation status](docs/STATUS.md), [installation notes](docs/INSTALL.md), [rollback notes](docs/ROLLBACK.md), and [the disposable-VM preview guide](../theme/preview/README.md) before testing.
