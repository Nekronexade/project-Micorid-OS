# Micorid Calamares configuration

This directory contains Micorid-owned planning files and the first inactive Calamares branding component.

The eventual configuration package is intended to install approved files under `/etc/calamares/`. It must remain separate from the Calamares program and shared modules supplied by Debian.

## Files in this directory

- **`module-plan.json`** describes the proposed installer pages and installation jobs. It is a planning record only.
- **`branding.json`** records the Micorid Horizon visual direction and artwork/accessibility requirements.
- **`branding/micorid-horizon/`** contains a Calamares branding descriptor and Micorid SVG artwork. The component is not selected or enabled by an active installer configuration.
- **`../package/branding-files.json`** lists the artwork files and their intended package destination. `../scripts/stage-branding.py` copies them only into a supplied build directory; it never writes to the running system.
- **`README.md`** explains the boundary between planning and an active installer configuration.

## Why there is no settings.conf yet

Calamares can perform privileged installation work. A settings file connects pages and jobs into a real installation workflow, so it must not be added or enabled before the full live-image layout and module settings are understood.

This milestone deliberately does **not** include an active `settings.conf`, module settings, an installer launcher, or disk-writing code. The branding component changes the appearance only; it does not provide an installation workflow.

## What must happen before activation

1. Confirm module names and settings against Debian 13's exact Calamares package inside the Micorid live image.
2. Render and review the branding artwork at the actual installer window size and on HiDPI displays.
3. Stage the branding files into a disposable package root and inspect the resulting file layout.
4. Confirm SVG image support in the live image or provide packaged raster artwork.
5. Review the page and job sequence against the actual live filesystem layout.
6. Validate the configuration by starting Calamares in a disposable Debian 13 live virtual machine.
7. Test non-destructive pages before any disk-writing workflow is introduced.
8. Test every disk-writing path only with disposable virtual disks and explicit confirmation.

A module appearing in the package inventory does not mean it is configured, safe, or ready to use.
