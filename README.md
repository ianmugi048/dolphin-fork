# Dolphin-Ryoku

**A colour-coded file browsing experience for KDE Dolphin.**
<img width="1364" height="744" alt="image" src="https://github.com/user-attachments/assets/b7e74f05-cb69-40e2-83f2-29c49fe8c4eb" />
<img width="1364" height="768" alt="image" src="https://github.com/user-attachments/assets/0f0b6982-fd83-463e-b6ce-215631a28598" />


I know someone might wonder, "Why go through the trouble of doing all this?" I'll have you know that at the time of the making, I have a 1366x768 crap TN panel, and the default colours were increasingly difficult to see. Also, I did it just because I can, the power of FOSS!


Dolphin-Ryoku is a customized fork of [KDE Dolphin](https://apps.kde.org/dolphin/), focused on making file identification faster and more visually intuitive through MIME-aware filename colouring.

Instead of displaying every filename in the same foreground colour, Dolphin-Ryoku assigns distinct colours to file categories, making it easier to distinguish different types of content at a glance.

## Installation

### Arch Linux and Arch-based distributions

Dolphin-Ryoku can be built and installed using the dedicated Arch packaging repository.

**1. Install the build prerequisites**

```bash
sudo pacman -S --needed base-devel git
```

**2. Clone the packaging repository**

```bash
git clone https://github.com/ianmugi048/dolphin-packaging.git
cd dolphin-packaging
```

**3. Build and install Dolphin-Ryoku**

```bash
makepkg -si
```

This downloads the upstream Dolphin source, applies the Dolphin-Ryoku modifications, builds the package and installs it through Pacman.

**4. Launch Dolphin**

```bash
dolphin
```

### Important notes

- The package is built locally from source; the first build may take some time.
- Dolphin-Ryoku replaces the distribution's standard `dolphin` package rather than installing alongside it.
- Existing Dolphin settings and personal files are not intentionally removed.
- Package dependencies are handled by Pacman during installation.

### Packaging repository

[ianmugi048/dolphin-packaging](https://github.com/ianmugi048/dolphin-packaging)

I see no reason why building from source shouldn't work for other distros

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
