# Dolphin-Ryoku

**A colour-coded file browsing experience for KDE Dolphin.**

Dolphin-Ryoku is a customized fork of [KDE Dolphin](https://apps.kde.org/dolphin/), focused on making file identification faster and more visually intuitive through MIME-aware filename colouring.

Instead of displaying every filename in the same foreground colour, Dolphin-Ryoku assigns distinct colours to file categories, making it easier to distinguish different types of content at a glance.

## Features

### MIME-aware filename colouring

Files are identified using their MIME types and assigned category-specific colours.

The current colour system covers:

| Category | Visual identity |
|---|---|
| Directories | Gold |
| Scripts | Purple |
| Executables | Red |
| Archives | Orange |
| Documents | Teal |
| Images | Rose |
| Configuration | Blue-grey |
| Backups | Grey |
| Audio | Green |
| Video | Magenta |
| Code | Blue |
| Text | Sand |
| Binary data | Lavender |

### Selection-aware colours

Each category has two colour states:

- **Unselected:** A subdued colour that remains readable without overwhelming the interface.
- **Selected:** A brighter variation of the same category colour, maintaining visual distinction during selection.

### Non-intrusive integration

Dolphin-Ryoku focuses on filename text rather than redesigning Dolphin's interface.

The customization is designed to preserve the existing file manager experience, including icons, thumbnails, layouts, selection backgrounds and normal file-management behaviour.

Unsupported file types fall back to the existing foreground-colour behaviour.

## Project direction

Dolphin-Ryoku aims to make file browsing more informative without introducing unnecessary interface complexity.

The project prioritizes:

- Clear visual differentiation between file categories.
- Consistent colour behaviour across views.
- Minimal interference with existing Dolphin functionality.
- A lightweight implementation integrated into Dolphin's existing rendering pipeline.

The current colour mapping is defined in the source code rather than exposed through a settings interface.

## Building and packaging

This repository contains the modified Dolphin source.

For Arch Linux packaging and build instructions, see:

**[Dolphin-Ryoku Arch Packaging](https://github.com/ianmugi048/dolphin-packaging)**

## Upstream

Dolphin-Ryoku is based on [KDE Dolphin](https://apps.kde.org/dolphin/), developed as part of the KDE community.

The original project and its development history can be found at:

- [KDE Dolphin](https://invent.kde.org/system/dolphin)
- [Dolphin on KDE Applications](https://apps.kde.org/dolphin/)

Dolphin-Ryoku maintains its own modifications and development direction while building upon the existing Dolphin codebase.

## License

Dolphin-Ryoku retains the licensing terms of the upstream Dolphin components. Refer to the individual source-file headers and the `LICENSES/` directory for licensing information.
