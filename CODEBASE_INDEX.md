# DimSnap Codebase Index

**DimSnap** is a Qt6-based C++ screenshot and screen capture utility designed to run smoothly in the background via the system tray. It features standard area selection capture as well as precision dimension-based capture with support for physical and digital units (pixels, millimeters, centimeters, inches).

## Project Structure

- **CMakeLists.txt**: Build configuration file requiring CMake 3.20+. Uses `FetchContent` to download and link `QHotkey`. Required Qt components: `Core`, `Widgets`, `Gui`.

### Source Code (`src/`, `include/`)

#### 1. Core Application
- `main.cpp`: Entry point. Initializes the Qt application, sets it to not quit on last window closed, and instantiates the hidden main window.
- `mainwindow.h` / `mainwindow.cpp`: The primary controller. Remains hidden during runtime, manages the `SystemTray` and `HotkeyManager`. Instantiates the `CaptureOverlay` when a capture is triggered.
- `systemtray.h` / `systemtray.cpp`: Manages the system tray icon, providing a context menu to trigger captures, open settings, or quit the application.
- `hotkeymanager.h` / `hotkeymanager.cpp`: Wrapper around the external `QHotkey` library to manage global keyboard shortcuts for the application.

#### 2. Screen Capture & Overlay
- `screencapture.h` / `screencapture.cpp`: Backend utility class to take static screenshots using `QScreen::grabWindow`, manage clipboard copying, and handle file saving.
- `captureoverlay.h` / `captureoverlay.cpp`: The primary transparent, full-screen overlay widget where the user selects the capture bounds. Manages the rubber band objects and handles keyboard/mouse events during a capture session.
- `modeselector.h` / `modeselector.cpp`: A prompt dialog that lets the user choose between `FreeDrawMode` and `PrecisionMode` at the start of a capture.
- `selectionrubberband.h` / `selectionrubberband.cpp`: UI element representing the dynamic bounding box drawn by the user in free-draw mode.
- `fixedsizerubberband.h` / `fixedsizerubberband.cpp`: UI element for `PrecisionMode` where a fixed physical or digital dimension bounding box is moved around the screen.
- `dimensioninputdialog.h` / `dimensioninputdialog.cpp`: The dialog allowing users to enter custom dimensions for the precision capture mode.

#### 3. Utilities & Settings
- `unitconverter.h` / `unitconverter.cpp`: Handles screen DPI queries and converts scalar dimensions between pixels, millimeters, inches, and centimeters.
- `unitselector.h` / `unitselector.cpp`: A simple combobox or selection widget to pick the active measurement unit.
- `settings.h` / `settings.cpp`: Singleton wrapper around `QSettings` managing user preferences like auto-save behavior, file patterns, overlay opacity and color, default unit, and hotkeys.
- `settingsdialog.h` / `settingsdialog.cpp`: Graphical interface for users to configure the application settings.

## Dependencies

- **Qt6**: Core, Widgets, Gui
- **QHotkey**: A third-party library for global system hotkeys (Fetched dynamically via CMake).
