# Isolated preview workflow

Do not test panel layout or color activation in the active desktop. Applying a Global Theme can replace the current panel layout and wallpaper.

1. Build the package from the repository root.
2. Start a disposable Debian 13 VM with KDE Plasma 6.3.6 on Wayland and take a VM snapshot.
3. Create a throwaway user, install the `.deb` in that VM, and apply Micorid Horizon from System Settings → Appearance → Global Theme.
4. Verify launcher, tray, calendar, dock pinning/running indicators, keyboard navigation, high-DPI scaling, multiple displays, Breeze fallback, and memory use. Restore the snapshot after the preview.

The project also supports installing the Global Theme package into this directory only for metadata checks:

```sh
kpackagetool6 --type Plasma/LookAndFeel \
  --packageroot "$PWD/theme/preview/package-root" \
  --install "$PWD/theme/source/plasma/look-and-feel/org.micorid.horizon"
```

This writes only inside the project. It does not apply the theme or launch another Plasma shell. No helper script starts or replaces the active desktop.
