# Micorid Store architecture

This document explains how the Store finds applications and how future installation features will be kept separate from the visible interface.

## Main parts

### 1. User interface

The desktop interface is built with Qt 6 and QML. It is responsible for browsing, searching, showing app details, and explaining status in everyday language.

The user can choose a software source:

- **Debian APT:** queried through PackageKit's Qt 6 interface.
- **Flatpak:** queried through the Flatpak command-line tool.

The 0.5 unified model combines both catalogues into one list. Users can filter the combined list to all sources, Debian only, or Flatpak only. Each entry retains its source identity so actions are routed to the correct transaction controller.

### 2. Debian catalogue

The Debian model uses PackageKit's Qt 6 library and system service. On Debian 13, the build dependency is `libpackagekitqt6-dev`; the runtime service and APT backend are supplied by the `packagekit` package. AppStream metadata helps identify user-facing applications.

The 0.2 model uses `PackageKit::Daemon::getPackages()` and `PackageKit::Daemon::searchNames()`. It is read-only.

### 3. Flatpak catalogue

The 0.3 model uses the installed `flatpak` program with `--user` to read the current user's Flatpak scope:

- Applications offered by configured remotes.
- Applications already installed for the current user.
- Application ID, display name, description, branch, architecture, and source.

The model runs Flatpak asynchronously through `QProcess`. It supplies a program and a list of individual arguments. It does not start a shell, construct shell command strings, or pass user search text to the process. Search is applied locally to the returned catalogue entries.

Flatpak is optional. If it is not installed, the Store shows a clear message and the Debian catalogue remains available. Micorid Store does not add Flathub or another remote automatically. Users choose and configure their own Flatpak sources.

The 0.3 catalogue was read-only. The 0.4.x transaction controller adds per-user install and removal using Flatpak's own CLI with separate arguments and no shell. It never targets system-wide installations. A configured remote and any required trust setup remain the user's responsibility. Operations use `--noninteractive`, so the Store does not silently accept prompts or trust new sources. Cancellation requests terminate the Flatpak process where supported.

### 4. Permission handling for future transactions

Installing or removing software requires the package tool's normal authorization flow. The Store must never run as root, collect passwords itself, silently make administrator-level changes, or bypass package-manager locks.

Flatpak operations in this milestone are explicitly per-user (`--user`). The catalogue also queries only the current-user scope, preventing system-installed applications from being presented as removable by this controller.

### 5. Error handling

The interface should explain when a software service is missing, a source is not configured, a catalogue cannot be read, permission is not granted, or a package operation fails. Technical details can be shown separately for troubleshooting.

## Development milestones

1. **0.1: Interface foundation.** Completed and merged.
2. **0.2: Debian catalogue.** Implemented in the development branch; CI compilation passed. Real desktop runtime testing is still required.
3. **0.3: Flatpak catalogue.** Implemented in the current feature branch; CI compilation and real Debian 13 runtime testing are still required.
4. **0.4: Debian install and remove.** Implemented in this development branch; runtime testing is still required.
5. **0.4.x: Flatpak transactions.** Per-user install and removal implemented; runtime testing is still required.
6. **0.5: Unified catalogue.** Combined Debian and Flatpak results, shared search and category filters, source labels, and source-aware app details are implemented. Runtime testing is still required.
7. **0.6: Update discovery.** Implemented and merged. PackageKit reports Debian updates, while Flatpak's user-scope `remote-ls --updates` reports updates from configured user remotes. Runtime testing is still required.
8. **0.7: Update management.** Per-item update actions use PackageKit for Debian and Flatpak for current-user applications. Each action requires confirmation; bulk updates are intentionally excluded. Runtime testing is still required.

Milestones are targets, not claims that a feature is complete before its checks pass.

### Update discovery implementation

The update discovery controller runs two independent, asynchronous checks:

- Debian updates are requested through `PackageKit::Daemon::getUpdates()`.
- Current-user Flatpak updates are read with `flatpak remote-ls --updates --user --app` and explicit output columns.

The controller combines the results into one list while retaining the source, package/application ID, architecture, and Flatpak origin. Debian package versions are taken from PackageKit package IDs. The Flatpak listing does not supply a reliably distinguishable remote version on all supported versions, so the UI shows its remote and update availability instead of presenting a potentially stale installed version as the new version. It does not invoke APT or any installation/removal transaction. A failure in one source is reported without discarding successful results from the other source. The 0.7 update controller uses PackageKit's `updatePackage()` for a selected Debian package and `flatpak update --user --noninteractive --assumeyes --app` with the exact Flatpak application reference for a selected user-scope app. The user confirms each operation first. The controller reports progress/status, errors, and cancellation where the underlying service permits it. Checks run on launch and when the user selects Refresh; there is no background polling.

## Performance goals

Micorid Store should remain comfortable on entry-level computers. Keep catalogue work asynchronous, avoid background polling, debounce typing, and do not download or refresh remote metadata without a clear user action.
