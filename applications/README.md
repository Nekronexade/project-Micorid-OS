# Application Defaults

Micorid OS aims to provide sensible default applications while allowing people to choose alternatives. This directory records the design and integration requirements before defaults are added to an installable system image.

## Goals

- Use standard Debian packages and desktop integration.
- Respect KDE Plasma's Preferred Applications settings and the XDG desktop-entry and MIME-association standards.
- Make defaults easy to change through normal desktop settings.
- Never force an application that is not installed or available.
- Keep user choices separate from distribution-provided initial defaults.
- Avoid replacing Debian's APT or inventing a separate application-management system.

## Initial application categories

The first implementation should cover these everyday tasks:

| Category | Expected integration |
|---|---|
| Web browser | Preferred browser and common web links |
| File manager | Folders and file-manager requests |
| Mail | Mail links, only when a mail client is installed |
| Media player | Common audio and video file types |
| Image viewer | Common image file types |
| Text editor | Plain-text files |
| PDF viewer | PDF documents |

The project has not yet selected a mandatory application for every category. The implementation must detect installed desktop applications and provide safe fallbacks rather than assuming a particular third-party app is present.

## Technical approach

1. Ship distribution defaults as XDG `mimeapps.list` data only for desktop applications included in the Micorid image.
2. Use valid desktop-file IDs and MIME types from the installed applications.
3. Keep user-level choices in the standard user configuration location; never overwrite an existing user's preferences during upgrades.
4. Use KDE's Preferred Applications interface where it offers a category-level choice.
5. Validate every referenced desktop file and MIME association during packaging/CI.
6. Test first-login behaviour, changing a default, and upgrading without losing user choices in a disposable Debian 13 KDE Plasma VM.

## Safety and compatibility

- Do not run applications as root to set defaults.
- Do not modify the host developer's KDE configuration during development.
- Do not assume that a browser, media player, or mail client is installed merely because a MIME type exists.
- Do not claim a default is active until the selected desktop file is installed and the desktop environment recognises it.
- Prefer Debian-provided applications and preserve the user's ability to install alternatives through Micorid Store.

## Status

**Design foundation only.** No default application associations are installed by this document. The next implementation step is to define the actual Micorid image's included application set, then generate and validate matching XDG/KDE defaults.
