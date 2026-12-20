# Micorid Horizon 0.2

Micorid OS is an independent Debian-based Linux distribution. Micorid Horizon 0.2 is one optional, lightweight desktop component for its KDE Plasma 6.3.6 Wayland edition—not the distribution's build or release infrastructure. It uses a geometric Micorid aperture mark and a navy/teal abstract landscape. The supplied reference images informed mood and composition only.

This component includes editable SVG assets, static wallpaper exports, KDE color schemes, a Plasma Global Theme and Plasma Style prototype, an Aurorae window-decoration prototype, a native Plasma layout, a Debian package/build helper, and notes for unfinished login and boot integration. It uses standard Debian packaging and does not replace `apt`/`dpkg` or invent an ISO/update system. Installing or building the theme package does not activate any desktop, SDDM, GRUB, or Plymouth setting.

## Source map

- `design/` — approved identity, palette, type, layout, and wallpaper specification.
- `source/identity/`, `source/wallpapers/`, `source/icons/` — original vector masters and hicolor assets.
- `source/plasma/` — Plasma 6 Global Theme, native panel layout, and desktop style.
- `source/aurorae/` — SVG window decoration.
- `source/color-schemes/` — dark and light KDE color schemes.
- `source/gtk/` — copyable appearance presets; never installed to active GTK configuration paths.
- `source/boot/`, `source/sddm/`, `source/lockscreen/` — assets and status notes; activation components are incomplete.
- `packaging/` — install manifest, Debian metadata, compatibility and rollback docs.
- `scripts/` — safe local validation, asset rendering, and package build tools.
- `preview/` — isolated preview instructions; do not run on the active desktop.

## Build and validate

```sh
python3 theme/scripts/render-assets.py
python3 theme/scripts/validate.py
python3 theme/scripts/build-package.py
```

These commands write only under this project (`theme/source/` for rendered deliverables, `build/`, and `dist/`). The build refuses to overwrite existing outputs. It does not use `sudo`, install packages, or modify desktop configuration. See `docs/` and `preview/README.md` before previewing or installing in a disposable VM.
