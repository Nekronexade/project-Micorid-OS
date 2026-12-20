# Repository Guidelines

## Project Structure

Micorid OS is an independent Debian-based distribution; `theme/` contains the Micorid Horizon desktop component, not the OS build system. Design decisions are in `theme/design/`; editable theme, icon, wallpaper, boot, and GTK assets are in `theme/source/`; Debian package metadata and install mappings are in `theme/packaging/`; build and validation helpers are in `theme/scripts/`; isolated preview guidance is in `theme/preview/`. Keep supplied `theme/branding references/` images unchanged and use them only as visual references.

## Build and Validation

Run from the repository root:

```sh
python3 theme/scripts/render-assets.py
python3 theme/scripts/validate.py
python3 theme/scripts/build-package.py
```

Rendering needs an already-installed ImageMagick 7 `magick` binary with SVG support. Packaging needs `dpkg-deb`. Scripts write only under the repository and refuse to overwrite outputs. They do not use sudo, install packages, activate Plasma themes, or edit system configuration.

## Theme and Asset Conventions

Target KDE Plasma 6.3.6 on Wayland. Keep the Micorid emblem geometric and original; do not use letter-shaped marks, Apple logos, or copied Apple artwork. Favor static SVG and optimized raster assets, standard KDE package locations, Breeze fallbacks, and no resident helper service. Keep distribution work Debian-compatible and retain `apt`/`dpkg`; do not invent a replacement package manager or add infrastructure outside this component without an OS-level requirement.

## Testing and Safety

Run the structural validator and inspect package contents before proposing a release. Visual and interaction checks belong in a disposable Debian 13 / Plasma 6.3.6 VM as described in `theme/preview/README.md`. Never apply the Global Theme, replace the active shell, change SDDM/GRUB/Plymouth settings, or write to the host's KDE/GTK configuration during development. Mark unimplemented or untested login and boot components clearly.

## Commits and Reviews

Use short imperative commit subjects (for example, `Add Horizon Plasma theme prototype`). Describe changed components, validation performed, and remaining compatibility limits in review notes. Include a preview image for visible desktop changes.
