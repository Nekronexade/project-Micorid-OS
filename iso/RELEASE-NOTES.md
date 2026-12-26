# Micorid Horizon Experimental Live Test 0.1.0

**Status:** Experimental. Not for production use.

This is the Micorid OS live desktop test image based on Debian 13 (Trixie), intended for disposable virtual-machine evaluation.

## Included

- KDE Plasma Wayland live desktop.
- Explicit Debian `user-setup` support to create the `micorid` live account at boot.
- SDDM autologin into the Plasma Wayland session.
- QEMU startup checks for all applications in the standard profile.
- Micorid Horizon 0.3 desktop package.
- Standard application profile, including Firefox ESR and LibreOffice Writer, Calc, and Impress.
- Micorid Store.
- Micorid System Information and Storage Overview.
- Debian PackageKit and optional Flatpak support.

## Not included

- A working operating-system installer.
- Calamares or Debian Installer.
- Custom SDDM greeter, GRUB theme, or Plymouth activation.
- Stable-release support or hardware compatibility guarantees.

## Automated testing

The GitHub Actions workflow builds the ISO and boots its live kernel/initramfs in QEMU. The smoke test verifies live-user creation, SDDM startup, the Debian Plasma Wayland session file, and running Plasma/KWin processes. A successful QEMU test is required before the workflow publishes this pre-release.

This headless QEMU test does not replace a visual VirtualBox test. Display quality, networking, audio, application interactions, shutdown, and separate UEFI/BIOS boot paths still need manual evaluation.

See [the live ISO testing guide](README.md) before starting.

If the ISO exceeds GitHub's per-asset size limit, the Release contains numbered ISO parts and a REASSEMBLE.txt file. Download every part into the same folder, join them as instructed, and verify the complete ISO checksum before booting.
