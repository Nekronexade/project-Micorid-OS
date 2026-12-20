# Micorid Horizon adaptive colour system

**Implementation status:** the user-scoped palette engine and first native KDE System Settings controller are implemented in source. The KCM build and Plasma runtime behavior still require validation on Debian 13 / Plasma 6.3.6.

## User-facing modes

1. **Micorid Default:** the standard Horizon midnight-navy and aurora-teal palette.
2. **Wallpaper colours:** local ImageMagick histogram extraction derives a representative accent from the selected wallpaper.
3. **Manual:** a user-supplied hexadecimal accent. Wallpaper changes never override this mode.
4. **Presets:** Midnight Aurora, Warm Pearl, Copper Night, Ocean Glass, and Violet Dusk.

The native **Micorid Horizon** KCM is designed for KDE System Settings under Personalization. It provides preset selection, manual accent entry, a local wallpaper picker, wallpaper extraction, and an explicit automatic-update switch.

## Semantic palette

The engine generates canvas, surface, raised surface, primary and secondary text, border, accent, accent-hover, accent-pressed, text-on-accent, and positive/caution/negative/information roles. It uses WCAG relative luminance to choose a readable foreground for the accent selection surface. The current KDE writer applies the dark Horizon scheme template; light-mode synchronization is not implemented.

## Desktop integration

- Generated KDE colour schemes are written only to `~/.local/share/color-schemes/` and applied with `plasma-apply-colorscheme`.
- Mode and palette state are stored under `~/.config/micorid-horizon/` with user-only permissions.
- The KCM calls the engine with QProcess argument lists, not through a shell.
- No root privileges or system-wide user-preference writes are required.
- GTK synchronization is not implemented; individual GTK applications may ignore KDE colour schemes.
- Wallpaper extraction is local. No wallpaper or palette data is uploaded.

## Wallpaper update behavior

The controller enables/disables a systemd **user** path unit. It watches `~/.config/plasma-org.kde.plasma.desktop-appletsrc` and starts a oneshot user service after Plasma updates that file. The service reads local image wallpaper paths and invokes `wallpaper-changed PATH`. The engine applies a new palette only if the selected mode is wallpaper and the explicit auto-update preference is on. Manual, default, and preset modes are protected.

The current prototype uses the first configured local image wallpaper when multiple monitors have different backgrounds. It does not run a permanent daemon.

## Validation and remaining work

Unit tests cover semantic roles, invalid manual colours, contrast, presets, wallpaper-mode guards, KDE scheme generation, and parsing of Plasma wallpaper configuration. The repository validator checks Python syntax and required integration files. Remaining work includes compiling/loading the KCM, Plasma VM testing, light-mode application, GTK best-effort synchronization, multi-monitor wallpaper selection, and accessibility/performance review.
