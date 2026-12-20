# Plasma 6.3.6 package structure

The source package is `source/plasma/look-and-feel/org.micorid.horizon/`, with a Plasma 6 `manifest.json` declaring `KPackageStructure: Plasma/LookAndFeel`, `contents/defaults`, and `contents/layouts/org.kde.plasma.desktop-layout.js`. The layout uses native Kickoff, App Menu, System Tray, Digital Clock, and Icons-Only Task Manager widgets; no third-party dock is required.

The companion Plasma Style is in `source/plasma/desktoptheme/MicoridHorizon/` with `metadata.json`, `plasmarc`, and FrameSvg assets. Window controls are an Aurorae SVG theme in `source/aurorae/MicoridHorizon/`. Static icon, wallpaper, palette, and optional GRUB/Plymouth assets have independent standard destinations defined in `install-manifest.tsv`.

The Debian package is data-only. It does not run panel scripts at install time, change SDDM/GRUB/Plymouth selection, write to `/etc`, alter a user's Plasma configuration, or rebuild the initramfs. The Global Theme layout and wallpaper are applied only if a user explicitly selects the theme. The old draft `source/identity/micorid-symbol.svg` and previous unversioned color schemes are excluded.

See `../docs/INSTALL.md`, `../docs/ROLLBACK.md`, and `../docs/STATUS.md` for use boundaries and unfinished integration components.
