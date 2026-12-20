# Micorid Store

**Version 0.2 development**

Micorid Store is the planned app centre for Micorid OS. It will give people one clear place to find software, learn what an application does, install it, and manage updates.

You do not need to know Linux commands to understand or use the Store.

## What is ready in version 0.2?

The Store now has a read-only connection to Debian's live software catalogue through PackageKit. It can:

- Load application entries supplied by Debian's software sources.
- Search the catalogue by application name or matching text.
- Show whether a listed package is already installed or available.
- Filter the catalogue to show all, installed, or available applications.
- Display the package version and computer architecture in the details window.

This milestone is still read-only. It does not install, remove, or update applications. Those actions will be added only after the catalogue connection is reviewed and tested.

## What was ready in version 0.1?

Version 0.1 established the visual foundation. It includes:

- A Micorid-styled desktop application window.
- Application categories and a search field.
- Application cards with short descriptions.
- A details window for each sample application.
- A layout designed for different window sizes.

**Important:** Version 0.2 reads real package information from Debian through PackageKit. It only displays software entries that the configured Debian software sources make available as applications. Some command-line tools and libraries may not appear in this app-focused view. The Store still does not install or remove software.

## How the Store is planned to work

The Store's job is to make software easier to find and manage. Debian will continue to do the actual package installation and removal behind the scenes.

The planned flow is:

1. The Store asks Debian's PackageKit service to find applications.
2. The Store shows the results in a friendly catalogue.
3. When someone chooses Install or Remove, Debian handles the package operation.
4. The system asks for permission when an administrator action is needed.
5. The Store displays progress and explains whether the operation succeeded.

Micorid Store will not replace APT, maintain a separate package database, or silently make administrator-level changes.

## Build a development copy

These instructions are for building the Store from its source code. They do not install it into your computer.

### 1. Install the build tools

On Debian 13, open Konsole and run:

```sh
sudo apt update
sudo apt install build-essential cmake qt6-base-dev qt6-declarative-dev libpackagekitqt6-dev qml6-module-qtquick qml6-module-qtquick-controls qml6-module-qtquick-layouts qml6-module-qtquick-window
```

These are development tools used to compile the application. They are not the Store itself. The preview also needs the Qt Quick Controls and Layouts runtime modules, which are normally available through Debian's QML module packages.

### 2. Install the software catalogue service

To see live results, make sure PackageKit and AppStream are installed:

```sh
sudo apt install packagekit appstream
```

Debian's PackageKit package includes its APT backend. PackageKit uses the system service to read Debian's software sources. If the service is missing, the Store will show an explanation instead of fake sample results.

### 3. Open the project folder

In Konsole, move into the folder where you downloaded the Micorid OS project:

```sh
cd project-Micorid-OS
```

### 4. Build the application

Run:

```sh
cmake -S store -B /tmp/micorid-store-build
cmake --build /tmp/micorid-store-build
```

If the build succeeds, the application will be created in the temporary build folder. You can start the preview with:

```sh
/tmp/micorid-store-build/micorid-store
```

This process does not install packages or change your desktop settings.

## Development status

| Feature | Status |
|---|---|
| Store window and visual style | Initial foundation |
| Search and category filtering | Connected to PackageKit in 0.2 |
| Application details | Shows live package information in 0.2 |
| Live Debian software catalogue | Implemented in 0.2; needs runtime testing |
| Installed application detection | Implemented in 0.2; needs runtime testing |
| Install and remove applications | Planned |
| Update management | Planned |
| Progress and error reporting | Planned |

## Safety and design promises

- Debian APT remains the package-management foundation.
- Package operations must use the system's supported software service and permission prompts.
- Catalogue searches use PackageKit's Qt interface. Search text is passed as data, never assembled into a shell command.
- The catalogue view is read-only in version 0.2.
- The Store must never run arbitrary shell commands assembled from search text or application names.
- The Store must explain what it is doing and show clear progress and error messages.
- Development builds must be tested in a disposable Debian 13 virtual machine before being recommended for everyday use.

For the technical design, see [the Store architecture notes](docs/ARCHITECTURE.md).
