# Micorid OS and the Horizon component

Micorid OS is an independent Debian-based operating system. Its longer-term work includes original distribution branding, KDE Plasma defaults, a curated app set, installer experience, boot/login integration, reproducible Debian-compatible ISO builds, versioned releases, and updates.

Micorid Horizon is only the visual desktop component. It is packaged as a normal data-only Debian package and uses standard Plasma, icon, wallpaper, GRUB, and Plymouth asset locations. It does not replace `apt` or `dpkg`, own repository/update logic, generate ISOs, or change installation defaults. Later OS-level packaging can include this component and select safe defaults through the distribution's image configuration.

Keep the boundary explicit: a successful Horizon `.deb` build is not an ISO build, installer release, update mechanism, or complete Micorid OS release. Those should be designed as separate Debian-compatible layers when the OS project adds their source and build definitions.
