#!/bin/bash

# DimSnap Cross-Platform Build Script
VERSION="1.0.0"

echo "Building DimSnap ${VERSION} for all platforms"

# Windows build
echo "Building for Windows..."
mkdir -p build/windows
cd build/windows
cmake ../.. -DCMAKE_TOOLCHAIN_FILE=../../cmake/mingw-toolchain.cmake
cmake --build . --config Release
cd ../..

# macOS build
echo "Building for macOS..."
mkdir -p build/macos
cd build/macos
cmake ../.. -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13
cmake --build . --config Release
cd ../..

# Linux build
echo "Building for Linux..."
mkdir -p build/linux
cd build/linux
cmake ../.. -DCMAKE_BUILD_TYPE=Release
cmake --build .
cd ../..

echo "Build complete! Packages available in installers/"
