# Micorid Store architecture

This document explains how the Store is intended to work. It separates the visible application from the system service that performs package operations.

## Main parts

### 1. User interface

The desktop interface is built with Qt 6 and QML. It is responsible for:

- Searching and browsing applications.
- Showing names, icons, descriptions, categories, and installed state.
- Displaying application details.
- Showing installation, removal, and update progress.
- Explaining errors in language a desktop user can understand.

The interface must remain responsive while a package operation is running.

### 2. Software-management service

Debian's package tools remain the source of truth for installed software and package changes.

The Store connects to PackageKit through its supported D-Bus interface and the PackageKit Qt 6 library. Debian Trixie provides the development package as `libpackagekitqt6-dev` and the runtime library as `libpackagekitqt6-1`. The `packagekit` system package provides the service and Debian APT backend. AppStream metadata is used to identify user-facing applications.

The 0.2 catalogue model uses `PackageKit::Daemon::getPackages()` for browsing and `PackageKit::Daemon::searchNames()` for searches. It requests application entries and the newest package version, then uses PackageKit's package information to distinguish installed entries from available entries. The model exposes package name, summary, package ID, version, architecture, and installed state to QML.

The catalogue is read-only in 0.2. No install, remove, update, cache-refresh, or privileged operation is exposed by this milestone.

APT remains the underlying Debian package system. Micorid Store must not create a second package database or directly edit dpkg's internal state.

### 3. Permission handling

Installing or removing system software requires administrator authorization. The Store must rely on the system's supported authorization flow, such as PolicyKit prompts raised by the package service.

The Store must not:

- Run itself as root.
- ask users to paste their password into the Store.
- build shell commands from application names or search text.
- silently install, remove, or update software.
- bypass package-manager locks or overwrite package databases.

### 4. Error handling

The interface should translate common service errors into useful explanations, including:

- The software service is unavailable.
- The package catalogue could not be refreshed.
- A package could not be found.
- Another package operation is already running.
- Permission was not granted.
- The network connection was interrupted.
- The package operation failed and Debian reported a reason.

Technical details may be available in an expandable section for troubleshooting.

## Development milestones

1. **0.1: Interface foundation.** Completed and merged. The first interface used sample entries to establish layout and navigation.
2. **0.2: Catalogue connection.** Implemented in the current development branch. It queries PackageKit and displays live package information. A real Debian 13 runtime test is still required.
3. **0.3: Package transactions.** Planned. Add install and remove operations, permission prompts, progress, cancellation where supported, and clear errors.
4. **0.4: Updates and polish.** Planned. Show available updates, refresh status, improve accessibility, and complete visual and virtual-machine testing.

Milestones are targets, not claims that a feature is already complete.

## Performance goals

Micorid Store should remain comfortable on entry-level computers. Keep the interface lightweight, avoid background polling, load application details only when needed, and keep package-service work asynchronous. Catalogue searches are debounced in the interface, and stale search results are ignored when a newer request has started.
