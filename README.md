# DimSnap

DimSnap is a precision screenshot and screen recording application designed with native integrations for Windows, macOS, and Linux.

## Key Features
- **Precision Mode**: Accurately capture pixel-perfect dimensions.
- **Free Draw Mode**: Drag and select regions intuitively with a rubber band.
- **Native OS Plugins**: Enjoy acrylic blur and dark mode on Windows 10/11, Retina Display support on macOS, and X11/Wayland compatibility on Linux.
- **Multi-Monitor Settings**: Full multi-screen environment tracking to ensure correct sizing across varying screen DPIs.
- **Rich Settings**: Highly customizable formats (PNG, JPEG, WebP), hotkeys, layout appearances, and system-startup interactions.

## Installation & Build Guide

### Prerequisites
- [CMake](https://cmake.org) (3.20 or newer)
- [Qt 6](https://www.qt.io) (Core, Widgets, Gui)
- A C++17 compatible compiler (GCC, Clang, or MSVC)

---

### Method 1: The Automated Build Script (Cross-Platform)
A bash proxy script is included in the project root to compile DimSnap out-of-the-box for all OSes. If you're running a Unix-like system (or Git Bash for Windows), you can trigger it via:

```bash
chmod +x build_all.sh
./build_all.sh
```
This generates binaries inside `build/windows/`, `build/macos/`, or `build/linux/`.

---

### Method 2: Manual Compilation

#### 🪟 Windows
1. Open up a Developer Command Prompt (or Git Bash mapping to MSVC).
2. Configure CMake and build the release:
   ```bash
   mkdir build && cd build
   cmake .. -DCMAKE_BUILD_TYPE=Release
   cmake --build . --config Release
   ```
3. **Packaging the Installer**: We use [NSIS](https://nsis.sourceforge.io/). After downloading NSIS, simply right-click `installers/windows/dimsnap.nsi` and select "Compile NSIS Script" to generate `DimSnap-Setup.exe`.

#### 🍎 macOS
1. Open Terminal.
2. Build the app bundle:
   ```bash
   mkdir build && cd build
   cmake .. -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13 -DCMAKE_BUILD_TYPE=Release
   cmake --build . --config Release
   ```
3. **Packaging the Installer (DMG)**: Run the provided packaging script to layout the `.app` folder into a distributable Apple `.dmg`:
   ```bash
   cd installers/macos
   chmod +x create_dmg.sh
   ./create_dmg.sh
   ```

#### 🐧 Linux (Debian/Ubuntu, Arch, Fedora)
1. Install Qt6 development tools (e.g., `sudo apt install qt6-base-dev qt6-tools-dev`).
2. Build natively, maximizing your cores (`-j` limits jobs):
   ```bash
   mkdir build && cd build
   cmake .. -DCMAKE_BUILD_TYPE=Release
   cmake --build . -j$(nproc)
   ```
   *Note: Using a `Wayland` compositor expects `grim` for captures, and default `xcb` uses native screen frames.*
3. **Packaging the AppImage**: Download [appimage-builder](https://appimage-builder.readthedocs.io/), navigate to `installers/linux`, and run:
   ```bash
   appimage-builder --recipe AppImageBuilder.yml
   ```
   This bundles everything into a portable, run-anywhere `.AppImage`.

## Contact & License
See `LICENSE.txt` inside the repository.
