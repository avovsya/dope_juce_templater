#!/bin/bash

# {{PROJECT_NAME}} Deployment Script
# Deploys VST3 and Standalone app to system directories

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Get the script directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
BUILD_DIR="$PROJECT_DIR/build"

echo -e "${GREEN}Deploying {{PROJECT_NAME}}...${NC}"

# Check if build directory exists
if [ ! -d "$BUILD_DIR" ]; then
    echo -e "${RED}Error: Build directory not found. Run ./Scripts/build.sh first.${NC}"
    exit 1
fi

# Find VST3
VST3_PATH=$(find "$BUILD_DIR" -name "{{PROJECT_NAME}}.vst3" -type d | head -n 1)
if [ -n "$VST3_PATH" ]; then
    echo -e "${YELLOW}Deploying VST3...${NC}"
    VST3_DEST="$HOME/Library/Audio/Plug-Ins/VST3"
    mkdir -p "$VST3_DEST"
    rm -rf "$VST3_DEST/{{PROJECT_NAME}}.vst3"
    cp -R "$VST3_PATH" "$VST3_DEST/"
    echo -e "${GREEN}✓ VST3 deployed to $VST3_DEST${NC}"
else
    echo -e "${YELLOW}Warning: VST3 not found in build directory${NC}"
fi

# Find Standalone app
APP_PATH=$(find "$BUILD_DIR" -name "{{PROJECT_NAME}}.app" -type d | head -n 1)
if [ -n "$APP_PATH" ]; then
    echo -e "${YELLOW}Deploying Standalone app...${NC}"
    APP_DEST="/Applications"
    rm -rf "$APP_DEST/{{PROJECT_NAME}}.app"
    cp -R "$APP_PATH" "$APP_DEST/"
    echo -e "${GREEN}✓ Standalone app deployed to $APP_DEST${NC}"
else
    echo -e "${YELLOW}Warning: Standalone app not found in build directory${NC}"
fi

echo -e "${GREEN}Deployment completed successfully!${NC}"

