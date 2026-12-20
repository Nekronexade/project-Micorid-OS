# Micorid Horizon 0.3 package installation

Micorid Horizon is an optional KDE desktop component for Micorid OS. The package includes the theme assets, user-scoped palette engine, native System Settings module, and opt-in wallpaper watcher. It does not configure the OS installer or activate SDDM, GRUB, or Plymouth.

## Build

On Debian 13, install the build dependencies:

```sh
sudo apt install build-essential cmake extra-cmake-modules qt6-base-dev qt6-declarative-dev \
  libkf6coreaddons-dev libkf6kcmutils-dev libkf6i18n-dev dpkg-dev imagemagick
```

From the repository root, run:

```sh
python3 theme/scripts/validate.py
python3 theme/scripts/render-assets.py
python3 theme/scripts/build-package.py
```

The package builder compiles the native KCM and writes an architecture-specific package such as `dist/micorid-horizon_0.3.0_amd64.deb`. It refuses to overwrite existing outputs and does not install the package.

## Preview safely

Use a disposable Debian 13 / Plasma 6.3.6 Wayland virtual machine and a throwaway user. Install the package there with `sudo apt install ./micorid-horizon_0.3.0_amd64.deb`, then select **Micorid Horizon** in System Settings → Appearance → Global Theme.

Open System Settings → Personalization → Micorid Horizon to choose the default palette, a preset, a manual accent, or a wallpaper-derived palette. Automatic wallpaper updates are opt-in and only available while wallpaper mode is selected. Enabling the switch activates a systemd user path unit for the current user. On multi-monitor desktops, the prototype uses the first configured local image wallpaper.

Theme selection can replace the test user's panel layout and wallpaper; back up the test profile first. Package installation itself does not activate the Global Theme. Do not use the active Micorid desktop for this preview.

The package does not enable SDDM, GRUB, or Plymouth. GTK presets remain documentation samples and are not copied into active GTK settings paths.
