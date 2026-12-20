# Rollback

## On a disposable preview profile

1. In System Settings → Appearance → Global Theme, reselect Breeze or the saved prior theme.
2. Restore the saved panel layout and wallpaper if needed; a Global Theme layout script can replace those values when the theme is applied.
3. Remove the package from the test VM with `sudo apt remove micorid-horizon`.

## System components

Micorid Horizon package installation does not select or configure SDDM, GRUB, or Plymouth, change initramfs contents, or write to user configuration. If a maintainer later enables one of those components in an image profile, that profile must provide its own tested rollback to the distribution default. Never remove the only known-good login or boot path.
