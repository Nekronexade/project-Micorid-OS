# Calamares branding preview in a disposable VM

This guide is the next safe test for the Micorid Horizon installer artwork and branding package.

**Important:** this is an artwork and package-preview task, not an operating-system installation test. Do not point Calamares at a real disk. The Micorid installer is still inactive and does not yet have an active `settings.conf`.

## What this preview can prove

- The Debian package can be installed in a disposable Debian 13 test environment.
- The package places the branding descriptor and two SVG files in the expected Calamares branding directory.
- The SVG artwork opens and is legible at normal viewing sizes.
- The package can be removed cleanly from the disposable VM.

## What it cannot prove yet

- That Calamares loads the Micorid branding component.
- That the final installer window, sidebar, navigation, or welcome page renders correctly.
- That any installer page or installation job works.
- That UEFI, partitioning, account creation, bootloader installation, or a full installation works.

A true in-Calamares preview requires a separately reviewed, temporary configuration that selects the branding component. Do not invent or activate that configuration as part of this artwork-only check.

## VM safety setup

1. Create a new disposable Debian 13 (Trixie) virtual machine. Do not reuse a VM containing personal files.
2. Keep its virtual disk separate from the host's physical drives. Do not enable raw-disk passthrough.
3. Take a VM snapshot before installing the test package.
4. Use the VM's normal graphical desktop. Network access may be enabled to install Debian packages.
5. Do not launch an installation workflow, open partition tools, or attach a physical disk.
6. If the VM is low on memory, close other applications on the host before starting it. Do not reduce host memory to an unsafe level just to run this test.

## Prepare the package

Build the package from a clean checkout of this repository, or transfer the already-built package into the disposable VM using a method that does not expose host disks.

From the repository root:

```sh
python3 installer/scripts/build-branding-package.py --output-dir /tmp/micorid-installer-packages
```

Inspect the package before installing it:

```sh
dpkg-deb --info /tmp/micorid-installer-packages/micorid-calamares-branding_0.1.0_all.deb
dpkg-deb --contents /tmp/micorid-installer-packages/micorid-calamares-branding_0.1.0_all.deb
```

Confirm that the payload contains only the expected branding directory and these three files:

- `branding.desc`
- `micorid-horizon-app-icon.svg`
- `micorid-horizon-boot-logo.svg`

The package must not contain maintainer scripts, services, an installer launcher, or an active `settings.conf`.

## Install and inspect inside the disposable VM

Copy the package into the VM, then install it there only:

```sh
sudo apt install ./micorid-calamares-branding_0.1.0_all.deb
dpkg -L micorid-calamares-branding
```

Check that the installed files are under:

```
/etc/calamares/branding/micorid-horizon/
```

Open both SVG files using the VM's image viewer. Check that they render without errors, that the geometric mark is not clipped, and that the artwork remains readable when displayed smaller. This checks the SVG assets, not the Calamares interface.

Do not create a system-wide `settings.conf` or enable Calamares as an installer during this preview.

## Remove the test package

When the artwork inspection is complete:

```sh
sudo apt remove micorid-calamares-branding
```

The VM can then be reverted to its snapshot or discarded.

## Record the result

Record the following in the PR or test notes:

- Debian version and VM application.
- Package version and whether package installation succeeded.
- Whether all three expected files appeared in the expected directory.
- Whether both SVG files opened successfully.
- Any clipping, scaling, contrast, or readability problems.
- Confirmation that no installer workflow was launched and no disk operation was performed.

Use one of these outcomes:

- **Pass:** package contents and both SVG assets were inspected successfully.
- **Pass with issues:** files opened, but one or more visual corrections are needed.
- **Blocked:** package installation or artwork preview could not be completed.
- **Not tested:** no disposable VM preview has been performed.

Do not mark the Calamares GUI preview as passed based on opening the SVG files. The GUI preview is a later test, after a reviewed temporary configuration is available.
