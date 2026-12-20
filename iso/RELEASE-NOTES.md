# Micorid Horizon Experimental Live Test 0.1.0

**Status:** Experimental. Not for production use.

This is the first live desktop test image for Micorid OS. It is based on Debian 13 (Trixie) and is intended for VirtualBox evaluation.

## Included

- KDE Plasma Wayland live desktop.
- Micorid Horizon 0.3 desktop package.
- Standard application profile, including Firefox ESR and LibreOffice Writer, Calc, and Impress.
- Micorid Store.
- Micorid System Information and Storage Overview.
- Debian PackageKit and optional Flatpak support.

## Not included

- A working operating-system installer.
- Calamares or Debian Installer.
- Custom SDDM, GRUB, or Plymouth activation.
- Stable-release support or hardware compatibility guarantees.

## Testing status

CI build success is not a VirtualBox boot test. Boot, display, networking, audio, application startup, and shutdown must be checked and recorded separately.

See [the live ISO testing guide](README.md) before starting.

If the ISO exceeds GitHub's per-asset size limit, the Release contains numbered ISO parts and a REASSEMBLE.txt file. Download every part into the same folder, join them as instructed, and verify the complete ISO checksum before booting.
