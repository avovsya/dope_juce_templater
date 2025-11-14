#!/bin/bash

# {{PROJECT_NAME}} Build Script
# Builds the plugin for VST3 and Standalone formats on macOS

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Parse command line arguments
BUILD_TYPE="Debug"  # Default to Debug
if [[ "$1" == "--release" ]]; then
    BUILD_TYPE="Release"
fi

# Get the script directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"

echo -e "${GREEN}Building {{PROJECT_NAME}} ($BUILD_TYPE version)...${NC}"

# Create build directory
BUILD_DIR="$PROJECT_DIR/build"
mkdir -p "$BUILD_DIR"

# Change to build directory
cd "$BUILD_DIR"

# Configure with CMake
echo -e "${YELLOW}Configuring with CMake...${NC}"
cmake .. -DCMAKE_BUILD_TYPE=$BUILD_TYPE

# Build the project
echo -e "${YELLOW}Building project...${NC}"
cmake --build . --config $BUILD_TYPE --parallel $(sysctl -n hw.ncpu)

echo -e "${GREEN}Build completed successfully!${NC}"

# Show build artifacts
echo -e "${YELLOW}Build artifacts:${NC}"
find . -name "*.vst3" -o -name "*.component" -o -name "*.app" | while read file; do
    echo "  $file"
done

