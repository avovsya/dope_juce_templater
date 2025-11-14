# {{PRODUCT_NAME}}

A professional JUCE audio plugin built from the JUCE Plugin Template.

## Quick Start

### Build

```bash
# Mac VST3/Standalone
./Scripts/build.sh

# Mac Release build
./Scripts/build.sh --release

# iOS AUv3/Standalone (Experimental)
./Scripts/build_ios.sh
```

### Deploy

```bash
./Scripts/deploy.sh
```

This copies the VST3 to `~/Library/Audio/Plug-Ins/VST3/` and the Standalone app to `/Applications/`.

## Requirements

- **macOS**: 10.15 (Catalina) or later
- **iOS**: 13.0 or later (for iOS builds)
- **CMake**: 3.21 or later
- **Xcode**: Latest version recommended
- **JUCE**: Included as git submodule

### Installing Requirements

```bash
# Install Homebrew (if not installed)
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install CMake
brew install cmake
```

## Project Structure

```
{{PROJECT_NAME}}/
├── CMakeLists.txt          # Build configuration
├── JUCE/                   # JUCE framework (submodule)
├── Scripts/                # Build and deployment scripts
├── Source/                 # Plugin source code
│   ├── PluginProcessor.*   # Audio processing
│   ├── PluginEditor.*      # UI
│   ├── StateManager.*      # Persisted state
│   ├── EditorStateManager.*  # Transient state
│   ├── ParameterManager.*  # APVTS parameters
│   ├── ParameterIntegration.* # Parameter-UI binding
│   ├── TempoSync.*         # Tempo synchronization
│   ├── LayoutManager.*     # UI layout
│   └── LookAndFeel.*       # Custom appearance
└── Resources/              # Assets and configuration
```

## Architecture

This template follows best practices learned from professional JUCE plugin development:

### State Management

**Two-Layer State System:**

1. **StateManager** (Persisted State)
   - Saved to disk with DAW projects
   - Thread-safe ValueTree-based
   - Automatic serialization
   - Example: User settings, patterns, values

2. **EditorStateManager** (Transient State)
   - Runtime UI feedback only
   - Not saved to disk
   - UI thread only
   - Example: Playhead position, MIDI indicators

### Parameter Management

- All automatable parameters through APVTS
- Centralized in `ParameterManager`
- UI attachments via `ParameterIntegration`
- Automatic DAW automation support

### UI Architecture

- Component-based design
- Centralized layout (`LayoutManager`)
- Custom appearance (`LookAndFeel`)
- Listener patterns for communication

## Adding Features

### Add a New APVTS Parameter

1. Define parameter ID in `ParameterManager.h`:
```cpp
static inline const juce::String MY_PARAM_ID = "myParam";
```

2. Add to `createParameterLayout()` in `ParameterManager.cpp`:
```cpp
parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
    MY_PARAM_ID,
    "My Parameter",
    juce::NormalisableRange<float>(0.0f, 1.0f),
    0.5f  // Default
));
```

3. Add getter method in `ParameterManager.h/cpp`:
```cpp
float getMyParam() const;
```

4. Attach to UI in `ParameterIntegration::setupParameterAttachments()`:
```cpp
parameterManager.attachSlider(editor.mySlider, ParameterManager::MY_PARAM_ID);
```

5. Update UI in `ParameterIntegration::updateUIFromParameters()`:
```cpp
float value = parameterManager.getMyParam();
editor.mySlider.setValue(value, juce::dontSendNotification);
```

### Add Persisted State

1. Define identifier in `StateManager.h`:
```cpp
namespace StateIDs {
    const juce::Identifier MY_STATE("MyState");
}
```

2. Add getter/setter in `StateManager.h/cpp`:
```cpp
void setMyState(float value);
float getMyState() const;
```

3. Update `initializeState()` with default:
```cpp
state.setProperty(StateIDs::MY_STATE, 0.5f, nullptr);
```

4. Update serialization in `getStateTree()`/`loadStateTree()`:
```cpp
notifyStateChanged(StateIDs::MY_STATE);
```

5. Add to `triggerInitialStateNotifications()`:
```cpp
notifyStateChanged(StateIDs::MY_STATE);
```

6. Component implements `StateManager::Listener`:
```cpp
void stateChanged(const juce::Identifier& property) override {
    if (property == StateIDs::MY_STATE) {
        myValue = stateManager->getMyState();
        repaint();
    }
}
```

### Add UI Component

1. Create component class:
```cpp
class MyComponent : public juce::Component {
    void paint(juce::Graphics& g) override;
    void resized() override;
};
```

2. Add to `PluginEditor.h`:
```cpp
MyComponent myComponent;
```

3. Initialize in `PluginEditor` constructor:
```cpp
addAndMakeVisible(myComponent);
```

4. Add layout in `PluginEditor::resized()`:
```cpp
myComponent.setBounds(bounds.removeFromTop(100));
```

## Platform-Specific Notes

### macOS

- Builds VST3 and Standalone by default
- VST3 works in all major DAWs (Logic, Ableton, Reaper, etc.)
- Standalone app for testing without DAW

### iOS (Experimental)

- Builds AUv3 and Standalone
- Requires Apple Developer account for device testing
- Update Team ID in `CMakeLists.txt` before building:
  ```cmake
  set(CMAKE_XCODE_ATTRIBUTE_DEVELOPMENT_TEAM "YOUR_TEAM_ID")
  ```
- Test with GarageBand iOS, AUM, Cubasis, etc.

## Testing

### Standalone App

```bash
# After building
open /Applications/{{PRODUCT_NAME}}.app
```

### VST3 in DAW

1. Build and deploy: `./Scripts/build_and_deploy.sh`
2. Open your DAW
3. Scan for new plugins
4. Load "{{PRODUCT_NAME}}"

### Test Checklist

- [ ] Plugin loads in DAW
- [ ] All controls work correctly
- [ ] Parameter automation works
- [ ] State persists after closing/reopening editor
- [ ] State persists after closing/reopening project
- [ ] Works without editor open (headless)
- [ ] No audio glitches or crashes

## Troubleshooting

### Build Errors

**"CMake not found"**
```bash
brew install cmake
```

**"JUCE submodule empty"**
```bash
git submodule update --init --recursive
```

**"Code signing error" (iOS)**
- Update Development Team ID in `CMakeLists.txt`
- Enable automatic signing in Xcode

### Plugin Issues

**"Plugin doesn't appear in DAW"**
- Run `./Scripts/deploy.sh`
- Rescan plugins in DAW
- Check VST3 path: `~/Library/Audio/Plug-Ins/VST3/`

**"State not persisting"**
- Check `getStateInformation()`/`setStateInformation()`
- Ensure all state goes through StateManager
- Test with editor closed/reopened

## Development Tips

### Hot Reload

For faster iteration, use the Standalone app during development. Changes are reflected immediately after rebuild.

### Debugging

1. Build Debug version: `./Scripts/build.sh`
2. Attach Xcode debugger to Standalone app
3. Use JUCE's built-in debug logging

### Performance

- Profile with Instruments (macOS)
- Check CPU usage in DAW
- Optimize audio processing in `processBlock()`

## License

{{LICENSE_INFO}}

## Credits

Built with:
- [JUCE Framework](https://juce.com/)
- JUCE Plugin Template

## Support

For issues or questions, refer to:
- JUCE Documentation: https://docs.juce.com/
- JUCE Forum: https://forum.juce.com/

