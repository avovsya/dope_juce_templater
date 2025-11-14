#!/bin/bash

# JUCE Plugin Generator Script
# Creates a new plugin project from template with full configuration

set -e  # Exit on any error

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

#==============================================================================
# Helper Functions

show_usage() {
    echo "Usage: ./create_plugin.sh <project_name> [options]"
    echo ""
    echo "Required:"
    echo "  project_name              Name of the plugin (e.g., MySynth, MyEffect)"
    echo ""
    echo "Options:"
    echo "  --type TYPE               Plugin type: synth|effect|midi-effect|midi-producer (default: effect)"
    echo "  --company NAME            Company name (default: YourCompany)"
    echo "  --manufacturer-code CODE  4-character manufacturer code (auto-generated if not provided)"
    echo "  --plugin-code CODE        4-character plugin code (auto-generated if not provided)"
    echo "  --bundle-id ID            Bundle identifier (auto-generated if not provided)"
    echo "  --manufacturer-email      Email address (default: contact@example.com)"
    echo "  --manufacturer-website    Website URL (default: https://example.com)"
    echo "  --build-targets           Build targets: mac|ios|both (default: mac)"
    echo "  --output DIR              Output directory (default: current directory)"
    echo "  --help                    Show this help message"
    echo ""
    echo "Examples:"
    echo "  ./create_plugin.sh MySynth --type synth --company Acme"
    echo "  ./create_plugin.sh MyEffect --type effect --build-targets both"
    echo "  ./create_plugin.sh MidiSeq --type midi-producer --company Acme --output ~/Projects"
}

generate_4char_code() {
    local input="$1"
    # Take first 4 alphanumeric chars, pad if needed, capitalize
    local code=$(echo "$input" | tr -cd '[:alnum:]' | cut -c1-4 | tr '[:lower:]' '[:upper:]')
    while [[ ${#code} -lt 4 ]]; do
        code="${code}X"
    done
    echo "$code"
}

generate_bundle_id() {
    local company="$1"
    local project="$2"
    local company_domain=$(echo "$company" | tr '[:upper:]' '[:lower:]' | tr -cd '[:alnum:]')
    local project_name=$(echo "$project" | tr '[:upper:]' '[:lower:]' | tr -cd '[:alnum:]')
    echo "com.${company_domain}.${project_name}"
}

#==============================================================================
# Parse Arguments

if [[ $# -eq 0 ]] || [[ "$1" == "--help" ]]; then
    show_usage
    exit 0
fi

PROJECT_NAME="$1"
shift

# Default values
PLUGIN_TYPE="effect"
COMPANY_NAME="YourCompany"
MANUFACTURER_CODE=""
PLUGIN_CODE=""
BUNDLE_ID=""
MANUFACTURER_EMAIL="contact@example.com"
MANUFACTURER_WEBSITE="https://example.com"
BUILD_TARGETS="mac"
OUTPUT_DIR="."

# Parse options
while [[ $# -gt 0 ]]; do
    case $1 in
        --type)
            PLUGIN_TYPE="$2"
            shift 2
            ;;
        --company)
            COMPANY_NAME="$2"
            shift 2
            ;;
        --manufacturer-code)
            MANUFACTURER_CODE="$2"
            shift 2
            ;;
        --plugin-code)
            PLUGIN_CODE="$2"
            shift 2
            ;;
        --bundle-id)
            BUNDLE_ID="$2"
            shift 2
            ;;
        --manufacturer-email)
            MANUFACTURER_EMAIL="$2"
            shift 2
            ;;
        --manufacturer-website)
            MANUFACTURER_WEBSITE="$2"
            shift 2
            ;;
        --build-targets)
            BUILD_TARGETS="$2"
            shift 2
            ;;
        --output)
            OUTPUT_DIR="$2"
            shift 2
            ;;
        *)
            echo -e "${RED}Unknown option: $1${NC}"
            show_usage
            exit 1
            ;;
    esac
done

#==============================================================================
# Validation

if [[ -z "$PROJECT_NAME" ]]; then
    echo -e "${RED}Error: Project name is required${NC}"
    show_usage
    exit 1
fi

