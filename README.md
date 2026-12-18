# Photo Viewer

A **Qt6-based image viewer** inspired by Windows Photo Viewer (Windows 7 style), built with C++17 and CMake.

![Photo Viewer Screenshot](screenshots/photoviewer.png)

## Features

- **Windows 7-style UI** with frameless window using BOS window controls
- **Browse images** in a directory with keyboard/mouse navigation
- **Zoom** (Ctrl+Scroll, Ctrl+/-, preset levels 12.5%–3200%)
- **Fit to window** (Ctrl+0)
- **Rotate** (Ctrl+, / Ctrl+.)
- **Slideshow** (F11) with configurable interval
- **Delete to trash** (Del)
- **Copy to clipboard** (Ctrl+C)
- **Print support**
- **Fullscreen slideshow mode**
- **EXIF orientation** auto-correction
- **Mimetype integration** for file associations

## Supported Formats

All Qt6 supported formats including:
- **Standard**: JPEG, PNG, GIF, BMP, TIFF, WebP, SVG
- **Modern**: AVIF, HEIC/HEIF, JPEG XL
- **Professional**: PSD, RAW (CR2, CR3, NEF, ARW, DNG, ORF, RW2, PEF, SRW, etc.)
- **HDR/Scientific**: EXR, HDR
- And more via Qt6 image plugins

## Keyboard Shortcuts

| Shortcut | Action |
|---|---|
| `←` / `→` / `PgUp` / `PgDn` | Previous/Next image |
| `Ctrl+Scroll` / `Ctrl++` / `Ctrl+-` | Zoom in/out |
| `Ctrl+0` | Best fit (fit to window) |
| `Ctrl+,` / `Ctrl+.` | Rotate left/right |
| `F11` | Toggle slideshow |
| `Esc` | Exit slideshow / fullscreen |
| `Del` | Delete current image (to trash) |
| `Ctrl+C` | Copy image to clipboard |
| `Ctrl+P` | Print |
| `Space` | Pause/resume slideshow |

## Prerequisites

- **CMake** ≥ 3.16
- **C++17** compiler (GCC ≥ 8, Clang ≥ 7, MSVC ≥ 2019)
- **Qt6** ≥ 6.2 with components: `Widgets`, `PrintSupport`, `Svg`
- **KDE Frameworks** (optional): `KIO` for trash support (`ki18n`, `kio`)

### Install dependencies (Ubuntu/Debian)

```bash
sudo apt update && sudo apt install \
  cmake g++ qt6-base-dev qt6-tools-dev libqt6svg6-dev \
  libkf6ki18n-dev libkf6kio-dev  # optional, for trash support
```

### Install dependencies (Arch)

```bash
sudo pacman -S cmake qt6-base qt6-svg kio ki18n
```

### Install dependencies (Fedora)

```bash
sudo dnf install cmake gcc-c++ qt6-qtbase-devel qt6-qtsvg-devel kf6-ki18n-devel kf6-kio-devel
```

## Build & Run

```bash
# Clone and build
git clone https://github.com/Merdekasoft/ImageViewer.git
cd ImageViewer
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Run
./photoviewer [image-file-or-directory]
```

### Install system-wide (optional)

```bash
sudo make install
# Updates desktop database and mime types automatically via postinst
```

### Build Debian package

```bash
cd build
cpack -G DEB
# Creates photoviewer_1.0.0_amd64.deb
```

## Project Structure

```
├── main.cpp              # Main application (~724 lines)
├── Theme.h / Theme.cpp   # Theme system (light/dark, Windows 7 style)
├── CMakeLists.txt        # CMake build configuration
├── photoviewer.desktop   # Desktop entry
├── photoviewer.svg       # Application icon
├── photoviewer-mime.xml  # MIME type associations
├── qt-integration/       # BOS window controls (frameless, themed titlebar)
├── debian/               # Debian packaging (postinst for mime update)
├── screenshots/          # Screenshots for README
└── .gitignore
```

## Architecture

- **Single-window design**: One `QMainWindow` managing a directory of images
- **ImageView widget**: Custom widget handling zoom, pan, rotation, EXIF orientation
- **Theme system**: Dynamic stylesheet with Windows 7 aesthetics, follows system palette
- **BOS Window Controls**: Frameless window with custom titlebar (min/max/close) that matches KWin/BOS decorations
- **Async loading**: Images loaded in background to keep UI responsive
- **Trash integration**: Uses KIO (KDE) or fallback to permanent delete

## Configuration

Settings stored in `QSettings` (INI file or registry):
- Window geometry/state
- Last opened directory
- Slideshow interval
- Zoom preferences

## License

GPL-3.0-or-later

---

*Part of the [Merdekasoft](https://github.com/Merdekasoft) desktop suite.*