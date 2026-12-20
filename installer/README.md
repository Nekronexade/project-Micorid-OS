# Micorid OS installer

The Micorid installer is the part of the project that will guide someone through installing Micorid OS on a computer.

## Current status

**Phase 4 is building the installer configuration. The installer is not ready to install an operating system yet.**

The project has selected Debian's Calamares framework, added read-only firmware-mode detection, checked the Debian 13 package's module inventory, and prepared an inactive workflow plan. The first Micorid Horizon Calamares branding component is now present with a product icon, logo, welcome artwork, and colour palette. Neither the branding component nor an installer workflow is activated.

## Installer foundation

Micorid will use **Calamares**, the graphical installer framework available in Debian 13 (Trixie). Micorid will provide its own branding and configuration rather than modifying Calamares itself.

The selected Debian package is currently **Calamares 3.3.14-1**. The package version and module availability are checked in Debian CI. The same audit must be repeated in the final live-image environment.

## Planned installation journey

The current design plan proposes:

1. Welcome and installation readiness.
2. Language, region, and keyboard.
3. Installation destination and disk layout.
4. User name, computer name, and password.
5. A clear review of the choices before installation begins.
6. Installation progress and final restart prompt.
7. First-start checks after the installed system boots.

The exact page and job order must be verified against the actual live image before an active configuration is created. See [the inactive module plan](config/module-plan.json).

## Micorid visual identity

The installer branding component is stored in `config/branding/micorid-horizon/`. It uses the existing Micorid Horizon geometric icon and boot logo, with midnight graphite, warm pearl, aurora teal, and copper accents. The component is a real Calamares branding descriptor, but it is not selected by a live `settings.conf` and has not yet been visually tested inside Calamares. A staging manifest now records its intended destination under `/etc/calamares/branding/micorid-horizon/`.

To prepare a disposable package directory, run:

```sh
python3 installer/scripts/stage-branding.py --output-root /tmp/micorid-installer-root
```

This copies the branding files beneath the directory you provide. It does not install anything or change the running system. If files already exist in that staging directory, the script stops rather than replacing them. Use a fresh temporary directory for a clean preview.

### Build the Debian branding package

The repository also includes a package builder. It creates a standard architecture-independent Debian package (`.deb`) containing only the three Micorid Horizon branding files:

```sh
python3 installer/scripts/build-branding-package.py --output-dir /tmp/micorid-installer-packages
dpkg-deb --info /tmp/micorid-installer-packages/micorid-calamares-branding_0.1.0_all.deb
dpkg-deb --contents /tmp/micorid-installer-packages/micorid-calamares-branding_0.1.0_all.deb
```

The package depends on the selected Calamares version and places its files under `/etc/calamares/branding/micorid-horizon/`. The builder uses a temporary package directory and writes the finished `.deb` only to the output directory you choose. It does not install the package, run package scripts, enable Calamares, or create an active `settings.conf`. The package must be inspected and previewed in a disposable Debian 13 live VM before it is considered ready for ISO integration.

For a safe, step-by-step package and artwork inspection, follow the [branding VM preview guide](docs/BRANDING-VM-PREVIEW.md). That guide deliberately distinguishes an SVG artwork check from a real Calamares GUI preview. The latter remains blocked until a temporary configuration has been separately reviewed.

## Disk safety rules

- The installer must clearly identify the selected physical drive and its capacity.
- No disk may be changed before the user reviews the final choices and explicitly confirms the installation.
- The review page must explain when existing data on the selected drive will be erased.
- Automatic partitioning must never be described as data-preserving unless that behaviour has been verified.
- Manual partitioning must not be enabled until its full workflow has been tested.
- Installation testing starts in disposable virtual machines with throwaway virtual disks.
- Real computers and the maintainer's everyday installation are out of scope for early development tests.

## Firmware boot-mode check

Micorid includes a read-only preflight script that reports **UEFI**, **Legacy BIOS**, or **Unknown** based on Linux system information:

```sh
python3 installer/scripts/detect-boot-mode.py
```

It does not install GRUB, change firmware settings, or prove that an installation can boot.

## Calamares module availability audit

The module audit inspects the installed Debian package and recognises Python modules through their `module.desc` files as well as compiled plugin files:

```sh
sudo apt install calamares
python3 installer/scripts/audit-calamares-modules.py
```

This checks package contents only. A module being present does not mean it is configured, safe, or ready to use. The inventory must be confirmed again inside the eventual live ISO.

## What this milestone does not do

- It does not install Calamares on a computer or enable an installer launcher.
- It does not provide an active Calamares `settings.conf`.
- It does not partition or format disks.
- It does not create user accounts or install GRUB.
- It does not create a bootable ISO.

Those features will be added in later, separately reviewed milestones.

## Developer checks

Run from the repository root:

```sh
python3 installer/scripts/validate.py
python3 -m unittest discover -s installer/tests -v
```

These checks validate source files, planning manifests, and the safe branding staging helper. They do not launch Calamares or test disk operations, account creation, bootloader installation, or a real installation. The staging helper writes only below the output directory you explicitly provide.

## References

- [Debian 13 Calamares package](https://packages.debian.org/trixie/utils/calamares)
- [Calamares deployment configuration guide](https://calamares.codeberg.page/docs/deploy-configuration/)
- [Calamares module architecture](https://github.com/calamares/calamares/blob/calamares/src/modules/README.md)
- [Debian live installation images](https://www.debian.org/CD/live/)
