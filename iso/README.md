# Micorid Horizon Experimental Live ISO

This directory defines the Micorid OS live test image. It is an **experimental desktop preview**, not a finished or installable operating system.

The image is built from Debian 13 (Trixie) with Debian's `live-build` tooling. It is intended for disposable virtual-machine testing, beginning with VirtualBox.

## What is included

- Debian 13 live boot environment.
- KDE Plasma Wayland desktop.
- Explicitly installed Debian `user-setup` support so `live-config` creates the `micorid` account at boot.
- SDDM configured to log the live user into the Plasma Wayland session automatically.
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
- No custom SDDM greeter activation; the live session automatically enters Plasma.
- No custom GRUB or Plymouth theme activation. The current Plymouth theme is still a prototype and its encrypted-disk prompt, keyboard-input, shutdown, and fallback behavior have not been validated.
- No promise of stable hardware compatibility or production readiness.

The standard Debian boot menu and boot messages may still be visible. That is separate from the live desktop startup: after boot, SDDM should automatically open the Micorid live user's Plasma Wayland session.

## Build and automated runtime test

The GitHub Actions workflow `.github/workflows/micorid-test-iso.yml`:

1. Builds Micorid Horizon, Store, and Utilities using Debian 13 build dependencies.
2. Generates the application package list from the reviewed package profile.
3. Explicitly installs `user-setup`, because the live-config package only recommends it and this image disables APT recommendations.
4. Sets the system's default target to `graphical.target` and enables SDDM.
5. Creates a Debian live-build configuration for amd64 and builds the hybrid ISO.
6. Boots the extracted live kernel and initramfs in headless QEMU, then checks the live account, SDDM, Plasma Wayland, KWin, and plasmashell.
7. Launches every application in the standard profile from the running Wayland session—including Firefox, KDE desktop apps, VLC, LibreOffice, Micorid Store, and both Micorid Utilities—and checks that each GUI process initializes and remains alive. No install, remove, or update action is run.
8. Publishes the experimental pre-release only if the build, desktop boot check, and application startup checks succeed.

The QEMU test boots the real live kernel and starts the actual Plasma Wayland session. It verifies that each shipped application can initialize in that session, but it does not prove every screen is visually correct or test interactive workflows such as installing software, changing appearance settings, or updating packages. Those require the separate VirtualBox GUI review. Its serial log is uploaded as a CI diagnostic artifact.

## VirtualBox test

Use a new virtual machine with no physical-disk passthrough and no personal files.

Suggested starting settings:

- Type: Linux / Debian (64-bit).
- Firmware: start with the default BIOS setting; test EFI separately if the first boot succeeds.
- Memory: 2–3 GB if the host can spare it; do not starve the host operating system.
- CPUs: 2.
- Storage: attach the ISO as a virtual optical disk. A virtual hard disk is not required for this live-only test.
- Network: NAT is sufficient for basic connectivity checks.

If the host has only 4 GB RAM, close unnecessary applications first. The KDE live desktop may be slow or may run out of memory on a low-memory host. Do not reduce host memory to force the VM to start.

### What to check

- Does the ISO reach its boot menu and start the live system?
- Does it automatically enter the Plasma desktop without asking for a username or password?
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
- `qemu-serial.log` as a CI diagnostic artifact

A successful build and QEMU smoke test provide stronger evidence than image assembly alone, but a visual VirtualBox test is still required.

GitHub limits each Release asset to under 2 GiB. If the ISO is larger, the workflow keeps the complete ISO in the Actions artifact and splits the Release copy into numbered parts under that limit. Download all parts into one folder, then join and verify them using the instructions in the Release's REASSEMBLE.txt file. The checksum file is for the complete reconstructed ISO.
