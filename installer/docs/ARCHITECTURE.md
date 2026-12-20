# Installer architecture

## Decision

Use the Debian-packaged **Calamares 3.3.14-1** framework as the graphical installer engine for the Debian 13 (Trixie) target.

Micorid owns the distribution configuration, branding, package selection, live-image integration, and user-facing documentation. Calamares remains a separately maintained system package.

## Configuration boundary

The eventual Micorid configuration package will deploy approved files under `/etc/calamares/`. It must not patch or replace files owned by the Debian Calamares package.

The current `installer/config/` directory contains planning manifests and an inactive branding component:

- `module-plan.json` records proposed view and job modules and their intended roles.
- `branding.json` records the visual direction and artwork/accessibility requirements.
- `branding/micorid-horizon/` contains a Calamares branding descriptor and Micorid SVG artwork.
- The branding component is not selected by an active `settings.conf`.
- No active `settings.conf` or module settings are shipped at this stage.

## Proposed module workflow

The planning manifest separates the user-facing pages from installation jobs. The proposed pages cover welcome, locale, keyboard, partition choices, user details, summary, and completion. The proposed jobs cover mounting approved target filesystems, unpacking the live system, writing filesystem mount configuration, and installing a bootloader.

This list is based on the Debian package inventory, not on a successful module-load test. The actual module names, settings, dependencies, and job order must be confirmed in the future Micorid live image. Do not treat package presence as permission to enable a module.

## Branding implementation

The branding component is named `micorid-horizon` and contains:

- A Calamares `branding.desc` descriptor for Micorid OS.
- The Micorid Horizon geometric app icon.
- The Micorid Horizon boot logo used as the welcome artwork.
- A dark graphite and aurora-teal sidebar palette, with warm pearl text and copper retained in the artwork.

The descriptor follows the Calamares branding component format. It is not active because no Micorid `settings.conf` selects it. SVG rendering must be confirmed in the final live image; if the required Qt SVG support is absent, the package should ship raster versions instead. This source-level milestone does not claim a successful Calamares GUI preview.

## Branding package staging

`installer/package/branding-files.json` records the component files and their intended destination under `/etc/calamares/branding/micorid-horizon/`. Debian Trixie Calamares 3.3.14 documents `/etc/calamares/branding` as a supported branding lookup location, taking precedence over the shared location. The `stage-branding.py` helper copies the listed files only beneath a caller-supplied build root. It refuses path traversal and existing-file overwrites unless `--force` is supplied. It does not install files, write to `/etc`, select the component, or activate Calamares. The `build-branding-package.py` helper wraps that staging step in a Debian package build. The resulting architecture-independent package contains only the three branding files and a control record; it has no maintainer scripts, service hooks, or installer launcher. Its dependency records the selected Calamares version. The package is built into a caller-selected output directory and is never installed by the build helper. CI inspects its metadata and payload.

The [branding VM preview guide](BRANDING-VM-PREVIEW.md) describes how to install and inspect the package only inside a disposable Debian 13 VM, check the SVG artwork, and remove the package afterward. Opening the SVGs verifies the artwork files only. It is not a Calamares GUI preview. A real framework preview still requires a separately reviewed temporary configuration that selects the branding component; no active configuration is shipped now.

## Firmware preflight

`installer/scripts/detect-boot-mode.py` reports whether the live environment was booted in UEFI or legacy BIOS mode by reading `/sys/firmware/efi`. It does not change firmware, boot entries, partitions, or disks. If the relevant system information is unavailable, it reports an unknown state rather than guessing.

This check is informational only. It is not a bootloader installer and does not establish that the target system has a valid EFI System Partition.

## Debian package module audit

`installer/module-audit.json` records the module IDs required by the proposed flow. `installer/scripts/audit-calamares-modules.py` reads the installed package file list with `dpkg-query` and extracts module IDs from Calamares `module.desc` files and compiled plugin filenames. CI installs the Debian Trixie Calamares package and runs this inventory check.

This is a package-content check only. It does not prove that a module loads, that its configuration is valid, or that the installation workflow is safe. The final configuration must be checked in a disposable Debian 13 live VM before use.

## Privilege and disk-safety boundary

Calamares will perform privileged installation work only when launched from the live installer environment. The project must not add a background service that can format disks, must not auto-start destructive jobs, and must not silently choose a disk.

Before any disk-writing implementation is accepted, tests must cover:

- No disk selected.
- Multiple disks present.
- Existing operating systems and data on other disks.
- UEFI firmware with and without an existing EFI System Partition.
- Unsupported or insufficient disk layouts.
- User cancellation before final confirmation.
- Failure during installation and a clear error path.

All early tests use disposable VM disks. Real hardware testing happens only after the VM workflow is reviewed.

## Testing layers

1. **Source validation:** validate Micorid-owned metadata, manifests, and branding assets.
2. **Package inspection:** confirm files land in the Micorid-owned configuration directory and do not overwrite Calamares-owned files.
3. **Artwork preview:** install the branding package in a disposable Debian 13 VM and inspect both SVG files. Follow `BRANDING-VM-PREVIEW.md`.
4. **Framework startup:** after a temporary configuration has been separately reviewed, launch Calamares in a disposable Debian 13 live VM and check that the branding and configured modules load.
5. **Non-destructive page review:** test the welcome, locale, keyboard, user, and summary pages without starting an installation.
6. **Disk workflow:** test only with disposable virtual disks, including cancellation and failure cases.
7. **Full install:** install to a disposable VM disk, then verify boot, accounts, desktop, networking, and recovery behaviour.

Passing an earlier layer does not imply that later layers passed.
