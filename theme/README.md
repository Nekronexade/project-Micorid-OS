# Micorid Horizon 0.3

Micorid Horizon is the KDE Plasma desktop experience for Micorid OS. It targets KDE Plasma 6.3.6 on Wayland and uses an original geometric Micorid emblem with a midnight-navy, aurora-teal and warm-pearl visual identity.

The 0.3 source includes editable identity assets, wallpapers, dark/light KDE colour schemes, the Plasma Global Theme and native layout prototype, Aurorae window-decoration prototype, icon assets, a user-scoped adaptive palette engine, a native System Settings KCM, and an opt-in user-level wallpaper-change watcher.

## Appearance controller

The native **Micorid Horizon** module is designed to appear in KDE System Settings under Personalization. It provides the default palette, five presets, manual hexadecimal accents, wallpaper-derived colours, and an opt-in wallpaper auto-update switch. It calls the existing Python engine without a shell, stores preferences in the user's configuration directory, and applies only the user's generated KDE colour scheme.

Automatic updates use a systemd user path unit to watch `~/.config/plasma-org.kde.plasma.desktop-appletsrc`. A oneshot user service reads local image wallpaper paths and invokes the palette engine. The engine itself guards the operation so manual/default/preset modes are never overwritten. The current multi-monitor prototype selects the first configured local image wallpaper.

## Package and build

The Debian package is architecture-specific because the System Settings module is a compiled KF6 plugin. Build dependencies include CMake, Extra CMake Modules, Qt 6 development files, and KDE Frameworks 6 development files (KCMUtils and I18n). Runtime dependencies include Plasma, System Settings, the required QML modules, Python 3, systemd, and ImageMagick for wallpaper extraction.

From the repository root:

```sh
python3 theme/scripts/render-assets.py
python3 theme/scripts/validate.py
python3 theme/scripts/build-package.py
```

The build writes under `build/` and `dist/`, refuses to overwrite existing outputs, and does not install packages or modify desktop settings.

## Source map

- `appearance-kcm/` — native KF6 QML System Settings module.
- `color-engine/` — user-scoped palette generator, KDE colour-scheme writer, wallpaper watcher, and unit tests.
- `source/systemd/user/` — user-level wallpaper path/service units.
- `design/` — identity, palette, type, layout, wallpaper, and adaptive-colour specifications.
- `source/identity/`, `source/wallpapers/`, `source/icons/` — original vector masters and hicolor assets.
- `source/plasma/` — Plasma 6 Global Theme, native panel layout, and desktop style.
- `source/aurorae/` — SVG window decoration.
- `source/color-schemes/` — dark and light KDE colour schemes.
- `source/gtk/` — copyable appearance presets; never installed to active GTK configuration paths.
- `source/boot/` — GRUB and Plymouth visual prototypes; activation remains blocked on recovery and encrypted-volume testing. `source/sddm/` — first standalone login greeter source; runtime testing remains required. `source/splash/` — Plasma splash implementation is still planned.
- `packaging/` — install manifest, Debian metadata, compatibility and rollback docs.
- `scripts/` — safe local validation, asset rendering, and package build tools.
- `preview/` — isolated preview instructions.

## Known limits

The KCM and Debian package now compile in CI, but have not yet been tested in a Debian 13 / Plasma 6.3.6 VM. Wallpaper watching currently uses the first configured local image wallpaper on multi-monitor desktops. Light-mode palette generation, GTK synchronization, custom dock magnification, and bespoke app controls remain future work. The first experimental live ISO pipeline is being added separately; the ISO is not an installer or stable release. SDDM, GRUB, and Plymouth are not activated by this package. The SDDM greeter now has a source implementation but has not been runtime-tested; the Plasma splash remains unimplemented.
