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

The GitHub Actions workflow builds the ISO and boots its live kernel/initramfs in QEMU. The guest check verifies live-user creation, SDDM, KWin, and plasmashell. It then verifies the installed Micorid Horizon package, theme assets, and default colour/icon settings; launches every application in the standard profile, both Micorid Utilities, Micorid Store, and the Horizon Appearance Settings module; and checks the Horizon palette engine's status command. A successful QEMU test is required before the workflow publishes this pre-release.

The QEMU test uses the real Plasma Wayland session but boots the extracted kernel/initramfs directly, so it does not validate the ISO bootloader's BIOS/UEFI paths. It also checks application startup rather than visual correctness or interactive workflows. Display quality, networking, audio, installing/removing/updating software, shutdown, and separate UEFI/BIOS boot paths still need manual VirtualBox evaluation.

See [the live ISO testing guide](README.md) before starting.

If the ISO exceeds GitHub's per-asset size limit, the Release contains numbered ISO parts and a REASSEMBLE.txt file. Download every part into the same folder, join them as instructed, and verify the complete ISO checksum before booting.
