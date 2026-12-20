# Micorid Horizon 0.2 package installation

Micorid OS is a full independent distribution; this package supplies only its optional desktop theme and assets. It leaves Debian package management and OS-level image configuration in control.

## Build

From the repository root, run `python3 theme/scripts/validate.py`, `python3 theme/scripts/render-assets.py`, then `python3 theme/scripts/build-package.py`. The build requires Python 3 and `dpkg-deb`; rendering requires ImageMagick 7 (`magick`) with SVG support. These tools must already be available; scripts do not install them. The package is written to `dist/micorid-horizon_0.2.0_all.deb` and refuses to overwrite it.

## Preview safely

Use a disposable Debian 13 / Plasma 6.3.6 Wayland virtual machine and a throwaway user. Install the package there with `sudo apt install ./micorid-horizon_0.2.0_all.deb`, then select **Micorid Horizon** in System Settings → Appearance → Global Theme. Theme selection replaces that test user's panel layout and wallpaper; back up the test profile first. Package installation itself does not activate the theme. Do not use the active Micorid desktop for this preview.

The `.deb` does not enable the SDDM, GRUB, or Plymouth components. GTK presets are documentation samples and are not copied to GTK settings paths.
