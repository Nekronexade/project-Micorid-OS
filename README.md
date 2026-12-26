# Micorid OS

<p align="center">
  <strong>A Debian-based Linux operating system project with a desktop experience of its own.</strong>
</p>

Micorid OS is an independent operating system project built on **Debian Linux**. The goal is to create a polished, friendly, customizable desktop that brings together the clean feel of macOS, the flexibility of Linux, and Micorid's own identity.

This repository is where Micorid is being built. The project is still under development, so some parts are ready to explore while others are planned or being tested.

> **New here?** You do not need to know programming or Linux to understand this page. Start with [What is Micorid OS?](#what-is-micorid-os) and [Project progress](#project-progress).

## What is Micorid OS?

Think of an operating system as the main software that makes a computer usable. Windows, macOS, and Linux distributions such as Debian are examples.

Micorid OS is being created as its own Debian-based Linux distribution. It is intended to have:

- **A familiar desktop:** a carefully designed KDE Plasma experience with a modern, Mac-inspired look.
- **Its own visual identity:** Micorid colours, icons, wallpapers, and interface details.
- **Personalisation:** options to choose a colour style yourself or, where supported, let the desktop take colours from your wallpaper.
- **Everyday tools:** a simple way to find and install applications, plus useful built-in utilities.
- **A complete installation experience:** an installer and a bootable USB image when the project reaches that stage.

Micorid uses Debian as its foundation. That means it can build on Debian's established software ecosystem instead of trying to reinvent all the underlying parts of Linux.

## What can I try today?

The current work is focused on **Micorid Horizon**, the desktop appearance and personalisation layer, and **Micorid Store**, Micorid's planned application centre.

| Component | Current status |
|---|---|
| Debian-based project foundation | In place |
| Micorid Horizon 0.2 adaptive colour engine | Merged into the main branch |
| Horizon 0.3 graphical appearance controller | Under review; needs a real KDE virtual-machine test |
| Micorid Store 0.1 interface foundation | Merged into the main branch |
| Micorid Store 0.2 live Debian catalogue | Implemented in review branch; CI build passed |
| Micorid Store 0.3 Flatpak catalogue | Merged into main |
| Micorid Store 0.4 Debian and Flatpak transactions | Merged; runtime testing still required |
| Micorid Store 0.5 unified catalogue | Merged into main |
| Micorid Store 0.6 update discovery | Merged into main; runtime testing still required |
| Micorid Store 0.7 update management | Merged into main; runtime testing still required |
| Live software catalogues | Implemented in Store 0.2–0.5; runtime testing still required |
| Application install and removal | Implemented in Store 0.4; runtime testing still required |
| Micorid installer foundation | In development; Calamares selected and module inventory audited |
| Micorid Horizon Calamares branding package | Debian package builder and CI package inspection implemented; VM preview pending |
| Calamares configuration plan | Implemented as inactive design manifests; not an active installer |
| Micorid Horizon Calamares branding | Branding descriptor and SVG artwork implemented; inactive pending VM review |
| Complete Micorid OS installer | Planned; configuration, disk workflow, and VM testing still required |
| Experimental live ISO build pipeline | PR #36 adds explicit live-user creation, SDDM autologin, and a QEMU desktop boot check; CI and VirtualBox testing pending |

**Important:** Micorid is not yet a finished, ready-to-install operating system. The Store's first interface preview does not install software, and a theme package or development build is not a complete Micorid OS installer.

## Project progress

Micorid is being developed in stages. Here is the roadmap in everyday language.

### Phase 1 and 2: Foundations and desktop identity

Build the base system and establish the Micorid look and feel: the desktop style, colours, icons, wallpapers, and core design.

### Phase 3: Software and everyday experience

Make Micorid useful for everyday computer tasks.

- **Micorid Store:** a friendly graphical place to discover and manage applications. Versions 0.1–0.4 provide the interface, live Debian and Flatpak catalogues, and source-specific installation/removal. Version 0.5 combines both sources into one searchable catalogue. Version 0.6 discovers available Debian and current-user Flatpak updates. Version 0.7 adds explicit per-application update actions and is merged into main; runtime testing is still required. See the [Micorid Store guide](store/README.md).
- **Software sources:** browse and search Debian applications through PackageKit and optional Flatpak applications through configured Flatpak remotes. Installation and removal are implemented, with runtime testing still required. Update discovery is implemented in 0.6; per-application update actions are implemented in 0.7; runtime testing is still required.
- **Application defaults:** choose sensible default apps for common tasks, such as browsing the web, managing files, and playing media.
- **Micorid utilities:** add helpful tools that make the system easier to use.

### Phase 4: Installation system

**In progress.** The installer foundation selects Debian's Calamares framework and defines Micorid's configuration boundary and disk-safety rules. It includes read-only firmware-mode detection and a Debian 13 module inventory audit.

The configuration plan now has a real Micorid Horizon Calamares branding component, including its descriptor, geometric application icon, and welcome logo. A build helper now creates an inactive Debian package containing those files, and CI inspects its metadata and contents. The package is not installed, the branding is not selected by an active Calamares `settings.conf`, and the installer launcher and disk-writing workflow are still absent. The next validation is a visual preview in a disposable Debian 13 live virtual machine, followed by non-destructive installer-page checks before any installation features are enabled.

See the [installer guide](installer/README.md) and [architecture notes](installer/docs/ARCHITECTURE.md).

### Phase 5: Bootable ISO

**Experimental live-image build in progress.** PR #36 fixes the missing Debian live-user setup package, explicitly enables the graphical target and SDDM autologin, and adds a QEMU runtime smoke test that checks the live account and Plasma session processes. The image includes the approved application profile, Micorid Horizon, Store, and Utilities. It does not include an installer. Custom login and boot artwork remain inactive until their own runtime and recovery paths are validated. A successful QEMU test must still be followed by a visual VirtualBox boot and application check.

After the live desktop passes its VM checks, continue with the separate installer-image milestone: a reviewed Calamares configuration, safe installation workflow, bootloader setup, and full installation tests on disposable VM disks. A live test image and an installable image are different milestones.

### Phase 6: Releases and testing

Use the GitHub **Releases** page as the official place to publish Micorid OS images. Publish experimental builds before stable releases so testers can try the desktop and report problems without confusing a test build with a finished operating system.

Every test ISO release must include its experimental status, version and build date, supported architecture, what works and what is not included, known issues, VirtualBox testing instructions, and a SHA-256 checksum. Stable releases require successful disposable-VM installation and boot tests, documented hardware testing, release notes, and recovery guidance. See the [release and testing policy](releases/README.md).

*Roadmap items describe the intended work. They should not be read as completed features until their status is updated.*

## Who is Micorid for?

The aim is to make Micorid approachable for people who simply want to use their computer, while still allowing Linux enthusiasts and developers to explore and improve it.

You can follow the project without being a programmer. If you are a developer, the technical guides and scripts in this repository provide the deeper details.

## Try the current Horizon development work

Horizon is a desktop component, not the full operating system installer.

Before trying development builds:

1. Read the [isolated preview guide](theme/preview/README.md).
2. Use a disposable Debian 13 virtual machine with KDE Plasma 6.3.6 Wayland for testing.
3. Keep experiments separate from your everyday computer installation.

The Horizon palette engine has a [dedicated guide](theme/color-engine/README.md) explaining its colour modes and how to preview or apply them.

The current Horizon 0.3 appearance controller is still awaiting a real Plasma virtual-machine review. Some behaviours may differ from what is shown in development previews.

## Technical information for developers

This section is intentionally kept separate from the introduction. You can skip it if you are here to learn what Micorid is.

### Current development environment

- Base distribution: Debian 13 (Trixie)
- Desktop: KDE Plasma 6
- Display session: Wayland
- Main language/tooling: Python, C++, QML, shell scripts, CMake, Qt 6, and KDE Frameworks 6 where needed

### Build the Horizon package

Run these commands from the repository's top-level folder:

```sh
python3 theme/scripts/render-assets.py
python3 theme/scripts/validate.py
python3 theme/scripts/build-package.py
```

Asset rendering requires ImageMagick 7 with SVG support. Package building requires `dpkg-deb`, CMake, Extra CMake Modules, Qt 6 development files, and KDE Frameworks 6 development files, including KCMUtils and I18n.

The build script creates a Debian package in the build output. It does **not** install the package or change the active desktop.

### Validate the installer foundation

Run the source-structure check from the repository root:

```sh
python3 installer/scripts/validate.py
python3 -m unittest discover -s installer/tests -v
python3 installer/scripts/build-branding-package.py --output-dir /tmp/micorid-installer-packages
dpkg-deb --info /tmp/micorid-installer-packages/micorid-calamares-branding_0.1.0_all.deb
dpkg-deb --contents /tmp/micorid-installer-packages/micorid-calamares-branding_0.1.0_all.deb
```

These checks validate project metadata, inactive configuration plans, and the Calamares branding descriptor and artwork. The branding tests use PyYAML to read the descriptor. They do not launch Calamares or test disk, account, bootloader, or installation operations. To inspect the current live-session firmware mode, run `python3 installer/scripts/detect-boot-mode.py`. To audit installed Calamares module files, run `python3 installer/scripts/audit-calamares-modules.py` after installing the Debian package.

### Build the Micorid Store preview

The [Store guide](store/README.md) explains the current preview and its limitations. The Store can be compiled separately with CMake; building it does not install it or change your desktop.

### Horizon documentation

- [Horizon implementation status](theme/docs/STATUS.md)
- [Visual design specification](theme/design/visual-spec.md)
- [Adaptive colour system design](theme/design/dynamic-color-system.md)
- [Palette engine guide](theme/color-engine/README.md)
- [Safe, isolated preview guide](theme/preview/README.md)

## A few Linux words, explained

- **Debian:** the Linux distribution Micorid is built on. It provides the core system and a large collection of software.
- **KDE Plasma:** the desktop environment. It provides the panels, app launcher, windows, settings, and much of what you see on screen.
- **APT:** Debian's package manager. It handles installing, updating, and removing software.
- **Package:** an application or system component bundled in a format that Linux can install and manage.
- **Virtual machine (VM):** a computer simulated inside another computer. It lets developers test changes without experimenting on their everyday system.
- **ISO:** a disk-image file that can be used to create a bootable USB installer.

## Following development

Micorid is a work in progress. Features, screenshots, and instructions may change as development continues. Check the project discussions and pull requests to see what is being worked on, and read the status notes before trying experimental components.

Thanks for taking an interest in Micorid OS. Whether you are here to explore, test, learn, or contribute, welcome!

## Credits and acknowledgements

Micorid OS is an independent project built on Debian and other open-source technologies. See [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md) for third-party project links, attribution, and licensing notes.

**AI assistance:** ChatGPT by OpenAI assisted with architecture discussions, implementation planning, code drafting, documentation, and troubleshooting. The Micorid OS maintainer reviews and decides which changes are accepted. This acknowledgement does not imply ownership, endorsement, or authorship of Micorid OS by OpenAI.
