# Micorid Utilities architecture

## 1. Purpose

Micorid Utilities is a small collection of native desktop tools for common, read-only system information. It complements KDE Plasma rather than attempting to replace KDE System Settings, System Monitor, or partition-management software.

## 2. Supported platform

- Base distribution: Debian 13 (Trixie).
- Desktop: KDE Plasma 6, with Wayland as the primary session.
- UI technology: Qt 6 and QML.
- Implementation language: C++ for system-data providers, QML for the interface.
- Packaging target: Debian package integrated into the Micorid OS build later.

Use Qt facilities where they provide reliable information. Keep platform-specific reads isolated behind small providers so unavailable information can be reported cleanly.

## 3. Application boundaries

Each utility is independently launchable. Neither requires a resident service.

### 3.1 Micorid System Information (implemented in 0.2)

The C++ provider reads a limited set of local information:

- Distribution name and version from `/etc/os-release`.
- Kernel version and CPU architecture through `QSysInfo`.
- Desktop environment and session type from the standard `XDG_CURRENT_DESKTOP` and `XDG_SESSION_TYPE` environment variables.
- Processor model from `/proc/cpuinfo`.
- Total and available memory from `/proc/meminfo`.
- A broad graphics vendor family from the vendor field in DRM sysfs device metadata, when available.

Rules:

- Do not run privileged commands or invoke a shell.
- Do not assume a particular CPU vendor, graphics driver, or desktop session.
- Do not expose serial numbers, PCI addresses, unique hardware identifiers, or other unnecessary device identifiers.
- Do not claim that a graphics device is actively rendering merely because a device entry exists.
- If a field cannot be read or interpreted, show “Not available” or an equivalent explanation.
- Read information on launch and on explicit user refresh only.

### 3.2 Micorid Storage Overview (implemented in 0.3)

The C++ provider uses Qt's `QStorageInfo` API to enumerate currently mounted filesystems. It reports:

- A friendly volume label when available, otherwise a useful mount location.
- Mount location and filesystem type.
- Total capacity, used bytes, filesystem free bytes, and bytes available to the current user.
- A usage percentage and read-only state.

Used space is calculated from the filesystem-reported total and free values. “Available to you” is shown separately because filesystem-reserved space can make it smaller than the total free space.

Rules:

- Only inspect the mounted-volume list provided by `QStorageInfo`.
- Do not enumerate file contents, inspect folder sizes, or recursively scan folders.
- Do not request root access or invoke shell commands.
- Do not mount or unmount volumes.
- Do not edit partition tables, format filesystems, repair filesystems, or delete files.
- Clearly distinguish a mounted filesystem from a physical disk. A mount point is not necessarily a whole disk.
- Do not label a volume as removable or physical unless the platform provides reliable evidence. This version makes no such assumption.
- Skip entries that are invalid, not ready, have no mount location, or do not report a usable capacity.
- Refresh only on application launch or when the user explicitly requests refresh.

## 4. Architecture

Keep data collection separate from QML presentation.

Current structure:

```text
utilities/
  CMakeLists.txt
  README.md
  docs/
    ARCHITECTURE.md
  system-information/
    CMakeLists.txt
    data/
    qml/
    src/
    tests/
  storage-overview/
    CMakeLists.txt
    data/
    qml/
    src/
    tests/
```

### Data flow

1. A small C++ provider reads a limited set of operating-system information.
2. The provider validates and normalizes the result.
3. QML presents the result using readable labels and appropriate empty states.
4. A user-triggered refresh asks the provider to read the information again.

Do not add a service, database, telemetry client, or always-running monitor.

## 5. Performance and reliability

- Keep data collection lightweight and bounded.
- Avoid polling and background refresh loops.
- Do not scan the filesystem.
- Avoid heavyweight KDE Frameworks dependencies unless a specific feature requires them.
- Handle missing files, permission restrictions, malformed values, and unsupported hardware gracefully.
- Keep the applications usable at small laptop resolutions and on systems with limited memory.

## 6. Visual design

Follow Micorid Horizon's visual language without copying its desktop shell or embedding theme-specific assumptions into data collection.

- Maintain readable contrast in light and dark modes.
- Use compact cards or grouped sections rather than oversized dashboards.
- Keep technical labels available, but explain unfamiliar terms in plain language.
- Do not rely on colour alone to communicate warnings or missing information.
- Respect standard window controls, keyboard navigation, and text scaling.

## 7. Privacy and permissions

The utilities are local viewers. They do not upload system details, collect analytics, or need an account.

They must not request administrator privileges. Reading a standard system information source may fail on a restricted system; that is an ordinary unavailable state, not a reason to escalate permissions.

Avoid displaying unique hardware identifiers. Only collect the information needed for the visible feature.

## 8. Testing plan

Automated tests cover deterministic calculations such as byte formatting, used-space calculation, and percentage boundaries. They do not depend on the host machine's mounted volumes.

CI configures and compiles both applications on Debian Trixie and runs the unit tests. Runtime and visual checks must be performed separately in a disposable Debian 13 / KDE Plasma 6 VM. Filesystem and removable-storage behavior should be checked on representative devices before release.

## 9. Milestones

- **0.1 Foundation:** architecture and user-facing component guide.
- **0.2 System Information:** first read-only application, parser tests, and CMake build integration.
- **0.3 Storage Overview:** mounted-volume reporting, tests, and build integration.
- **0.4 Packaging and polish:** Debian packaging, desktop launchers, accessibility and layout review.
- **Later OS integration:** add the package to the Micorid OS build only after runtime testing and review.

A milestone being merged means its source changes are in the repository. It does not by itself mean the application has been tested on every supported computer.
