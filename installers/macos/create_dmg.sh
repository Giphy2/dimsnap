#!/bin/bash

# DimSnap macOS DMG Creator
APP_NAME="DimSnap"
APP_VERSION="1.0.0"
BUILD_DIR="../../build"
DMG_NAME="${APP_NAME}-${APP_VERSION}.dmg"

# Create DMG structure
mkdir -p dmg
cp -r "${BUILD_DIR}/${APP_NAME}.app" dmg/

# Create Applications symlink
ln -s /Applications dmg/Applications

# Create background
mkdir -p dmg/.background
cp background.png dmg/.background/

# Create DMG
hdiutil create -volname "${APP_NAME}" \
               -srcfolder dmg \
               -ov -format UDZO \
               "${DMG_NAME}"

# Clean up
rm -rf dmg

echo "Created ${DMG_NAME}"
