#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "ParameterIntegration.h"
#include "EditorStateManager.h"
#include "LayoutManager.h"
#include "LookAndFeel.h"

//==============================================================================
/**
 * PluginEditor - Main UI for the plugin.
 * 
 * This class manages the plugin's user interface:
 * - Component layout via LayoutManager
 * - Parameter integration via ParameterIntegration
 * - Transient UI state via EditorStateManager
 * - Custom appearance via CustomLookAndFeel
 * 
 * HOW TO USE THIS TEMPLATE:
 * 1. Add your UI components as member variables
 * 2. Initialize them in constructor
 * 3. Add to LayoutManager for positioning
 * 4. Connect to parameters via ParameterIntegration
 * 5. Implement StateManager::Listener for state updates
 * 
 * BEST PRACTICES:
 * - Keep editor lightweight (delegates to managers)
 * - All state from StateManager (survives editor close)
 * - Use LayoutManager for all positioning
 * - Timer for visual updates (60fps recommended)
 * - Clean up listeners in destructor
 */
class PluginEditor  : public juce::AudioProcessorEditor,
                       public juce::Timer,
                       public StateManager::Listener
{
public:
    PluginEditor (PluginProcessor&);
    ~PluginEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;
    
    //==============================================================================
    // StateManager::Listener implementation
    void stateChanged(const juce::Identifier& property) override;

    //==============================================================================
    // Public member variables (for LayoutManager and ParameterIntegration access)
    PluginProcessor& audioProcessor;
    
    // Managers
    CustomLookAndFeel customLookAndFeel;
    LayoutManager layoutManager;
    ParameterIntegration parameterIntegration;
    EditorStateManager editorStateManager;
    
    // Example UI components - replace/extend with your own
    juce::Label titleLabel;
    juce::Slider gainSlider;
    juce::Label gainLabel;
    juce::Slider mixSlider;
    juce::Label mixLabel;
    juce::ToggleButton bypassButton;
    juce::ComboBox modeComboBox;
    juce::Label modeLabel;
    juce::Label statusLabel;

private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginEditor)
};

