# Micorid Store

**Version 0.7 development**

Micorid Store is the app centre being built for Micorid OS. It is designed to give people one friendly place to discover software from Debian and Flatpak sources.

You do not need to know Linux commands to understand the Store.

## What is new in version 0.7?

Version 0.7 adds explicit per-application update actions to the Updates page. Debian package updates run through PackageKit and its normal system permission flow. Flatpak updates are limited to the current user's installation and target the exact application reference discovered by Flatpak. The confirmation dialog is the user's approval; the confirmed operation then runs non-interactively. Each update requires a confirmation. The Store does not run automatic bulk updates. Update actions are offered one application at a time after the user confirms. Debian package installation and removal are handled through PackageKit. Flatpak applications can be installed or removed for the current user.

- Choose **Debian APT** to browse applications supplied by Debian through PackageKit.
- Choose **Flatpak** to browse applications from Flatpak software sources already configured on the computer.
- Search by application name, application ID, or description.
- Switch between all, installed, and available applications.
- Open an app's details to see its ID, branch/version information, and architecture.

The Flatpak catalogue reads information using the Flatpak command-line tool in the background. It runs commands with separate arguments, not through a shell, and it never inserts search text into a command. The Store can install and remove Debian packages through PackageKit. It can also install and remove Flatpak applications for the current user. System-wide Flatpak installations are not changed.

## What do I need for Flatpak apps to appear?

Flatpak support is optional. Debian applications continue to work without it.

On Debian 13, install Flatpak:

```sh
sudo apt update
sudo apt install flatpak
```

A Flatpak remote is a software source. Flathub is a popular community catalogue, but users should choose whether to add it. To add Flathub manually, use its official setup instructions: [Flathub Setup](https://flathub.org/setup).

If Flatpak is installed but no remote is configured, the Store will explain that no Flatpak applications were found. Micorid Store does not silently add a software source or change the computer's Flatpak settings.

## Flatpak installation and removal

Flatpak actions in this milestone are limited to the current user. The Store uses Flatpak's own command-line tool with separate arguments and its normal user-scope behaviour. It does not request administrator access, change system-wide Flatpak apps, add remotes, or accept remote trust prompts automatically. A remote must already be configured by the user. If Flatpak cannot proceed without an interactive confirmation, the operation stops and the Store reports the result.

The installed Flatpak list and available remote catalogue are both read in the current-user scope so the Store does not offer to remove a system-wide app by mistake.

## What was ready before version 0.3?

- **0.1:** the Store window, visual style, search field, categories, and app details layout.
- **0.2:** a live, read-only Debian catalogue through PackageKit.
- **0.3:** a live, read-only Flatpak catalogue alongside Debian.

The unified catalogue combines Debian and Flatpak results in one searchable list. Use the source filter to show all applications or only one software source. Application details retain the correct source so installation and removal continue through the appropriate package-management tool.

## Build a development copy

These steps build a preview from the source code. They do not install Micorid Store or change your desktop.

### 1. Install the build tools

```sh
sudo apt update
sudo apt install build-essential cmake qt6-base-dev qt6-declarative-dev libpackagekitqt6-dev qml6-module-qtquick qml6-module-qtquick-controls qml6-module-qtquick-layouts qml6-module-qtquick-window
```

### 2. Install the catalogue services you want to test

For Debian application listings:

```sh
sudo apt install packagekit appstream
```

For Flatpak application listings:

```sh
sudo apt install flatpak
```

Add a Flatpak remote separately if you want to browse apps from that source. See the [official Flathub setup guide](https://flathub.org/setup).

### 3. Open the project folder and build

```sh
cd project-Micorid-OS
cmake -S store -B /tmp/micorid-store-build
cmake --build /tmp/micorid-store-build
```

Start the preview:

```sh
/tmp/micorid-store-build/micorid-store
```

Building the Store does not install applications or modify software sources.

## Development status

| Feature | Status |
|---|---|
| Store interface | Initial foundation in 0.1 |
| Live Debian catalogue | Implemented in 0.2; runtime testing still required |
| Live Flatpak catalogue | Implemented in 0.3; runtime testing still required |
| Search and installed/available filters | Unified across both catalogues |
| Combined Debian and Flatpak catalogue | Implemented in 0.5; runtime testing still required |
| Unified search across both sources | Implemented in 0.5; runtime testing still required |
| Debian and Flatpak update discovery | Implemented in 0.6; runtime testing still required |
| Install and remove Debian applications | Implemented in 0.4; runtime testing still required |
| Install and remove current-user Flatpak applications | Implemented in 0.4.x; runtime testing still required |
| Update discovery | Implemented in 0.6; runtime testing still required |
| Per-application Debian and current-user Flatpak updates | Implemented in 0.7; runtime testing still required |
| Automatic bulk update management | Not included by design in 0.7 |
| Debian transaction progress and error reporting | Implemented in 0.4; runtime testing still required |

## Safety and design promises

- Debian APT remains the package-management foundation for Debian packages.
- Flatpak remains an optional, separate software format and source.
- The Store does not add Flatpak remotes without the user's choice.
- Debian package operations use PackageKit's normal system authorization flow.
- Removal does not automatically allow dependency removal or automatic cleanup.
- Flatpak transactions are limited to the current user; system-wide Flatpak installations remain untouched.
- The Store never runs as root and never asks users to type an administrator password into the Store.
- Commands are started directly with separate arguments. Search text is never assembled into a shell command.
- Updates require explicit confirmation and use the official package-management tools. Debian uses PackageKit authorization; Flatpak updates are restricted to the current user.
- Store 0.7 does not perform automatic or bulk updates.
- Development builds must be tested in a disposable Debian 13 virtual machine before being recommended for everyday use.

## Credits and third-party software

Micorid Store uses the PackageKit project for Debian catalogue access and the Flatpak project tools for Flatpak catalogue access. The Store does not claim ownership of either project or of the applications listed by those software sources.

See the repository's [third-party notices](../THIRD-PARTY-NOTICES.md) for project links, attribution, and licensing notes.
