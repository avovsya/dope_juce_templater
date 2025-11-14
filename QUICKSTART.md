# JUCE Plugin Template - Quick Start Guide

## 1-Minute Setup

### Create Your Plugin

```bash
cd templater
./create_plugin.sh MyPlugin --type effect --company MyCompany
cd MyPlugin
```

### Build It

```bash
./Scripts/build.sh
```

### Test It

```bash
# Standalone app
open /Applications/MyPlugin.app

# Or in your DAW - already installed to:
# ~/Library/Audio/Plug-Ins/VST3/MyPlugin.vst3
```

## Plugin Types

```bash
# Synthesizer
./create_plugin.sh MySynth --type synth --company MyCompany

# Audio Effect
./create_plugin.sh MyEffect --type effect --company MyCompany

# MIDI Effect
./create_plugin.sh MyMIDI --type midi-effect --company MyCompany

# MIDI Producer (Sequencer/Arp)
./create_plugin.sh MySeq --type midi-producer --company MyCompany
```

## Next Steps

### Add Your First Parameter

**1. Define it (`Source/ParameterManager.h`):**
```cpp
static inline const juce::String MY_PARAM_ID = "myParam";
```

**2. Create it (`Source/ParameterManager.cpp` in `createParameterLayout()`):**
```cpp
parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
    MY_PARAM_ID,
    "My Parameter",
    juce::NormalisableRange<float>(0.0f, 1.0f),
    0.5f
));
```

**3. Add getter (`Source/ParameterManager.h/cpp`):**
```cpp
float getMyParam() const;
```

**4. Use it in audio processing (`Source/PluginProcessor.cpp`):**
```cpp
float value = parameterManager.getMyParam();
```

### Add Your First State

**1. Define it (`Source/StateManager.h`):**
```cpp
namespace StateIDs {
    const juce::Identifier MY_STATE("MyState");
}
```

**2. Add getter/setter (`Source/StateManager.h/cpp`):**
```cpp
void setMyState(float value);
float getMyState() const;
```

**3. Initialize it (`Source/StateManager.cpp` in `initializeState()`):**
```cpp
state.setProperty(StateIDs::MY_STATE, 0.5f, nullptr);
```

**4. Save/load it (`Source/StateManager.cpp` in `loadStateTree()`):**
```cpp
notifyStateChanged(StateIDs::MY_STATE);
```

### Add UI Component

**1. Add to `Source/PluginEditor.h`:**
```cpp
juce::Slider mySlider;
juce::Label myLabel;
```

**2. Initialize in constructor (`Source/PluginEditor.cpp`):**
```cpp
mySlider.setSliderStyle(juce::Slider::LinearHorizontal);
addAndMakeVisible(mySlider);

myLabel.setText("My Control", juce::dontSendNotification);
addAndMakeVisible(myLabel);
```

**3. Layout in `resized()`:**
```cpp
auto bounds = getLocalBounds().reduced(20);
auto controlBounds = bounds.removeFromTop(40);
myLabel.setBounds(controlBounds.removeFromLeft(80));
mySlider.setBounds(controlBounds);
```

**4. Attach to parameter (`Source/ParameterIntegration.cpp`):**
```cpp
parameterManager.attachSlider(editor.mySlider, ParameterManager::MY_PARAM_ID);
```

## Common Tasks

### Rebuild
```bash
./Scripts/build.sh
```

### Release Build
```bash
./Scripts/build.sh --release
```

### Deploy to System
```bash
./Scripts/deploy.sh
```

### iOS Build (Experimental)
```bash
./Scripts/build_ios.sh
# Then open the Xcode project in build/
```

## File Structure

```
MyPlugin/
├── CMakeLists.txt          # Build configuration
├── Scripts/
│   ├── build.sh           # Mac builds
│   ├── build_ios.sh       # iOS builds
│   └── deploy.sh          # Deployment
├── Source/
│   ├── PluginProcessor.*   # Audio processing
│   ├── PluginEditor.*      # UI
│   ├── StateManager.*      # Persisted state
│   ├── ParameterManager.*  # APVTS parameters
│   └── ...                 # Other components
└── JUCE/                   # JUCE framework
```

## Key Concepts

### State Management

**StateManager** = Saved to disk (user settings, patterns)
```cpp
stateManager->setMyValue(0.8f);  // Write
float value = stateManager->getMyValue();  // Read
```

**EditorStateManager** = Runtime only (playhead, indicators)
```cpp
editorStateManager.setPlayheadPosition(0.5f);  // Visual feedback
```

### Parameters (APVTS)

All automatable parameters go through ParameterManager:
```cpp
// Define, create, attach, use
float gain = parameterManager.getGain();
```

### Components

Use listener pattern, not direct access:
```cpp
class MyComponent : public StateManager::Listener {
    void stateChanged(const juce::Identifier& property) override {
        // React to state changes
    }
};
```

## Resources

- **README.md** - Full documentation
- **.cursorrules** - Development best practices
- **Source/** - Example code with comments
- [JUCE Documentation](https://docs.juce.com/)
- [JUCE Forum](https://forum.juce.com/)

## Troubleshooting

**Build fails?**
```bash
# Install dependencies
brew install cmake

# Update JUCE
git submodule update --init --recursive
```

**Plugin not in DAW?**
```bash
# Redeploy
./Scripts/deploy.sh

# Rescan plugins in your DAW
```

**State not saving?**
- Check StateManager usage
- Verify `getStateInformation()`/`setStateInformation()`
- Test with editor closed/reopened

## Tips

1. **Use the template examples** - They show the correct patterns
2. **Read the comments** - Every file has extensive documentation
3. **Follow .cursorrules** - Contains all best practices
4. **Test early and often** - Build after each change
5. **Test without editor** - State must work headless

---

**Ready to build professional audio plugins! 🎵**

