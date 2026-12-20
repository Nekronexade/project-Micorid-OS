# Micorid Horizon Experimental Live ISO

This directory defines the first Micorid OS live test image. It is an **experimental desktop preview**, not a finished or installable operating system.

The image is built from Debian 13 (Trixie) with Debian's `live-build` tooling. It is intended for disposable virtual-machine testing, beginning with VirtualBox.

## What is included

- Debian 13 live boot environment.
- KDE Plasma Wayland desktop.
- Micorid Horizon 0.3 package and safe default colour/icon preferences.
- The default application set from [applications/package-profile.json](../applications/package-profile.json), including the basic LibreOffice suite.
- Micorid Store, built from this repository.
- Micorid System Information and Storage Overview.
- PackageKit and Flatpak support. No Flatpak remote is added automatically.
- A visible experimental-build marker.

The Store's package operations, Horizon controller, and utilities are included but have not yet passed interactive VM testing. Treat them as preview software.

## What is deliberately not included or enabled

- No Calamares installer or Debian Installer.
- No disk partitioning, formatting, installation, or bootloader-writing workflow.
- No custom SDDM greeter activation.
- No custom GRUB or Plymouth theme activation.
- No promise of stable hardware compatibility or production readiness.

The standard Debian SDDM theme is used for the live session. The live image is not intended to install itself onto a computer.

## Build overview

The GitHub Actions workflow `.github/workflows/micorid-test-iso.yml`:

1. Builds Micorid Horizon, Store, and Utilities using Debian 13 build dependencies.
2. Generates the application package list from the reviewed package profile.
3. Creates a Debian live-build configuration for amd64.
4. Builds the live filesystem and hybrid ISO.
5. Creates SHA-256 and build metadata files.
6. Uploads a downloadable Actions artifact. After the PR is merged, a successful main-branch build automatically publishes an explicitly labelled GitHub pre-release. Manual dispatch is available for retries.

The ISO build runs on GitHub-hosted infrastructure. It does not run on or modify the maintainer's computer.

## VirtualBox test

Use a new virtual machine with no physical-disk passthrough and no personal files.

Suggested starting settings:

- Type: Linux / Debian (64-bit).
- Firmware: start with the default BIOS setting; test EFI separately if the first boot succeeds.
- Memory: 2 GB if the host can spare it; do not starve the host operating system.
- CPUs: 2.
- Storage: attach the ISO as a virtual optical disk. A virtual hard disk is not required for this live-only test.
- Network: NAT is sufficient for basic connectivity checks.

If the host has only 4 GB RAM, close unnecessary applications first. The KDE live desktop may be slow or may run out of memory on a low-memory host. Do not reduce host memory to force the VM to start.

### What to check

- Does the ISO reach the Debian live boot menu?
- Does the live desktop start?
- Are keyboard, mouse, display resolution, and networking working?
- Does Horizon's colour scheme and icon theme appear?
- Do Firefox, Dolphin, Kate, Okular, Gwenview, VLC, and LibreOffice launch?
- Do Micorid Store and both Utilities open? Record crashes or missing QML modules.
- Does shutdown complete normally?

Do not attempt to install the live system. There is no Micorid installer in this image.

## Build output

The workflow produces:

- `micorid-horizon-test-amd64.iso`
- `micorid-horizon-test-amd64.iso.sha256`
- `build-info.txt`
- `release-notes.md`

A successful CI build proves that the image was assembled. It does not prove that it boots or that the graphical applications work. Record VirtualBox results separately.

GitHub limits each Release asset to under 2 GiB. If the ISO is larger, the workflow keeps the complete ISO in the Actions artifact and splits the Release copy into numbered parts under that limit. Download all parts into one folder, then join and verify them using the instructions in the Release's REASSEMBLE.txt file. The checksum file is for the complete reconstructed ISO.
