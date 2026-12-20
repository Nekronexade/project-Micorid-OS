# Micorid Horizon 0.2 Visual Specification

## Identity and reference use

Micorid Horizon uses a midnight-navy desktop atmosphere, teal-lit flowing landscape forms, and a compact geometric emblem. The provided `branding references/logo reference.png`, `wallpaper.jpg`, and `desktop environment reference.jpg` guide mood and layout only. The Micorid emblem is an original four-facet aperture with a small floating diamond; it does not form a letter, and it is not a redraw of the reference. Do not use Apple marks, copied Apple artwork, or the previous draft `source/identity/micorid-symbol.svg` (retained unchanged as a deprecated historical file and excluded from the package).

Current brand artwork is in `source/identity/`. The four separated facets form one open, symmetric symbol: upper facets lean inward, lower facets echo them with a slight outward sweep, and a small diamond sits above the central opening. Keep gaps wide enough to survive 16 px rendering. The symbol is standalone; place the lowercase `micorid` wordmark separately in the system sans-serif, never bake it into the emblem.

## Palette

All values are sRGB. Use semantic roles consistently across Qt, GTK guidance, Plasma, and boot assets.

| Role | Dark | Light |
|---|---|---|
| Canvas | `#0B1420` | `#F5F3EE` |
| Surface | `#121E2B` | `#FFFEFA` |
| Raised surface | `#1B2A38` | `#FFFFFF` |
| Floating surface | `#233442` | `#FFFFFF` |
| Primary text | `#F4F2EA` | `#202B33` |
| Secondary text | `#C1CDD0` | `#4E6067` |
| Tertiary text | `#8FA4AA` | `#687A80` |
| Disabled text | `#6D8188` | `#89979A` |
| Border | `#344A55` | `#D4D9D5` |
| Divider | `#263A45` | `#E5E7E2` |
| Accent | `#55D8C8` | `#08786E` |
| Accent hover | `#79E5D8` | `#06685F` |
| Accent pressed | `#36BFAF` | `#075951` |
| Text on accent | `#092126` | `#FFFFFF` |
| Deep navy | `#0E2030` | `#183448` |
| Aurora blue | `#4E91C4` | `#2B6D9E` |
| Warm pearl | `#F4F2EA` | `#F5F3EE` |
| Copper detail | `#D9A675` | `#87552D` |
| Positive | `#8AD2A0` | `#246B43` |
| Caution | `#EBC777` | `#76520B` |
| Negative | `#F28D88` | `#A6322A` |
| Information | `#8DBBE8` | `#285D91` |

Pair text on filled accent surfaces with `Text on accent`. Never encode status only by color. Keep translucent surfaces opaque enough for text contrast; blur is optional and disabled by default.

## Typography and spacing

- Use the existing Plasma UI font and user scaling. Prefer Noto Sans when already installed; otherwise use the desktop's system sans-serif. Use the system monospace face for code. The package does not bundle fonts.
- Base UI size 10 pt. Scale: 9 pt compact metadata, 10 pt body/control, 11 pt emphasized body, 13 pt section heading, 16 pt page heading, 24 pt welcome heading. Use regular body and medium/semibold headings.
- Use a 4 px spacing grid: 4, 8, 12, 16, 20, 24, 32, 40 px. Controls 32–36 px high; touch targets at least 44 px.
- Radii: 6 px fields, 8 px buttons, 12 px cards, 16 px dialogs, 18 px dock. Keep borders 1 px; use a single subtle shadow for floating surfaces.
- Preserve focus visibility, keyboard access, readable disabled states, and reduced-motion preferences.

## Component behavior

Dark and light themes share layout and icon geometry. Dark is the showcase default, but applying a package must not choose a variant automatically. Use Breeze Qt widget style and Breeze GTK theme as the stable application-style baseline, then synchronize the Horizon color scheme and icon theme. App-specific custom styling is optional and must not reduce contrast or usability.

The top panel is full-width and compact, with launcher and supported global menu at left, system tray and calendar clock at right. The bottom dock is centered, floating, and built from Plasma's Icons-Only Task Manager with four pinned Micorid defaults (Dolphin, Firefox ESR, Konsole, Discover). It stays visible in the prototype; auto-hide/dodge-windows is an optional user choice. Keep KWin effects restrained and do not add a background daemon.

## Adaptive colour direction

The adaptive colour experience is specified in [dynamic-color-system.md](dynamic-color-system.md). The first user-scoped palette engine now provides local wallpaper sampling, manual accents, curated presets, semantic tonal roles, and KDE colour-scheme application. A graphical settings page, Plasma wallpaper-change adapter, light-mode application, and GTK synchronization remain future work.