# Validate project name (alphanumeric and underscore only)
if [[ ! "$PROJECT_NAME" =~ ^[a-zA-Z][a-zA-Z0-9_]*$ ]]; then
    echo -e "${RED}Error: Project name must start with a letter and contain only letters, numbers, and underscores${NC}"
    exit 1
fi

# Validate plugin type
case $PLUGIN_TYPE in
    synth|effect|midi-effect|midi-producer)
        ;;
    *)
        echo -e "${RED}Error: Invalid plugin type: $PLUGIN_TYPE${NC}"
        echo "Valid types: synth, effect, midi-effect, midi-producer"
        exit 1
        ;;
esac

# Validate build targets
case $BUILD_TARGETS in
    mac|ios|both)
        ;;
    *)
        echo -e "${RED}Error: Invalid build targets: $BUILD_TARGETS${NC}"
        echo "Valid targets: mac, ios, both"
        exit 1
        ;;
esac

#==============================================================================
# Auto-generate codes if not provided

if [[ -z "$MANUFACTURER_CODE" ]]; then
    MANUFACTURER_CODE=$(generate_4char_code "$COMPANY_NAME")
fi

if [[ -z "$PLUGIN_CODE" ]]; then
    PLUGIN_CODE=$(generate_4char_code "$PROJECT_NAME")
fi

if [[ -z "$BUNDLE_ID" ]]; then
    BUNDLE_ID=$(generate_bundle_id "$COMPANY_NAME" "$PROJECT_NAME")
fi

#==============================================================================
# Determine plugin configuration based on type

case $PLUGIN_TYPE in
    synth)
        IS_SYNTH="TRUE"
        NEEDS_MIDI_INPUT="TRUE"
        NEEDS_MIDI_OUTPUT="FALSE"
        IS_MIDI_EFFECT="FALSE"
        PLUGIN_CATEGORIES="Synth"
        AU_MAIN_TYPE="kAudioUnitType_MusicDevice"
        ;;
    effect)
        IS_SYNTH="FALSE"
        NEEDS_MIDI_INPUT="TRUE"
        NEEDS_MIDI_OUTPUT="FALSE"
        IS_MIDI_EFFECT="FALSE"
        PLUGIN_CATEGORIES="Fx"
        AU_MAIN_TYPE="kAudioUnitType_Effect"
        ;;
    midi-effect)
        IS_SYNTH="FALSE"
        NEEDS_MIDI_INPUT="TRUE"
        NEEDS_MIDI_OUTPUT="TRUE"
        IS_MIDI_EFFECT="TRUE"
        PLUGIN_CATEGORIES="Fx"
        AU_MAIN_TYPE="kAudioUnitType_MIDIProcessor"
        ;;
    midi-producer)
        IS_SYNTH="FALSE"
        NEEDS_MIDI_INPUT="TRUE"
        NEEDS_MIDI_OUTPUT="TRUE"
        IS_MIDI_EFFECT="FALSE"
        PLUGIN_CATEGORIES="Generator"
        AU_MAIN_TYPE="kAudioUnitType_MusicDevice"
        ;;
esac

#==============================================================================
# Display configuration

echo -e "${BLUE}╔════════════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║        JUCE Plugin Generator                       ║${NC}"
echo -e "${BLUE}╚════════════════════════════════════════════════════╝${NC}"
echo ""
echo -e "${GREEN}Configuration:${NC}"
echo "  Project Name:        $PROJECT_NAME"
echo "  Plugin Type:         $PLUGIN_TYPE"
echo "  Company:             $COMPANY_NAME"
echo "  Manufacturer Code:   $MANUFACTURER_CODE"
echo "  Plugin Code:         $PLUGIN_CODE"
echo "  Bundle ID:           $BUNDLE_ID"
echo "  Build Targets:       $BUILD_TARGETS"
echo "  Output Directory:    $OUTPUT_DIR"
echo ""

#==============================================================================
# Copy template

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TEMPLATE_DIR="$SCRIPT_DIR/template"
PROJECT_DIR="$OUTPUT_DIR/$PROJECT_NAME"

if [[ ! -d "$TEMPLATE_DIR" ]]; then
    echo -e "${RED}Error: Template directory not found: $TEMPLATE_DIR${NC}"
    exit 1
