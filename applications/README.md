# Application Defaults

Micorid OS aims to provide sensible default applications while allowing people to choose alternatives. This directory defines the initial application choices, the proposed standard package set, and the safe way to generate distribution defaults.

You do not need to know Linux commands to understand the goal: when someone opens a folder, PDF, picture, web link, text file, document, spreadsheet, or presentation, Micorid should use a suitable application if that application is installed.

## Standard application package selection

The proposed standard profile is recorded in [package-profile.json](package-profile.json). It describes which Debian packages the future Micorid installer or ISO builder should include by default.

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

**Important:** this is a package-selection definition, not an installer yet. The repository does not currently contain the Micorid OS image builder or installer profile that would consume it. The packages are not installed on a computer by this file alone.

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

**0.3: standard package selection and office associations defined.** The profile describes the intended default applications, including LibreOffice Writer, Calc, and Impress. The XDG generator can set their file associations when present. Connecting this profile to a real installer or ISO build remains future work.
