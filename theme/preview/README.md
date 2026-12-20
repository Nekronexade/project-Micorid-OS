# Isolated preview workflow

Do not test panel layout or colour activation in the active desktop. Applying a Global Theme can replace the current panel layout and wallpaper.

1. Build the architecture-specific Horizon package from the repository root.
2. Start a disposable Debian 13 VM with KDE Plasma 6.3.6 on Wayland and take a VM snapshot.
3. Create a throwaway user and install the `.deb` in that VM.
4. Apply Micorid Horizon from System Settings → Appearance → Global Theme.
5. Open System Settings → Personalization → Micorid Horizon. Test default, all five presets, manual colour entry and picker, wallpaper extraction, and the automatic-update switch.
6. Change the wallpaper and verify that the palette updates only when wallpaper mode and auto-update are both enabled. Disable the watcher and verify it stays disabled after logout/login.
7. Verify launcher, tray, calendar, dock pinning/running indicators, keyboard navigation, high-DPI scaling, multiple displays, Breeze fallback, and memory use. Restore the VM snapshot after the preview.

The project also supports installing the Global Theme package into this directory only for metadata checks:

```sh
kpackagetool6 --type Plasma/LookAndFeel \
  --packageroot "$PWD/theme/preview/package-root" \
  --install "$PWD/theme/source/plasma/look-and-feel/org.micorid.horizon"
```

This writes only inside the project. It does not apply the theme or launch another Plasma shell. No helper script starts or replaces the active desktop.