fi

if [[ -d "$PROJECT_DIR" ]]; then
    echo -e "${RED}Error: Project directory already exists: $PROJECT_DIR${NC}"
    exit 1
fi

echo -e "${YELLOW}Copying template...${NC}"
cp -r "$TEMPLATE_DIR" "$PROJECT_DIR"

#==============================================================================
# Replace placeholders in all files

echo -e "${YELLOW}Configuring project...${NC}"

find "$PROJECT_DIR" -type f \( \
    -name "*.cpp" -o -name "*.h" -o -name "*.cmake" -o \
    -name "CMakeLists.txt" -o -name "*.sh" -o -name "*.md" -o \
    -name ".cursorrules" -o -name "*.plist" \) \
    -exec sed -i '' \
        -e "s|{{PROJECT_NAME}}|$PROJECT_NAME|g" \
        -e "s|{{COMPANY_NAME}}|$COMPANY_NAME|g" \
        -e "s|{{PRODUCT_NAME}}|$PROJECT_NAME|g" \
        -e "s|{{IS_SYNTH}}|$IS_SYNTH|g" \
        -e "s|{{NEEDS_MIDI_INPUT}}|$NEEDS_MIDI_INPUT|g" \
        -e "s|{{NEEDS_MIDI_OUTPUT}}|$NEEDS_MIDI_OUTPUT|g" \
        -e "s|{{IS_MIDI_EFFECT}}|$IS_MIDI_EFFECT|g" \
        -e "s|{{MANUFACTURER_CODE}}|$MANUFACTURER_CODE|g" \
        -e "s|{{PLUGIN_CODE}}|$PLUGIN_CODE|g" \
        -e "s|{{BUNDLE_ID}}|$BUNDLE_ID|g" \
        -e "s|{{MANUFACTURER_EMAIL}}|$MANUFACTURER_EMAIL|g" \
        -e "s|{{MANUFACTURER_WEBSITE}}|$MANUFACTURER_WEBSITE|g" \
        -e "s|{{PLUGIN_CATEGORIES}}|$PLUGIN_CATEGORIES|g" \
        -e "s|{{AU_MAIN_TYPE}}|$AU_MAIN_TYPE|g" \
        {} +

#==============================================================================
# Make build scripts executable

chmod +x "$PROJECT_DIR/Scripts/"*.sh

#==============================================================================
# Initialize JUCE submodule (if git is available)

cd "$PROJECT_DIR"

if command -v git &> /dev/null; then
    echo -e "${YELLOW}Initializing git repository...${NC}"
    git init
    echo -e "${YELLOW}Adding JUCE submodule...${NC}"
    git submodule add https://github.com/juce-framework/JUCE.git JUCE
    git submodule update --init --recursive
else
    echo -e "${YELLOW}Warning: git not found. JUCE submodule not initialized.${NC}"
    echo "Please run: git submodule add https://github.com/juce-framework/JUCE.git JUCE"
fi

#==============================================================================
# Success message

echo ""
echo -e "${GREEN}╔════════════════════════════════════════════════════╗${NC}"
echo -e "${GREEN}║  ✓ Plugin created successfully!                   ║${NC}"
echo -e "${GREEN}╚════════════════════════════════════════════════════╝${NC}"
echo ""
echo -e "${BLUE}Plugin Details:${NC}"
echo "  Name:       $PROJECT_NAME"
echo "  Type:       $PLUGIN_TYPE"
echo "  Location:   $PROJECT_DIR"
echo ""
echo -e "${BLUE}Next Steps:${NC}"
echo "  1. cd $PROJECT_DIR"
echo "  2. ./Scripts/build.sh                    # Build Mac VST3/Standalone"
if [[ "$BUILD_TARGETS" == "ios" || "$BUILD_TARGETS" == "both" ]]; then
    echo "  3. ./Scripts/build_ios.sh                # Build iOS AUv3/Standalone (experimental)"
fi
echo ""
echo -e "${BLUE}Documentation:${NC}"
echo "  • README.md - Complete usage guide"
echo "  • .cursorrules - Development best practices"
echo ""
echo -e "${GREEN}Happy coding! 🎵${NC}"

