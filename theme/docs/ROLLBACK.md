# Rollback

## Disable wallpaper auto-updates first

If automatic wallpaper updates were enabled for the current user, turn them off in **System Settings → Personalization → Micorid Horizon** before removing the package. From a terminal, the equivalent user-scoped command is:

```sh
systemctl --user disable --now micorid-horizon-wallpaper.path
python3 /usr/share/micorid-horizon/color-engine/horizon_palette.py auto-update off
```

This removes the user's enablement link and turns off the engine preference. It does not require root privileges.

## On a disposable preview profile

1. In System Settings → Appearance → Global Theme, reselect Breeze or the saved prior theme.
2. Restore the saved panel layout and wallpaper if needed; a Global Theme layout script can replace those values when the theme is applied.
3. Disable the wallpaper watcher as described above.
4. Remove the package from the test VM with `sudo apt remove micorid-horizon`.

The generated user colour scheme and palette preference are user data under `~/.local/share/color-schemes/` and `~/.config/micorid-horizon/`; package removal does not delete them automatically. Remove them manually only if you also want to discard the user's saved Horizon palette.

## System components

Micorid Horizon package installation does not select or configure SDDM, GRUB, or Plymouth, change initramfs contents, or write to system-wide desktop preferences. If a maintainer later enables one of those components in an image profile, that profile must provide its own tested rollback to the distribution default. Never remove the only known-good login or boot path.
