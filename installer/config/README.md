# Micorid Calamares configuration

This directory contains Micorid-owned planning files for the future Calamares configuration.

The eventual configuration package is intended to install approved files under `/etc/calamares/`. It must remain separate from the Calamares program and shared modules supplied by Debian.

## Files in this directory

- **`module-plan.json`** describes the proposed installer pages and installation jobs. Every item is a planning entry only. Nothing in this file is enabled.
- **`branding.json`** records the Micorid Horizon visual direction and the artwork and accessibility requirements for the future installer.
- **`README.md`** explains the boundary between planning and an active installer configuration.

## Why there is no settings.conf yet

Calamares can perform privileged installation work. A settings file can connect pages and jobs into a real installation workflow, so it must not be added casually or enabled before the full live-image layout and module settings are understood.

This milestone deliberately does **not** include an active `settings.conf`, module settings, an installer launcher, or disk-writing code. The JSON files here are design records, not files that Calamares can execute.

## What must happen before activation

1. Confirm module names and settings against Debian 13's exact Calamares package inside the Micorid live image.
2. Create the Micorid branding assets and check their readability.
3. Review the page and job sequence against the actual live filesystem layout.
4. Validate the configuration by starting Calamares in a disposable Debian 13 live virtual machine.
5. Test non-destructive pages before any disk-writing workflow is introduced.
6. Test every disk-writing path only with disposable virtual disks and explicit confirmation.

A module appearing in the package inventory does not mean it is configured, safe, or ready to use.
