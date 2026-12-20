# Micorid Horizon palette engine

The palette engine is a local, user-scoped command-line component. It does not need root privileges, a network connection, a resident daemon, or changes to system-wide KDE/GTK settings.

## Requirements
- Python 3.10+
- KDE Plasma 6 with plasma-apply-colorscheme for applying a generated scheme
- ImageMagick 7 (magick) only for wallpaper extraction

The Debian package installs the engine under /usr/share/micorid-horizon/color-engine/. Run it with:

    python3 /usr/share/micorid-horizon/color-engine/horizon_palette.py status

From a source checkout, use theme/color-engine/horizon_palette.py.

## Commands

    # Preview without changing the desktop
    python3 horizon_palette.py preview --wallpaper "$HOME/Pictures/wallpaper.jpg"

    # Curated presets
    python3 horizon_palette.py preset midnight-aurora
    python3 horizon_palette.py preview
    python3 horizon_palette.py apply

    # Manual accent, never silently overridden by wallpaper changes
    python3 horizon_palette.py manual '#C58B55'
    python3 horizon_palette.py apply

    # Wallpaper-derived palette
    python3 horizon_palette.py mode wallpaper
    python3 horizon_palette.py preview --wallpaper "$HOME/Pictures/wallpaper.jpg"
    python3 horizon_palette.py apply --wallpaper "$HOME/Pictures/wallpaper.jpg"

    # Auto-update preference and integration boundary
    python3 horizon_palette.py auto-update on
    python3 horizon_palette.py auto-update off

Preview is non-destructive. Apply writes a generated KDE .colors file only under ~/.local/share/color-schemes/ and asks Plasma to apply it. Mode and accent are stored in ~/.config/micorid-horizon/colors.json with user-only permissions.

Wallpaper extraction samples a reduced local image histogram, ignores near-black/near-white/low-chroma bins, and selects a representative weighted colour. Semantic roles are derived and the accent foreground is contrast-checked. Extraction failures are reported instead of silently applying an unrelated palette.

## Automatic wallpaper updates

The engine exposes a wallpaper-changed PATH integration command and stores the user's auto-update preference. When auto-update is off, the hook never changes the palette. When on, the hook extracts and applies a new palette only while the selected source is wallpaper. Manual mode is never overridden.

The Plasma wallpaper-change hook and graphical Appearance controls are not included yet. Until that integration is added, users can invoke wallpaper-changed PATH themselves or use apply --wallpaper PATH. Enabling the preference alone does not install a watcher. This avoids adding a resident background service to the lightweight prototype.

The initial engine applies the dark Horizon KDE colour-scheme template. GTK applications may ignore KDE colour-scheme changes; GTK synchronization is best-effort future work. The user's light/dark preference is not changed.
