#!/bin/bash

# {{PROJECT_NAME}} - iOS Build Script
# This script generates an Xcode project for iOS deployment (AUv3 + Standalone)
# NOTE: iOS builds are EXPERIMENTAL - focus testing on Mac builds

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Script directory
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

echo -e "${BLUE}🎵 {{PROJECT_NAME}} - iOS Build Script (EXPERIMENTAL)${NC}"
echo "=============================================="

# Check if we're in the right directory
if [ ! -f "$PROJECT_ROOT/CMakeLists.txt" ]; then
    echo -e "${RED}❌ Error: CMakeLists.txt not found. Please run this script from the project root.${NC}"
    exit 1
fi

# Check if Xcode is installed
if ! command -v xcodebuild &> /dev/null; then
    echo -e "${RED}❌ Error: Xcode is not installed or not in PATH.${NC}"
    echo "Please install Xcode from the Mac App Store."
    exit 1
fi

# Check if cmake is installed
if ! command -v cmake &> /dev/null; then
    echo -e "${RED}❌ Error: CMake is not installed.${NC}"
    echo "Please install CMake: brew install cmake"
    exit 1
fi

echo -e "${YELLOW}⚠️  NOTE: iOS builds are experimental. Focus testing on Mac builds.${NC}"
echo -e "${YELLOW}📱 Building for iOS/iPadOS (AUv3 + Standalone)${NC}"
echo ""

# Clean previous build if it exists
if [ -d "$PROJECT_ROOT/build" ]; then
    echo -e "${YELLOW}🧹 Cleaning previous build...${NC}"
    rm -rf "$PROJECT_ROOT/build"
fi

# Create build directory
echo -e "${BLUE}📁 Creating build directory...${NC}"
mkdir -p "$PROJECT_ROOT/build"

# Generate Xcode project for iOS
echo -e "${BLUE}🔨 Generating Xcode project for iOS...${NC}"
cd "$PROJECT_ROOT/build"

# NOTE: Replace YOUR_TEAM_ID with your Apple Developer Team ID
cmake -G Xcode \
    -DBUILD_FOR_IOS=ON \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=13.0 \
    -DCMAKE_OSX_ARCHITECTURES=arm64 \
    -DCMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM="YOUR_TEAM_ID" \
    -DCMAKE_XCODE_ATTRIBUTE_CODE_SIGN_STYLE="Automatic" \
    -DCMAKE_XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY="iPhone Developer" \
    -DCMAKE_XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY="1,2" \
    -DCMAKE_XCODE_ATTRIBUTE_ONLY_ACTIVE_ARCH="NO" \
    ..

if [ $? -eq 0 ]; then
    echo -e "${GREEN}✅ Xcode project generated successfully!${NC}"
    echo ""
    echo -e "${BLUE}📋 Next Steps:${NC}"
    echo "1. Open {{PROJECT_NAME}}.xcodeproj in Xcode"
    echo "2. Select your iOS device or simulator"
    echo "3. Choose target: {{PROJECT_NAME}}_AUv3 or {{PROJECT_NAME}}_Standalone"
    echo "4. Configure code signing in Xcode (replace YOUR_TEAM_ID with your Apple Developer Team ID)"
    echo "5. Build and run (⌘+R)"
    echo ""
    echo -e "${BLUE}🎯 Available Targets:${NC}"
    echo "   • {{PROJECT_NAME}}_AUv3 - Audio Unit v3 plugin"
    echo "   • {{PROJECT_NAME}}_Standalone - Standalone iOS app"
    echo ""
    echo -e "${BLUE}📱 iOS Host Apps for Testing:${NC}"
    echo "   • GarageBand iOS"
    echo "   • AUM (Audio Unit Manager)"
    echo "   • Cubasis"
    echo "   • BeatMaker 3"
    echo ""
    echo -e "${GREEN}🎉 Ready for iOS deployment!${NC}"
else
    echo -e "${RED}❌ Failed to generate Xcode project.${NC}"
    echo "Check the error messages above for details."
    exit 1
fi

