# Micorid Horizon 0.1 implementation status

Micorid OS is a complete-distribution effort; this status file covers only the optional desktop-theme component. The installer, curated application set, OS defaults, reproducible ISO pipeline, release/update process, and distribution branding beyond Horizon remain OS-level work and do not belong in this theme package.

## Included in the prototype

- Original four-facet geometric symbol; dark, light, monochrome, application-icon, and boot-logo artwork.
- Navy/teal and warm-pearl color definitions, typography guidance, GTK appearance presets, and static vector wallpaper masters.
- Plasma 6 Global Theme metadata, top panel / floating dock layout script, wallpaper selection, Plasma Style SVG elements, KDE dark/light color schemes, and an Aurorae window-decoration package.
- GRUB theme file and Plymouth script source with assets; neither is selected by the package.
- Data-only Debian package build script and structural validation script.

## Incomplete; do not activate

- SDDM QML greeter and Plasma lock-screen QML are not implemented. Shared logo-free artwork is ready.
- Plasma splash QML is not implemented.
- Plymouth script is a visual prototype only. It lacks encrypted-volume password/question input and shutdown/resume handling, so it must not be selected on a system that needs those flows.
- GRUB theme is structurally authored but needs boot testing against the target GRUB build, font availability, and recovery menu.
- GTK presets require the Breeze GTK theme and Micorid icons to be present; GTK apps may override system colors themselves.
- Visual rendering and interaction must still be reviewed in a disposable Plasma 6.3.6 Wayland VM, including multiple screens, high DPI, screen readers, reduced motion, and 4 GB RAM.
