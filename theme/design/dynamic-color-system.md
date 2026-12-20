# Micorid Horizon adaptive colour system

**Status: design specification only.** This document records the intended user experience. Horizon 0.2 does not include a wallpaper colour extractor, live palette service, colour picker UI, or dedicated Appearance settings app.

## User-facing controls

Place the controls under **Micorid Settings → Appearance → Colours** when the settings experience is implemented.

Users must be able to choose one of these sources:

1. **Micorid Default** — the standard Horizon navy/teal palette.
2. **Wallpaper colours** — derive a coordinated palette from the current desktop wallpaper.
3. **Manual** — choose the accent colour and adjust the palette without wallpaper changes overriding it.
4. **Presets** — choose a curated palette such as Midnight Aurora, Warm Pearl, or Copper Night.

Wallpaper mode must include a clearly visible **Automatically update when wallpaper changes** toggle. Users may turn it off and retain the currently selected wallpaper-derived palette. Manual mode must never be silently replaced by a wallpaper update. Provide a preview and an explicit Apply action so changing a wallpaper or previewing a colour does not unexpectedly alter the desktop.

A colour-intensity control may adjust the strength of accent and tonal surfaces while preserving readable text and status colours.

## Palette generation

Generate semantic roles rather than recolouring every widget independently. At minimum, provide:

- canvas, surface, raised surface, and floating surface;
- primary, secondary, tertiary, and disabled text;
- border and divider;
- accent, accent-hover, accent-pressed, and text-on-accent;
- positive, caution, negative, and information roles.

Wallpaper extraction should identify a representative source colour, avoid letting a single bright pixel dominate, and derive coordinated light and dark tonal palettes. Keep the Micorid Default palette available as a one-click reset.

## Desktop integration

- Export a KDE colour scheme for Plasma and Qt applications.
- Apply GTK 3/4 settings only through supported per-user settings; treat GTK integration as best-effort because individual applications may ignore desktop theme settings.
- Do not claim that every application can be recoloured.
- Persist the selected mode and palette in the user's configuration, not in system-wide files.
- Do not require root privileges for appearance changes.

## Performance, accessibility, and privacy

- No resident background daemon is required for the first implementation. Recalculate only when the user applies a wallpaper, changes the toggle, or requests a new palette.
- Keep extraction local. Do not upload wallpapers or palette data.
- Check foreground/background contrast for every generated semantic pair and retain accessible status distinctions that do not rely on colour alone.
- Respect reduced-motion settings, keyboard navigation, focus visibility, and display scaling.
- Provide a stable fallback to the Micorid Default palette if extraction fails or a wallpaper format cannot be read.

## Acceptance checks for a future implementation

- Turning automatic updates off prevents later wallpaper changes from changing the palette.
- Manual selections remain unchanged after wallpaper changes and logins.
- Preview does not apply until the user confirms.
- Light and dark variants retain readable text and focus indicators.
- Qt/KDE and supported GTK apps receive the expected palette; unsupported apps are clearly treated as exceptions.
- No always-on process or network connection is needed for ordinary palette use.
