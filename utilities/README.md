# Micorid Utilities

**Milestone: 0.1 foundation**

Micorid Utilities is the planned collection of small, helpful desktop tools built for Micorid OS. The goal is to make common system information easy to understand without adding heavy background services or changing important system settings.

The first milestone defines the design and safety rules. It does not yet install applications, change system settings, or include finished utility programs.

## Planned first utilities

### Micorid System Information

A simple overview of the computer and the operating system.

The first version is planned to show:

- Micorid OS and Debian version information.
- Linux kernel version.
- Desktop environment and current session type when available.
- Processor model and architecture when available.
- Installed and currently available memory.
- Graphics device information when it can be read safely.

Some hardware details may not be available on every computer. When that happens, the utility should say that the information is unavailable rather than guessing.

### Micorid Storage Overview

A simple view of mounted storage devices and filesystems.

The first version is planned to show:

- Storage volume or device label when available.
- Mount location.
- Filesystem type.
- Total capacity.
- Used and available space.

It will only report information supplied by the operating system. It will not inspect every file or folder to calculate what is using space.

## Design goals

- **Easy to understand:** use everyday language and explain technical terms where useful.
- **Lightweight:** target Debian 13 and KDE Plasma 6, including computers with limited memory.
- **Native desktop feel:** use Qt 6 and QML, following the approach already used by Micorid Store.
- **Micorid identity:** follow the Micorid Horizon visual language while keeping information readable.
- **Respect user choice:** do not change system settings or start services without a clear user action.
- **Honest reporting:** label missing, unavailable, or approximate information clearly.

## Safety promises

- The first utilities are read-only.
- No root access or administrator password is required.
- No background daemon or scheduled polling is introduced.
- No disk formatting, partition editing, mounting, unmounting, cleanup, or repair actions are included.
- No file contents are read to calculate storage usage.
- System information is gathered from standard operating-system interfaces and is not uploaded anywhere.
- The utilities must not silently change host configuration.

## Development status

| Area | Status |
|---|---|
| Component design and safety rules | Defined in 0.1 |
| System Information application | Planned |
| Storage Overview application | Planned |
| Build and unit tests | Planned with implementation |
| Debian package integration | Planned |
| ISO integration | Not started |

A design document is available in [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md).

## Build instructions

There is no Utilities application to build yet. Build instructions will be added with the first implementation milestone after the project has a working CMake configuration.

## Testing approach

Implementation will be checked with automated tests and built in CI. Visual and hardware checks must take place in a disposable Debian 13 / KDE Plasma 6 virtual machine before the utilities are recommended for everyday use. CI compilation alone does not prove that every hardware detail is available on real devices.
