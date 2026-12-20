# Palette engine implementation notes

- Source modes: Micorid default, wallpaper, manual, and named presets.
- Semantic roles: canvas, surface, raised surface, primary/secondary text, border, accent states, on-accent foreground, and positive/caution/negative/information roles.
- Wallpaper extraction: ImageMagick 7 local histogram, resized to 64x64 and quantized to 16 colours before candidate scoring.
- Contrast: WCAG relative luminance selects a dark or light foreground for the accent selection surface; tests enforce a 4.5:1 minimum.
- Persistence: JSON under ~/.config/micorid-horizon/, written atomically with mode 0600; directory mode 0700.
- Application: generated KDE colour scheme under ~/.local/share/color-schemes/, then plasma-apply-colorscheme.
- Safety: no sudo, system configuration writes, package installation, wallpaper uploads, or always-on process.
- Known gap: no Plasma wallpaper-change signal adapter or graphical Appearance page yet. The wallpaper-changed command is the intended integration boundary.
