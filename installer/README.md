# Micorid OS installer

The Micorid installer is the part of the project that will guide someone through installing Micorid OS on a computer.

## Current status

**Phase 4 has started. The installer is not ready to install an operating system yet.**

The installer foundation establishes the framework, project-specific configuration location, safety rules, and validation. It now includes a read-only firmware-mode check and a package audit that inventories the Calamares modules supplied by Debian 13. Neither feature scans, formats, repartitions, or writes to any disk.

## Installer foundation

Micorid will use **Calamares**, the established graphical installer framework available in Debian 13 (Trixie). Micorid will provide its own branding and configuration rather than modifying Calamares itself.

Why this approach:

- It gives Micorid a real graphical installer framework instead of making us invent disk-management and installation machinery from scratch.
- Debian 13 provides a packaged Calamares release built for the Debian ecosystem.
- Its modular design lets Micorid configure the welcome, language, keyboard, disk, user, installation, and completion steps.
- The project can focus on making the installation experience clear, safe, and recognisably Micorid.

The selected Debian package is currently **Calamares 3.3.14-1**. The exact package version and module availability are checked by the repository audit against the Debian 13 package installed in CI. The same audit must be repeated in the final live-image environment.

## Planned installation journey

1. Welcome and installation readiness.
2. Language, region, and keyboard.
3. Installation destination and disk layout.
4. User name, computer name, and password.
5. A clear review of the choices before installation begins.
6. Installation progress and final restart prompt.
7. First-start checks after the installed system boots.

The exact page order may change after the first virtual-machine prototype.

## Disk safety rules

- The installer must clearly identify the selected physical drive and its capacity.
- No disk may be changed before the user reaches the final review and explicitly confirms the installation.
- The review page must explain when existing data on the selected drive will be erased.
- Automatic partitioning must never be described as data-preserving unless that behavior has been verified.
- Manual partitioning must not be enabled until its full workflow has been tested.
- Installation testing starts in disposable virtual machines with throwaway virtual disks.
- Real computers and the maintainer's everyday installation are out of scope for early development tests.

## Firmware boot-mode check

Micorid now includes a small read-only preflight script that checks Linux system information to identify the current boot mode. It reports **UEFI**, **Legacy BIOS**, or **Unknown** when the required system information is unavailable.

Run it from the repository root:

```sh
python3 installer/scripts/detect-boot-mode.py
```

This reports how the live environment was started. It does not install GRUB, create or change an EFI System Partition, modify firmware settings, or prove that an installation can boot. Automated tests use temporary folders to simulate the available system information.

## Calamares module availability audit

The repository includes a list of module IDs needed for the planned installation journey. The audit script inspects the installed Debian package and reports which module folders are present. It recognises both Python modules (identified by their `module.desc` file) and compiled modules (identified by their plugin files):

```sh
sudo apt install calamares
python3 installer/scripts/audit-calamares-modules.py
```

The audit checks package files only. Calamares includes both Python-based modules and compiled shared-library modules, so the audit uses module descriptors as well as compiled plugin filenames. It does not load the modules, confirm that their settings are correct, launch the graphical installer, or install an operating system. A module being present does not mean it is safe or ready to use. The list is a planning baseline and must be confirmed again inside the eventual live ISO.

## What this milestone does not do

- It does not install Calamares on a computer.
- It does not enable an installer launcher in a live desktop.
- It does not partition or format disks.
- It does not create user accounts.
- It does not install GRUB or configure UEFI for an installed system.
- It does not create a bootable ISO.

Those features will be added in later, separately reviewed milestones.

## Developer checks

Run the foundation validator and unit tests from the repository root:

```sh
python3 installer/scripts/validate.py
python3 -m unittest discover -s installer/tests -v
```

These checks validate project metadata, required files, and unit-test behaviour. The package audit additionally checks installed Calamares module descriptors and compiled plugin filenames in Debian CI. None of these checks launches the graphical installer or tests disk operations, bootloader installation, or a real installation.

## References

- [Debian 13 Calamares package](https://packages.debian.org/trixie/utils/calamares)
- [Calamares deployment configuration guide](https://calamares.codeberg.page/docs/deploy-configuration/)
- [Calamares module architecture](https://github.com/calamares/calamares/blob/calamares/src/modules/README.md)
- [Debian live installation images](https://www.debian.org/CD/live/)
