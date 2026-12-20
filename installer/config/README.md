# Micorid Calamares configuration

This directory is reserved for Micorid-owned Calamares configuration.

The configuration package is intended to install these files under `/etc/calamares/`, separate from the Calamares framework package and its shared modules.

No active `settings.conf` is included in this first milestone. The exact module sequence must be written only after checking the modules shipped by Debian 13's Calamares package and confirming the Micorid live-image installation method.

Do not launch Calamares with an incomplete configuration, and do not copy a third-party distribution's configuration as-is.

Planned contents:

- `settings.conf`: ordered installation pages and jobs.
- `branding/`: Micorid name, artwork, slideshow, and visual styling.
- `modules/`: Micorid-specific settings for supported Calamares modules.

The configuration must remain inactive until a disposable Debian 13 live virtual machine can load it successfully.
