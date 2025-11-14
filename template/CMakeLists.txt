cmake_minimum_required(VERSION 3.21)

# Platform detection and configuration - MUST be before project()
option(BUILD_FOR_IOS "Build for iOS/iPadOS" OFF)

if(BUILD_FOR_IOS)
    # iOS-specific settings
    set(CMAKE_SYSTEM_NAME iOS)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "13.0" CACHE STRING "Minimum iOS version")
    set(CMAKE_OSX_ARCHITECTURES "arm64")
else()
    # macOS deployment settings
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "Minimum macOS version")
endif()

project({{PROJECT_NAME}} VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Additional iOS Xcode attributes
if(BUILD_FOR_IOS)
    set(CMAKE_XCODE_ATTRIBUTE_ONLY_ACTIVE_ARCH "NO")
    set(CMAKE_XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2") # iPhone and iPad
    set(CMAKE_XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "iPhone Developer")
    # Set your Apple Developer Team ID here
    # You can find this in Xcode > Preferences > Accounts, or at https://developer.apple.com/account
    set(CMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "YOUR_TEAM_ID" CACHE STRING "Development Team ID")
    set(CMAKE_XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic")
    
    # iOS-specific compiler flags
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-deprecated-declarations")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wno-deprecated-declarations")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DJUCE_DISABLE_JUCE_VERSION_PRINTING=1")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DJUCE_DISABLE_CAUTIOUS_PARAMETER_ID_CHECKING=1")
else()
    # macOS-specific settings
    if(APPLE)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wno-deprecated-declarations")
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wno-deprecated-declarations")
    endif()
endif()

# Add JUCE as a subdirectory
add_subdirectory(JUCE)

# Platform-specific plugin formats
if(BUILD_FOR_IOS)
    # iOS needs both Standalone (host app) and AUv3 (plugin extension embedded in the host)
    set(PLUGIN_FORMATS AUv3 Standalone)
else()
    set(PLUGIN_FORMATS VST3 Standalone)
endif()

# Create plugin target
juce_add_plugin({{PROJECT_NAME}}
    VERSION 1.0.0
    COMPANY_NAME "{{COMPANY_NAME}}"
    IS_SYNTH {{IS_SYNTH}}
    NEEDS_MIDI_INPUT {{NEEDS_MIDI_INPUT}}
    NEEDS_MIDI_OUTPUT {{NEEDS_MIDI_OUTPUT}}
    IS_MIDI_EFFECT {{IS_MIDI_EFFECT}}
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE {{MANUFACTURER_CODE}}
    PLUGIN_CODE {{PLUGIN_CODE}}
    FORMATS ${PLUGIN_FORMATS}
    PRODUCT_NAME "{{PRODUCT_NAME}}"
    PLUGIN_MANUFACTURER_EMAIL "{{MANUFACTURER_EMAIL}}"
    PLUGIN_MANUFACTURER_WEBSITE "{{MANUFACTURER_WEBSITE}}"
    BUNDLE_IDENTIFIER {{BUNDLE_ID}}
    DISPLAY_NAME "{{PRODUCT_NAME}}"
    VST3_CATEGORIES "{{PLUGIN_CATEGORIES}}"
    AU_MAIN_TYPE "{{AU_MAIN_TYPE}}"
    IPHONE_SCREEN_ORIENTATIONS UIInterfaceOrientationLandscapeLeft UIInterfaceOrientationLandscapeRight UIInterfaceOrientationPortrait UIInterfaceOrientationPortraitUpsideDown
)

# Generate JuceHeader.h
juce_generate_juce_header({{PROJECT_NAME}})

# Add source files
target_sources({{PROJECT_NAME}}
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/StateManager.cpp
        Source/EditorStateManager.cpp
        Source/ParameterManager.cpp
        Source/ParameterIntegration.cpp
        Source/TempoSync.cpp
        Source/LayoutManager.cpp
        Source/LookAndFeel.cpp
        Source/PluginProcessor.h
        Source/PluginEditor.h
        Source/StateManager.h
        Source/EditorStateManager.h
        Source/ParameterManager.h
        Source/ParameterIntegration.h
        Source/TempoSync.h
        Source/LayoutManager.h
        Source/LookAndFeel.h
)

# Add include directories
target_include_directories({{PROJECT_NAME}}
    PRIVATE
        Source
)

# Link JUCE modules
target_link_libraries({{PROJECT_NAME}}
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_dsp
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Compiler definitions
target_compile_definitions({{PROJECT_NAME}}
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISABLE_JUCE_VERSION_PRINTING=1
        JUCE_DISABLE_CAUTIOUS_PARAMETER_ID_CHECKING=1
)

# Set code signing for iOS targets
if(BUILD_FOR_IOS)
    set_target_properties({{PROJECT_NAME}} PROPERTIES
        XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "YOUR_TEAM_ID"
        XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"
        XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "iPhone Developer"
    )
    
    if(TARGET {{PROJECT_NAME}}_Standalone)
        set_target_properties({{PROJECT_NAME}}_Standalone PROPERTIES
            XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "YOUR_TEAM_ID"
            XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"
            XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "iPhone Developer"
        )
    endif()
    
    if(TARGET {{PROJECT_NAME}}_AUv3)
        set_target_properties({{PROJECT_NAME}}_AUv3 PROPERTIES
            XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "YOUR_TEAM_ID"
            XCODE_ATTRIBUTE_CODE_SIGN_STYLE "Automatic"
            XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "iPhone Developer"
        )
    endif()
endif()

