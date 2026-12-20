# Installer architecture

## Decision

Use the Debian-packaged **Calamares 3.3.14-1** framework as the graphical installer engine for the Debian 13 (Trixie) target.

Micorid owns the distribution configuration, branding, package selection, live-image integration, and user-facing documentation. Calamares remains a separately maintained system package.

## Why Calamares

Calamares is a distribution-independent installer framework designed for live media. Its modules provide reusable installation pages and installation jobs. This is a better foundation for Micorid than writing a disk partitioner, filesystem setup engine, account creator, and bootloader installer from scratch.

Debian 13 publishes Calamares in its package archive. The Debian live installation images also use Calamares, which makes it a relevant framework for a Debian-based live system.

## Configuration boundary

The Micorid configuration will be packaged separately from the Calamares program and deployed under:

- Distribution configuration: `/etc/calamares/`
- Calamares framework and shared modules: supplied by Debian packages.

Do not patch or replace files owned by the Calamares package. Keep Micorid branding and module configuration in the distribution-owned configuration package.

## Planned components

| Component | Responsibility | Status |
|---|---|---|
| Framework selection | Use Debian's Calamares package | Selected |
| Micorid configuration package | Ship settings and module configuration | Planned |
| Branding | Name, logo, artwork, colours, slideshow | Planned |
| Welcome and locale pages | Explain the install and collect locale settings | Planned |
| Keyboard page | Select keyboard layout | Planned |
| Partition page | Present safe disk choices | Not implemented |
| User page | Collect account details | Not implemented |
| Install jobs | Install the Micorid live system to the target | Not implemented |
| Firmware mode detection | Read-only UEFI or legacy BIOS detection in the live environment | Implemented; source tests only |
| Bootloader | Configure UEFI and supported legacy boot on the installed system | Not implemented |
| First boot | Verify and finish initial system setup | Not implemented |

## Firmware preflight

Before the installer configuration is enabled, Micorid can run `installer/scripts/detect-boot-mode.py` to report whether the live environment was booted in UEFI or legacy BIOS mode. It reads `/sys/firmware/efi` and does not change firmware, boot entries, partitions, or disks. If the relevant sysfs information is unavailable, it reports an unknown state rather than guessing.

This check is informational only. It is not a bootloader installer and does not establish that the target system has a valid EFI System Partition. UEFI and legacy bootloader installation remain separate, unimplemented work.

## Debian package module audit

`installer/module-audit.json` records the module IDs required by the proposed flow. `installer/scripts/audit-calamares-modules.py` reads the installed package file list with `dpkg-query` and extracts module IDs from Calamares `module.desc` files and compiled plugin filenames. This matters because several Debian modules, including bootloader, fstab, mount, and unpackfs, are Python modules rather than compiled plugins. CI installs the Debian Trixie Calamares package and runs this inventory check.

This is a package-content check only. It does not prove that a module loads, that its configuration is valid, or that the installation workflow is safe. Module presence is not permission to enable a module. The final configuration must be checked in a disposable Debian 13 live VM before use. No active `settings.conf` is created by this milestone.

## Installation sequence

The intended Calamares flow is:

1. Show welcome, locale, keyboard, partition, user, and summary pages.
2. Ask the user to confirm the reviewed installation choices.
3. Run the configured installation jobs.
4. Show a completion page and offer restart.

The final module list and exact job order must be based on the installed Debian 13 Calamares modules and the final Micorid live-image layout. Do not copy a sample configuration and assume it is production-ready.

## Privilege and safety boundary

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

## Version compatibility

The initial target is Debian 13 Trixie with its repository-provided Calamares 3.3.14-1 package. Recheck the package version, Qt runtime, module paths, and available modules when building the live image. Do not assume that configuration examples from another Calamares release are compatible.

## Testing layers

1. **Source validation:** validate Micorid-owned metadata and configuration files.
2. **Package inspection:** confirm files land in the Micorid-owned configuration directory and do not overwrite Calamares-owned files.
3. **Framework startup:** launch Calamares in a disposable Debian 13 live VM and check that all configured modules load.
4. **Non-destructive page review:** test the welcome, locale, keyboard, user, and summary pages without starting an installation.
5. **Disk workflow:** test only with disposable virtual disks, including cancellation and failure cases.
6. **Full install:** install to a disposable VM disk, then verify boot, accounts, desktop, networking, and recovery behavior.

Passing an earlier layer does not imply that later layers passed.
