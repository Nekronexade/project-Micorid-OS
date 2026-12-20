# Micorid Horizon adaptive colour system

**Implementation status:** the first user-scoped palette engine is implemented in `color-engine/`. The graphical Appearance page and automatic Plasma wallpaper-change adapter remain future integration work.

## User-facing modes

The engine supports four palette sources:

1. **Micorid Default**: the standard Horizon midnight-navy and aurora-teal palette.
2. **Wallpaper colours**: a local ImageMagick histogram derives a representative accent from the selected wallpaper.
3. **Manual**: a user-supplied hexadecimal accent. Wallpaper changes do not override this mode.
4. **Presets**: Midnight Aurora, Warm Pearl, Copper Night, Ocean Glass, and Violet Dusk.

The intended settings location is **Micorid Settings → Appearance → Colours**. A future UI should include a wallpaper auto-update toggle, palette preview, explicit Apply action, and intensity control.

## Semantic palette

The engine generates canvas, surface, raised surface, primary and secondary text, border, accent, accent-hover, accent-pressed, text-on-accent, and positive/caution/negative/information roles. It derives light/dark-ready role sets and uses WCAG relative luminance to choose a readable foreground for the accent selection surface. The current KDE writer applies the dark Horizon scheme template; light-mode synchronization is not yet implemented.

## Desktop integration

- A generated KDE colour scheme is written only to `~/.local/share/color-schemes/` and applied with `plasma-apply-colorscheme`.
- Mode and palette state are stored under `~/.config/micorid-horizon/` with user-only permissions.
- No root privileges or system-wide configuration writes are used.
- GTK synchronization is not implemented; individual GTK applications may ignore KDE colour schemes.
- Wallpaper extraction is local. No wallpaper or palette data is uploaded.

## Wallpaper update behavior

The engine provides a `wallpaper-changed PATH` command and an auto-update preference. When auto-update is off, the hook records the wallpaper without changing the palette. When on, it applies a new palette only for wallpaper mode. The Plasma signal adapter that invokes this hook is not included yet, so enabling the preference alone does not install a watcher. No resident background service is added in this prototype.

## Validation and remaining work

Unit tests cover semantic roles, invalid manual colours, accent foreground contrast, presets, and KDE scheme generation. The repository validator runs these tests. Remaining work includes a graphical colour picker/settings surface, Plasma wallpaper-change integration, light-mode application, GTK best-effort synchronization, and VM testing for accessibility and real desktop behavior.
