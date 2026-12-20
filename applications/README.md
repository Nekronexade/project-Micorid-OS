# Application Defaults

Micorid OS aims to provide sensible default applications while allowing people to choose alternatives. This directory defines the initial application set and the safe way to generate distribution defaults.

You do not need to know Linux commands to understand the goal: when someone opens a folder, PDF, picture, web link, or text file, Micorid should use a suitable application if that application is installed.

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

These are preferred choices, not a claim that every application is already installed. Optional applications must not be pulled onto a user's computer just to set a file association.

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
- Missing optional applications are skipped rather than installed.
- The generator writes only to the output path explicitly supplied by the caller.
- It never edits the developer's desktop settings or runs as root.
- The actual image package integration and first-login behaviour still need validation in a disposable Debian 13 / KDE Plasma VM.

## Status

**0.2: XDG defaults generation foundation implemented.** The curated candidate list, installed-application detection, deterministic MIME association output, and unit tests are present. Integration into the Micorid image profile and runtime verification remain future work.
