cmake_minimum_required(VERSION 3.20)
project(DimSnap VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Set application metadata
set(APP_NAME "DimSnap")
set(APP_VERSION "1.0.0")
set(APP_ICON "resources/icons/dimsnap.ico")

# Platform detection
if(WIN32)
    set(PLATFORM "Windows")
elseif(APPLE)
    set(PLATFORM "macOS")
elseif(UNIX AND NOT APPLE)
    set(PLATFORM "Linux")
endif()

message(STATUS "Building for ${PLATFORM}")

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui)

# Source files
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/systemtray.cpp
    src/hotkeymanager.cpp
    src/captureoverlay.cpp
    src/fixedsizerubberband.cpp
    src/dimensioninputdialog.cpp
    src/screencapture.cpp
    src/modeselector.cpp
    src/unitconverter.cpp
    src/unitselector.cpp
    src/settings.cpp
    src/settingsdialog.cpp
    src/notificationtoast.cpp
    src/multimonitormanager.cpp
    src/selectionrubberband.cpp
    src/platformmanager.cpp
)

# Platform-specific sources
if(WIN32)
    list(APPEND SOURCES
        src/windowsintegration.cpp
    )
elseif(APPLE)
    list(APPEND SOURCES
        src/macintegration.mm
    )
elseif(UNIX AND NOT APPLE)
    list(APPEND SOURCES
        src/linuxintegration.cpp
    )
endif()

# Header files
set(HEADERS
    include/mainwindow.h
    include/systemtray.h
    include/hotkeymanager.h
    include/captureoverlay.h
    include/fixedsizerubberband.h
    include/selectionrubberband.h
    include/dimensioninputdialog.h
    include/screencapture.h
    include/modeselector.h
    include/unitconverter.h
    include/unitselector.h
    include/settings.h
    include/settingsdialog.h
    include/notificationtoast.h
    include/multimonitormanager.h
    include/platformmanager.h
)

# Platform-specific headers
if(WIN32)
    list(APPEND HEADERS
        include/windowsintegration.h
    )
elseif(APPLE)
    list(APPEND HEADERS
        include/macintegration.h
    )
elseif(UNIX AND NOT APPLE)
    list(APPEND HEADERS
        include/linuxintegration.h
    )
endif()

# Resource files
set(RESOURCES
    resources/resources.qrc
)

# Add QHotkey
include(FetchContent)
FetchContent_Declare(
    QHotkey
    GIT_REPOSITORY https://github.com/Skycoder42/QHotkey.git
    GIT_TAG master
)
FetchContent_MakeAvailable(QHotkey)

# Create executable
add_executable(dimsnap ${SOURCES} ${HEADERS} ${RESOURCES})

# Include directories
target_include_directories(dimsnap PRIVATE 
    include
    ${qhotkey_SOURCE_DIR}
)

# Link libraries
target_link_libraries(dimsnap Qt6::Core Qt6::Widgets Qt6::Gui QHotkey::QHotkey)

# Platform-specific linker flags
if(APPLE)
    target_link_libraries(dimsnap "-framework Cocoa")
    target_link_libraries(dimsnap "-framework Foundation")
    
    # Create macOS bundle
    set_target_properties(dimsnap PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_SOURCE_DIR}/resources/Info.plist
        MACOSX_BUNDLE_ICON_FILE dimsnap.icns
    )
elseif(WIN32)
    # Windows specific
    target_link_libraries(dimsnap dwmapi shell32)
    
    # Add Windows icon
    set(APP_ICON_RESOURCE_WINDOWS "${CMAKE_SOURCE_DIR}/resources/dimsnap.rc")
    target_sources(dimsnap PRIVATE ${APP_ICON_RESOURCE_WINDOWS})
endif()

# Install rules
install(TARGETS dimsnap DESTINATION bin)

if(WIN32)
    install(FILES ${CMAKE_SOURCE_DIR}/installers/windows/dimsnap.ico DESTINATION .)
elseif(APPLE)
    install(FILES ${CMAKE_SOURCE_DIR}/resources/dimsnap.icns DESTINATION .)
elseif(UNIX)
    install(FILES ${CMAKE_SOURCE_DIR}/resources/dimsnap.desktop DESTINATION share/applications)
    install(FILES ${CMAKE_SOURCE_DIR}/resources/icons/dimsnap.png DESTINATION share/icons/hicolor/128x128/apps)
endif()