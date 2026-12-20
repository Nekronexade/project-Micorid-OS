# Building the native Horizon Appearance Controller

The System Settings module is a KF6 QML KCM. It is compiled as part of the architecture-specific Horizon Debian package.

On Debian 13, install the build tools and development headers first:

```sh
sudo apt install build-essential cmake extra-cmake-modules qt6-base-dev qt6-declarative-dev \
  libkf6coreaddons-dev libkf6kcmutils-dev libkf6i18n-dev dpkg-dev
```

Then build from the repository root:

```sh
python3 theme/scripts/validate.py
python3 theme/scripts/build-package.py
```

The package builder configures and compiles `appearance-kcm/`, installs the resulting plugin into a temporary package staging directory, and builds an architecture-specific `.deb`. It does not install the package or modify the running desktop.

The KCM is loaded by KDE System Settings under Personalization. Its QML is embedded in the plugin by `kcmutils_add_qml_kcm`; it is not installed as a loose QML package.

The wallpaper watcher is installed as a systemd **user** path/service pair. The KCM enables it only when the user selects wallpaper mode and turns on automatic updates. No root-level service is created.
