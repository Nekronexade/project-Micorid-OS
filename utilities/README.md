# Micorid Utilities

**Current milestone: 0.2 System Information**

Micorid Utilities is a collection of small desktop tools for Micorid OS. The goal is to make useful computer information easy to understand without adding heavy background services or changing important system settings.

## What is included?

### Micorid System Information (0.2)

The first application gives you a local overview of the computer:

- Operating system name and distribution version.
- Linux kernel version.
- Desktop environment and session type, when available.
- Processor model and architecture.
- Total and currently available memory.
- Graphics vendor family, when it can be identified safely.

The **Refresh** button reads the information again. If a detail cannot be found, the application says “Not available” rather than guessing.

### Micorid Storage Overview (planned 0.3)

The next application will show mounted storage volumes, their mount locations, filesystem types, total capacity, and available space. It will calculate used space from filesystem-reported values only. It will not scan files or folders.

## Design goals

- **Easy to understand:** use everyday language and explain technical terms where useful.
- **Lightweight:** target Debian 13 and KDE Plasma 6, including computers with limited memory.
- **Native desktop feel:** use Qt 6 and QML, following the approach already used by Micorid Store.
- **Micorid identity:** follow the Micorid Horizon visual language while keeping information readable.
- **Respect user choice:** do not change system settings or start services.
- **Honest reporting:** label missing or unavailable information clearly.

## Safety and privacy

- These applications are read-only.
- They do not need administrator access.
- They do not start background services or poll continuously.
- They do not format, partition, mount, unmount, repair, or clean disks.
- Storage reporting will not read file contents or recursively scan folders.
- System details are read locally and are not uploaded.
- Unique hardware identifiers such as serial numbers are not collected.

## Build a development copy

These instructions build the System Information preview. They do not install it or change your desktop.

### 1. Install the build tools

```sh
sudo apt update
sudo apt install build-essential cmake qt6-base-dev qt6-declarative-dev qml6-module-qtquick qml6-module-qtquick-controls qml6-module-qtquick-layouts qml6-module-qtquick-window
```

### 2. Build and run

From the repository folder:

```sh
cmake -S utilities -B /tmp/micorid-utilities-build -DCMAKE_BUILD_TYPE=Release
cmake --build /tmp/micorid-utilities-build --parallel 2
/tmp/micorid-utilities-build/system-information/micorid-system-information
```

### 3. Run the automated tests

```sh
ctest --test-dir /tmp/micorid-utilities-build --output-on-failure
```

The tests use small sample text files. They do not depend on the computer running the tests.

## Development status

| Feature | Status |
|---|---|
| Component design and safety rules | Defined in 0.1 |
| System Information application | Implemented in 0.2; CI build and parser tests pending |
| Storage Overview application | Planned for 0.3 |
| Debian package integration | Planned |
| ISO integration | Not started |
| VM visual and runtime testing | Still required |

A design document is available in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Testing approach

CI checks the build and parser tests. That does not prove every hardware detail works on every computer. Visual and runtime checks must take place in a disposable Debian 13 / KDE Plasma 6 virtual machine before the utilities are recommended for everyday use.
