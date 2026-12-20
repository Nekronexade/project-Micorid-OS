# Micorid Horizon SDDM greeter

This directory contains the first standalone Micorid Horizon SDDM greeter implementation.

## Included

- A dark, low-distraction login screen using the shared Micorid login wallpaper and geometric boot emblem.
- Username entry, password entry, and desktop-session selection through SDDM's supplied user and session models.
- Keyboard submission, accessible control names, a visible authentication error, and password-field clearing after a failed attempt.
- No custom authentication backend, password storage, network access, or background service. Authentication is delegated to SDDM.

## Package integration

The Horizon Debian package installs this theme under `/usr/share/sddm/themes/micorid-horizon`. Installing the package does **not** select it as the active greeter or modify `/etc/sddm.conf`. A distribution image profile may select it only after the greeter has been tested with the target SDDM/Qt version.

## Required verification before activation

Test in a disposable Debian 13 / KDE Plasma 6.3.6 Wayland VM:

1. Confirm the installed SDDM version supports the QML imports used by the theme.
2. Test valid and invalid credentials, unknown users, keyboard-only operation, and session selection.
3. Test empty user/session models, high-DPI scaling, multiple displays, and the fallback theme.
4. Confirm that authentication failures never expose or retain the entered password.
5. Confirm that the stock SDDM theme remains available as a recovery option.

This source-level implementation is not yet runtime-verified and must not be activated on an everyday installation.
