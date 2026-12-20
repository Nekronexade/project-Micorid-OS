# Micorid Store

**Version 0.3 development**

Micorid Store is the app centre being built for Micorid OS. It is designed to give people one friendly place to discover software from Debian and Flatpak sources.

You do not need to know Linux commands to understand the Store.

## What is new in version 0.3?

Version 0.3 adds a read-only Flatpak catalogue alongside the Debian catalogue.

- Choose **Debian APT** to browse applications supplied by Debian through PackageKit.
- Choose **Flatpak** to browse applications from Flatpak software sources already configured on the computer.
- Search by application name, application ID, or description.
- Switch between all, installed, and available applications.
- Open an app's details to see its ID, branch/version information, and architecture.

The Flatpak catalogue reads information using the Flatpak command-line tool in the background. It runs commands with separate arguments, not through a shell, and it never inserts search text into a command. The Store does not install, remove, or update applications in this milestone.

## What do I need for Flatpak apps to appear?

Flatpak support is optional. Debian applications continue to work without it.

On Debian 13, install Flatpak:

```sh
sudo apt update
sudo apt install flatpak
```

A Flatpak remote is a software source. Flathub is a popular community catalogue, but users should choose whether to add it. To add Flathub manually, use its official setup instructions: [Flathub Setup](https://flathub.org/setup).

If Flatpak is installed but no remote is configured, the Store will explain that no Flatpak applications were found. Micorid Store does not silently add a software source or change the computer's Flatpak settings.

## What was ready before version 0.3?

- **0.1:** the Store window, visual style, search field, categories, and app details layout.
- **0.2:** a live, read-only Debian catalogue through PackageKit.
- **0.3:** a live, read-only Flatpak catalogue alongside Debian.

The Debian and Flatpak catalogues are separate views at this stage. A later milestone can combine them into a unified search and add installation and removal.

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
| Search and installed/available filters | Available separately for each catalogue |
| Unified search across both sources | Planned |
| Install and remove applications | Planned |
| Update management | Planned |
| Progress and error reporting | Planned |

## Safety and design promises

- Debian APT remains the package-management foundation for Debian packages.
- Flatpak remains an optional, separate software format and source.
- The Store does not add Flatpak remotes without the user's choice.
- Catalogue browsing is read-only in version 0.3.
- The Store never runs as root and never asks users to type an administrator password into the Store.
- Commands are started directly with separate arguments. Search text is never assembled into a shell command.
- Future installation and removal must use the official package-management tools and their normal permission prompts.
- Development builds must be tested in a disposable Debian 13 virtual machine before being recommended for everyday use.

## Credits and third-party software

Micorid Store uses the PackageKit project for Debian catalogue access and the Flatpak project tools for Flatpak catalogue access. The Store does not claim ownership of either project or of the applications listed by those software sources.

See the repository's [third-party notices](../THIRD-PARTY-NOTICES.md) for project links, attribution, and licensing notes.
