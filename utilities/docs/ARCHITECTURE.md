# Micorid Utilities architecture

## 1. Purpose

Micorid Utilities is a small collection of native desktop tools for common, read-only system information. It complements KDE Plasma rather than attempting to replace KDE System Settings, System Monitor, or partition-management software.

The first milestone establishes the design before application code is added.

## 2. Supported platform

- Base distribution: Debian 13 (Trixie).
- Desktop: KDE Plasma 6, with Wayland as the primary session.
- UI technology: Qt 6 and QML.
- Implementation language: C++ for system-data providers, QML for the interface.
- Packaging target: Debian package integrated into the Micorid OS build later.

Use Qt facilities where they provide reliable information. Prefer standard Linux interfaces for details Qt does not expose. Keep platform-specific reads isolated behind small providers so unavailable information can be reported cleanly.

## 3. Application boundaries

The first milestone contains two independent applications. They may share small presentation components, but neither should require a resident service.

### 3.1 Micorid System Information

Responsibilities:

- Read the distribution identity and version from `/etc/os-release`.
- Read kernel and machine architecture information through `QSysInfo` or standard system interfaces.
- Detect the current desktop/session from standard environment information, while treating missing variables as normal.
- Read processor and memory summaries from standard Linux interfaces such as `/proc/cpuinfo` and `/proc/meminfo`.
- Read graphics device names on a best-effort basis from appropriate sysfs device metadata when available.

Rules:

- Do not run privileged commands.
- Do not assume a particular CPU vendor, graphics driver, or desktop session.
- Do not expose serial numbers, unique hardware identifiers, or other unnecessary device identifiers.
- Do not claim that a graphics device is actively rendering simply because a device entry exists.
- If a field cannot be read or interpreted, show “Not available” or an equivalent explanation.

### 3.2 Micorid Storage Overview

Responsibilities:

- Enumerate currently mounted storage volumes using `QStorageInfo`.
- Display a human-readable name or device label when available, mount location, filesystem type, total size, and available space.
- Calculate used space only from the total and available values supplied by the mounted filesystem.
- Refresh only on application launch or when the user explicitly requests refresh.

Rules:

- Do not enumerate file contents or recursively scan folders.
- Do not request root access.
- Do not mount or unmount volumes.
- Do not edit partition tables, format filesystems, repair filesystems, or delete files.
- Clearly distinguish a mounted filesystem from a physical disk. A mount point is not necessarily a whole disk.
- Handle removable, network, virtual, and pseudo filesystems without assuming every entry is a physical drive.
- Hide or clearly label entries for which capacity information is unavailable.

## 4. Architecture

Keep each application small and independently launchable.

Suggested structure:

```text
utilities/
  CMakeLists.txt
  README.md
  docs/
    ARCHITECTURE.md
  common/
    qml/
      components/
  system-information/
    CMakeLists.txt
    src/
    qml/
    tests/
  storage-overview/
    CMakeLists.txt
    src/
    qml/
    tests/
```

The exact file layout can be adjusted during implementation, but keep each utility's data collection separate from its QML presentation.

### Data flow

1. A small C++ provider reads a limited set of operating-system information.
2. The provider validates and normalizes the result.
3. QML presents the result using readable labels and appropriate empty states.
4. A user-triggered refresh asks the provider to read the information again.

Do not add a service, database, telemetry client, or always-running monitor for this first milestone.

## 5. Performance and reliability

- Keep data collection lightweight and bounded.
- Avoid polling and background refresh loops.
- Do not scan the filesystem.
- Avoid heavyweight KDE Frameworks dependencies unless a specific feature requires them.
- Handle missing files, permission restrictions, malformed values, and unsupported hardware gracefully.
- Keep the applications usable at small laptop resolutions and on systems with limited memory.

## 6. Visual design

Follow Micorid Horizon's visual language without copying its desktop shell or embedding theme-specific assumptions into data collection.

- Use the active desktop palette where practical.
- Maintain readable contrast in light and dark modes.
- Use compact cards or grouped sections rather than oversized dashboards.
- Keep technical labels available, but explain unfamiliar terms in plain language.
- Do not rely on colour alone to communicate warnings or missing information.
- Respect standard window controls, keyboard navigation, and text scaling.

## 7. Privacy and permissions

The utilities are local viewers. They do not upload system details, collect analytics, or need an account.

They must not request administrator privileges. Reading a standard system information file may fail on a restricted system; that is an ordinary unavailable state, not a reason to escalate permissions.

Avoid displaying unique hardware identifiers. Only collect the information needed for the visible feature.

## 8. Testing plan

Automated tests should cover:

- Parsing distribution metadata, including missing or malformed fields.
- Parsing processor and memory summaries without assuming fixed formatting.
- Handling absent or unreadable system information files.
- Formatting byte counts and unknown capacity values.
- Filtering or labelling pseudo and network filesystems appropriately.
- Handling storage volumes that disappear between enumeration and refresh.
- Stable output for repeated reads of unchanged test fixtures.

Use fixture data for parser tests so CI does not depend on the runner's actual hardware.

CI should configure and compile both applications on Debian Trixie. Runtime and visual checks must be performed separately in a disposable Debian 13 / KDE Plasma 6 VM. Hardware-dependent information should also be checked on representative real devices before release.

## 9. Milestones

- **0.1 Foundation:** this architecture and user-facing component guide.
- **0.2 System Information:** implement the first read-only application, tests, and build integration.
- **0.3 Storage Overview:** implement mounted-volume reporting, tests, and build integration.
- **0.4 Packaging and polish:** Debian packaging, desktop launchers, accessibility and layout review.
- **Later OS integration:** add the package to the Micorid standard application profile and ISO build only after runtime testing and review.

A milestone being merged means its source changes are in the repository. It does not by itself mean the application has been tested on every supported computer.
