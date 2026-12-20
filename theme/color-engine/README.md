# Micorid Horizon palette engine

The palette engine is local and user-scoped. It does not need root privileges, a network connection, or a resident daemon.

## Requirements

- Python 3.10+
- KDE Plasma 6 with `plasma-apply-colorscheme`
- ImageMagick 7 (`magick`) for wallpaper extraction

The Debian package installs the engine under `/usr/share/micorid-horizon/color-engine/`.

## Commands

```sh
# Preview without changing the desktop
python3 horizon_palette.py preview --wallpaper "$HOME/Pictures/wallpaper.jpg"

# Curated presets
python3 horizon_palette.py preset midnight-aurora
python3 horizon_palette.py preview
python3 horizon_palette.py apply

# Manual accent
python3 horizon_palette.py manual '#C58B55'
python3 horizon_palette.py apply

# Wallpaper-derived palette
python3 horizon_palette.py mode wallpaper
python3 horizon_palette.py preview --wallpaper "$HOME/Pictures/wallpaper.jpg"
python3 horizon_palette.py apply --wallpaper "$HOME/Pictures/wallpaper.jpg"
```

Preview is non-destructive. Apply writes a generated KDE `.colors` file only under `~/.local/share/color-schemes/` and asks Plasma to apply it. Mode and accent are stored in `~/.config/micorid-horizon/colors.json` with user-only permissions.

## Automatic wallpaper updates

The Horizon 0.3 KCM can enable a systemd **user** path unit. It watches `~/.config/plasma-org.kde.plasma.desktop-appletsrc`, then starts a oneshot service that reads local image wallpaper paths and invokes:

```sh
python3 /usr/share/micorid-horizon/color-engine/horizon_palette.py wallpaper-changed "/path/to/wallpaper.jpg"
```

The engine applies a new palette only while wallpaper mode and the explicit auto-update preference are both active. Manual, default, and preset modes are never overridden. Disabling the switch disables the user path unit and turns off the engine preference. No root service or always-running daemon is installed.

On multi-monitor desktops, the current prototype uses the first configured local image wallpaper. Other wallpaper plugin types and remote wallpaper URLs are ignored.

## Appearance controller

The native **Micorid Horizon** System Settings module is built from `theme/appearance-kcm/`. It calls the palette engine without a shell, and the engine remains the single source of truth for saved palette state.

The current KDE writer applies the dark Horizon colour-scheme template. GTK synchronization and light-mode application remain future work.
