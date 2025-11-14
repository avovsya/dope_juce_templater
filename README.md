# JUCE Plugin Template System

A professional, production-ready template for creating JUCE audio plugins with modern architecture patterns, state management, and build infrastructure.

## Features

✨ **Complete Plugin Architecture**
- StateManager for persisted state (ValueTree-based)
- EditorStateManager for transient UI state
- ParameterManager for APVTS parameters
- LayoutManager for centralized UI layout
- TempoSync for host tempo synchronization

🎨 **Modern UI Framework**
- Component-based design
- Custom LookAndFeel support
- Responsive layout system
- Listener patterns for communication

🔧 **Build System**
- CMake-based build system
- Mac support (VST3 + Standalone)
- iOS support (AUv3 + Standalone) - Experimental
- Automated deployment scripts

📚 **Best Practices**
- Clean state separation (persisted vs transient)
- Thread-safe state management
- Proper editor lifecycle handling
- Headless operation support
- Comprehensive documentation

## Quick Start

### 1. Generate a New Plugin

```bash
cd templater
./create_plugin.sh MySynth --type synth --company Acme
```

### 2. Build

```bash
cd MySynth
./Scripts/build.sh
```

### 3. Test

```bash
# Standalone app
open /Applications/MySynth.app

# Or deploy VST3 to DAW
./Scripts/deploy.sh
```

## Generator Script Usage

### Basic Usage

```bash
./create_plugin.sh <project_name> [options]
```

### Options

| Option | Description | Default |
|--------|-------------|---------|
| `--type` | Plugin type: `synth`, `effect`, `midi-effect`, `midi-producer` | `effect` |
| `--company` | Company name | `YourCompany` |
| `--manufacturer-code` | 4-character manufacturer code | Auto-generated |
| `--plugin-code` | 4-character plugin code | Auto-generated |
| `--bundle-id` | Bundle identifier (e.g., com.acme.mysynth) | Auto-generated |
| `--manufacturer-email` | Email address | `contact@example.com` |
| `--manufacturer-website` | Website URL | `https://example.com` |
| `--build-targets` | Build targets: `mac`, `ios`, `both` | `mac` |
| `--output` | Output directory | Current directory |

### Examples

**Create a Synthesizer:**
```bash
./create_plugin.sh MySynth --type synth --company Acme
```

**Create an Effect with Both Mac and iOS Builds:**
```bash
./create_plugin.sh MyEffect --type effect --build-targets both
```

**Create a MIDI Producer (Sequencer/Arpeggiator):**
```bash
./create_plugin.sh MidiSeq --type midi-producer --company Acme --output ~/Projects
```

**Full Configuration:**
```bash
./create_plugin.sh MyPlugin \
    --type effect \
    --company "Acme Audio" \
    --manufacturer-code ACME \
    --plugin-code MYPG \
    --bundle-id com.acmeaudio.myplugin \
    --manufacturer-email info@acmeaudio.com \
    --manufacturer-website https://acmeaudio.com \
    --build-targets both \
    --output ~/Projects
```

## Plugin Types

### Synth
- Audio output, MIDI input
- For synthesizers, samplers, drum machines
- Example: Soft synth, sampler

### Effect
- Audio input/output, optional MIDI input
- For audio effects that can receive MIDI control
- Example: Delay, reverb, distortion

### MIDI Effect
- MIDI input/output, optional audio passthrough
- For MIDI processing plugins
- Example: MIDI transposer, harmonizer

### MIDI Producer
- MIDI output, optional MIDI input
- For MIDI generators and sequencers
- Example: Arpeggiator, sequencer, MIDI generator

## Template Structure

```
template/
├── CMakeLists.txt                   # Build configuration
├── .cursorrules                     # Development best practices
├── .gitignore                       # Git ignore rules
├── README.md                        # Project documentation
├── Scripts/
│   ├── build.sh                     # Mac build script
│   ├── build_ios.sh                 # iOS build script
│   ├── deploy.sh                    # Deployment script
├── Source/
│   ├── PluginProcessor.h/cpp        # Audio processing
│   ├── PluginEditor.h/cpp           # UI
│   ├── StateManager.h/cpp           # Persisted state
│   ├── EditorStateManager.h/cpp     # Transient state
│   ├── ParameterManager.h/cpp       # APVTS parameters
│   ├── ParameterIntegration.h/cpp   # Parameter-UI binding
│   ├── TempoSync.h/cpp              # Tempo synchronization
│   ├── LayoutManager.h/cpp          # UI layout
│   └── LookAndFeel.h/cpp            # Custom appearance
└── Resources/
    └── Info.plist                   # iOS/Mac bundle info
```

## State Management Guide

### StateManager (Persisted State)

Use for all user-modifiable state that should survive:
- Plugin reload
- Editor close/reopen
- DAW project save/load

**Example:**
```cpp
// Define state ID
namespace StateIDs {
    const juce::Identifier MY_VALUE("MyValue");
}

// Add getter/setter to StateManager
void StateManager::setMyValue(float value);
float StateManager::getMyValue() const;

// Components listen for changes
class MyComponent : public StateManager::Listener {
    void stateChanged(const juce::Identifier& property) override {
        if (property == StateIDs::MY_VALUE) {
            myInternalValue = stateManager->getMyValue();
            repaint();
        }
    }
};
```

### EditorStateManager (Transient State)

