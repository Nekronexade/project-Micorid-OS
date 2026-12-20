# Micorid Store architecture

This document explains how the Store finds applications and how future installation features will be kept separate from the visible interface.

## Main parts

### 1. User interface

The desktop interface is built with Qt 6 and QML. It is responsible for browsing, searching, showing app details, and explaining status in everyday language.

The user can choose a software source:

- **Debian APT:** queried through PackageKit's Qt 6 interface.
- **Flatpak:** queried through the Flatpak command-line tool.

The catalogues currently appear as separate source views. They are not merged into one combined list yet.

### 2. Debian catalogue

The Debian model uses PackageKit's Qt 6 library and system service. On Debian 13, the build dependency is `libpackagekitqt6-dev`; the runtime service and APT backend are supplied by the `packagekit` package. AppStream metadata helps identify user-facing applications.

The 0.2 model uses `PackageKit::Daemon::getPackages()` and `PackageKit::Daemon::searchNames()`. It is read-only.

### 3. Flatpak catalogue

The 0.3 model uses the installed `flatpak` program to read:

- Applications offered by configured remotes.
- Applications already installed for the current user or system installation.
- Application ID, display name, description, branch, architecture, and source.

The model runs Flatpak asynchronously through `QProcess`. It supplies a program and a list of individual arguments. It does not start a shell, construct shell command strings, or pass user search text to the process. Search is applied locally to the returned catalogue entries.

Flatpak is optional. If it is not installed, the Store shows a clear message and the Debian catalogue remains available. Micorid Store does not add Flathub or another remote automatically. Users choose and configure their own Flatpak sources.

The Flatpak catalogue is read-only in 0.3. It does not install, remove, update, or change remotes.

### 4. Permission handling for future transactions

Installing or removing software requires the package tool's normal authorization flow. The Store must never run as root, collect passwords itself, silently make administrator-level changes, or bypass package-manager locks.

Future Flatpak operations must use Flatpak's supported installation mechanism and respect whether the user selected a per-user or system installation.

### 5. Error handling

The interface should explain when a software service is missing, a source is not configured, a catalogue cannot be read, permission is not granted, or a package operation fails. Technical details can be shown separately for troubleshooting.

## Development milestones

1. **0.1: Interface foundation.** Completed and merged.
2. **0.2: Debian catalogue.** Implemented in the development branch; CI compilation passed. Real desktop runtime testing is still required.
3. **0.3: Flatpak catalogue.** Implemented in the current feature branch; CI compilation and real Debian 13 runtime testing are still required.
4. **0.4: Debian install and remove.** Implemented in this development branch; runtime testing is still required.
5. **0.4.x: Flatpak transactions.** Planned after installation-scope and authorization handling are designed and tested.
6. **0.5: Unified catalogue and updates.** Planned. Combine search results, improve source labels, show updates, and polish accessibility and performance.

Milestones are targets, not claims that a feature is complete before its checks pass.

## Performance goals

Micorid Store should remain comfortable on entry-level computers. Keep catalogue work asynchronous, avoid background polling, debounce typing, and do not download or refresh remote metadata without a clear user action.
