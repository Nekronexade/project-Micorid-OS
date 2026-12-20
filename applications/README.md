# Application Defaults

Micorid OS aims to provide sensible default applications while allowing people to choose alternatives. This directory defines the initial application choices, the proposed standard package set, and the safe way to generate distribution defaults.

You do not need to know Linux commands to understand the goal: when someone opens a folder, PDF, picture, web link, text file, document, spreadsheet, or presentation, Micorid should use a suitable application if that application is installed.

## Standard application package selection

The standard profile is recorded in [package-profile.json](package-profile.json). The experimental live ISO builder now reads this file to select its default applications. The unfinished installer does not consume it yet.

| Task | Debian package |
|---|---|
| Web browsing | `firefox-esr` |
| File management | `dolphin` |
| PDF documents | `okular` |
| Images | `gwenview` |
| Text editing | `kate` |
| Audio and video | `vlc` |
| Word processing | `libreoffice-writer` |
| Spreadsheets | `libreoffice-calc` |
| Presentations | `libreoffice-impress` |
| Qt 6 desktop integration | `libreoffice-qt6` |
| Breeze icons | `libreoffice-style-breeze` |

The office selection provides Writer, Calc, and Impress. It deliberately avoids the full `libreoffice` metapackage, which also brings in components such as Base, Draw, and Math. Those can remain available through Micorid Store when someone wants them.

**Important:** this is a package-selection definition, not an installer. The experimental live ISO builder consumes it during image creation. The unfinished Micorid installer does not use it yet, and the profile does not install anything on your everyday computer.

## Initial application choices

The defaults manifest in `defaults.json` lists the preferred desktop application for common tasks:

| Task | Preferred application | Desktop file |
|---|---|---|
| Web browsing | Firefox ESR | `firefox-esr.desktop` |
| File management | KDE Dolphin | `org.kde.dolphin.desktop` |
| PDF documents | KDE Okular | `org.kde.okular.desktop` |
| Images | KDE Gwenview | `org.kde.gwenview.desktop` |
| Text files | KDE Kate | `org.kde.kate.desktop` |
| Audio and video | VLC | `vlc.desktop` |
| Word processing | LibreOffice Writer | `libreoffice-writer.desktop` |
| Spreadsheets | LibreOffice Calc | `libreoffice-calc.desktop` |
| Presentations | LibreOffice Impress | `libreoffice-impress.desktop` |

These are preferred choices. The generator only selects a desktop application if its desktop file is actually present. Existing user-level choices must remain in control.

## Generate the initial XDG defaults

The generator scans installed desktop application files and selects only applications that are actually present. If a preferred application is missing, its MIME types are left unset so Debian and KDE can use their normal fallback behaviour.

From the repository root:

```sh
python3 applications/scripts/generate-defaults.py \
  --output /tmp/micorid-mimeapps.list
```

To test against a staging image or a temporary application directory, pass one or more explicit directories:

```sh
python3 applications/scripts/generate-defaults.py \
  --applications-dir /path/to/staged/usr/share/applications \
  --output /tmp/micorid-mimeapps.list
```

The output is an XDG `mimeapps.list` file. It is generated as a build artifact; the script does not install it, change the current user's settings, install applications, or run privileged commands.

## Tests

Run the standard-library tests without installing extra Python packages:

```sh
python3 -m unittest discover -s applications/tests -v
```

## User choice and safety

- Existing user-level MIME choices must take precedence over distribution defaults.
- The generator only selects desktop files it can find in the supplied application directories.
- Missing applications are skipped rather than assumed to be installed.
- The generator writes only to the output path explicitly supplied by the caller.
- It never edits the developer's desktop settings or runs as root.
- Package installation and first-login behaviour still require integration and testing in a disposable Debian 13 / KDE Plasma VM.

## Status

**0.4: standard package selection connected to the experimental live ISO.** The build reads this profile to include the selected applications, including LibreOffice Writer, Calc, and Impress. The XDG generator sets file associations for applications actually present in the live image. Installer integration and VirtualBox runtime testing remain future work.