Use for temporary UI feedback that should NOT be saved:
- Playhead position
- MIDI indicators
- Current playing notes
- UI sync flags

**Example:**
```cpp
// Update from audio thread
editorStateManager.setPlayheadPosition(0.5f);

// Read from UI for visualization
float pos = editorStateManager.getPlaybackFeedbackState().playheadPosition;
```

## Parameter Management Guide

### Adding APVTS Parameters

1. **Define ID in ParameterManager.h:**
```cpp
static inline const juce::String MY_PARAM_ID = "myParam";
```

2. **Add to createParameterLayout() in ParameterManager.cpp:**
```cpp
parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
    MY_PARAM_ID,
    "My Parameter",
    juce::NormalisableRange<float>(0.0f, 1.0f),
    0.5f  // Default
));
```

3. **Add getter in ParameterManager:**
```cpp
float getMyParam() const {
    return getFloatParameterValue(MY_PARAM_ID, 0.5f);
}
```

4. **Attach to UI in ParameterIntegration:**
```cpp
parameterManager.attachSlider(editor.mySlider, ParameterManager::MY_PARAM_ID);
```

## UI Development Guide

### Adding Components

1. **Create component class:**
```cpp
class MyComponent : public juce::Component {
    void paint(juce::Graphics& g) override;
    void resized() override;
};
```

2. **Add to PluginEditor.h:**
```cpp
MyComponent myComponent;
```

3. **Initialize in PluginEditor constructor:**
```cpp
addAndMakeVisible(myComponent);
```

4. **Add layout in resized():**
```cpp
myComponent.setBounds(bounds.removeFromTop(100));
```

### Layout Management

Use `LayoutManager` for centralized layout calculations:

```cpp
// LayoutManager.cpp
void LayoutManager::layoutMySection() {
    auto bounds = editor.getLocalBounds();
    editor.myComponent.setBounds(bounds.removeFromTop(100));
}
```

## Build System

### Mac Builds

```bash
# Debug build
./Scripts/build.sh

# Release build
./Scripts/build.sh --release
```

**Output:**
- VST3: `build/CheekySamplerVST_Effect_artefacts/Debug/VST3/`
- Standalone: `build/CheekySamplerVST_Effect_artefacts/Debug/Standalone/`

### iOS Builds (Experimental)

```bash
./Scripts/build_ios.sh
```

**Important:**
1. Update Development Team ID in `CMakeLists.txt`:
```cmake
set(CMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "YOUR_TEAM_ID")
```

2. Open generated Xcode project
3. Configure code signing
4. Build for device/simulator

**Output:**
- AUv3: Extension embedded in Standalone app
- Standalone: iOS host app

### Deployment

```bash
./Scripts/deploy.sh
```

Copies:
- VST3 → `~/Library/Audio/Plug-Ins/VST3/`
- Standalone → `/Applications/`

## Best Practices

### State Management
✅ Use StateManager for persisted state  
✅ Use EditorStateManager for transient state  
✅ Implement listener pattern for updates  
✅ Never cache state in components  
❌ Don't mix persisted and transient state  

### Parameters
✅ All automatable params through APVTS  
✅ Centralize in ParameterManager  
✅ Use ParameterIntegration for attachments  
❌ Don't create attachments directly  

### UI
✅ Component-based design  
✅ Use LayoutManager for positioning  
✅ Listener patterns for communication  
❌ Don't access components directly  

### Testing
✅ Test with editor closed  
✅ Test in multiple DAWs  
✅ Test state persistence  
✅ Test headless operation  

## Architecture Highlights

### Clean State Separation
- **StateManager**: Persisted (disk)
- **EditorStateManager**: Transient (runtime)
- Clear boundaries, no mixing

### Thread Safety
- StateManager: Thread-safe (ValueTree locking)
- EditorStateManager: UI thread only
- Proper synchronization patterns

### Editor Lifecycle
- Works without editor (headless)
- State survives editor close/reopen
- Proper cleanup in destructors

### Scalability
- Modular architecture
- Easy to extend
- Clear patterns
- Comprehensive documentation

## Troubleshooting

### Build Issues

**CMake not found:**
```bash
brew install cmake
```

**JUCE submodule empty:**
```bash
cd YourPlugin
git submodule update --init --recursive
```

**Code signing error (iOS):**
- Update Team ID in `CMakeLists.txt`
- Enable automatic signing in Xcode

### Plugin Issues

**Plugin doesn't load in DAW:**
- Run `./Scripts/deploy.sh`
- Rescan plugins in DAW
- Check console for errors

**State not persisting:**
- Verify `getStateInformation()`/`setStateInformation()`
- Ensure state goes through StateManager
- Check `triggerInitialStateNotifications()` is called

## Requirements

- **macOS**: 10.15+ (Catalina or later)
- **iOS**: 13.0+ (for iOS builds)
- **CMake**: 3.21+
- **Xcode**: Latest version
- **JUCE**: Included as submodule

## Credits

Built with:
- [JUCE Framework](https://juce.com/) - Cross-platform audio framework
- Patterns from professional plugin development

## License

Template is provided as-is for creating your own plugins. Generated plugins are yours to license as you see fit.

## Contributing

To improve the template:
1. Test thoroughly
2. Document changes
3. Follow existing patterns
4. Update this README

## Support

- JUCE Documentation: https://docs.juce.com/
- JUCE Forum: https://forum.juce.com/
- Template Issues: See repository

---

**Happy plugin development! 🎵🎹🎚️**

