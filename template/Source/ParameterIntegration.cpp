#include "ParameterIntegration.h"
#include "PluginEditor.h"
#include "PluginProcessor.h"

//==============================================================================
ParameterIntegration::ParameterIntegration(PluginEditor& editorRef, 
                                         PluginProcessor& processorRef)
    : editor(editorRef), processor(processorRef), parameterManager(getParameterManager())
{
}

//==============================================================================
void ParameterIntegration::setupParameterAttachments()
{
    // Example: Attach UI controls to parameters
    // These create automatic two-way bindings between UI and APVTS
    
    // Attach gain slider (example - requires gainSlider in editor)
    // parameterManager.attachSlider(editor.gainSlider, ParameterManager::GAIN_PARAM_ID);
    
    // Attach mix slider (example - requires mixSlider in editor)
    // parameterManager.attachSlider(editor.mixSlider, ParameterManager::MIX_PARAM_ID);
    
    // Attach bypass button (example - requires bypassButton in editor)
    // parameterManager.attachButton(editor.bypassButton, ParameterManager::BYPASS_PARAM_ID);
    
    // Attach mode combo box (example - requires modeComboBox in editor)
    // parameterManager.attachComboBox(editor.modeComboBox, ParameterManager::MODE_PARAM_ID);
    
    // Set up parameter listeners with callbacks (for custom UI updates)
    // Uncomment and customize as needed:
    
    // parameterManager.addParameterListener(ParameterManager::GAIN_PARAM_ID,
    //     [this](float value) { onGainChanged(value); });
    
    // parameterManager.addParameterListener(ParameterManager::MIX_PARAM_ID,
    //     [this](float value) { onMixChanged(value); });
    
    // parameterManager.addParameterListener(ParameterManager::BYPASS_PARAM_ID,
    //     [this](float value) { onBypassChanged(value); });
    
    // parameterManager.addParameterListener(ParameterManager::MODE_PARAM_ID,
    //     [this](float value) { onModeChanged(value); });
}

void ParameterIntegration::updateUIFromParameters()
{
    // Update UI controls from current parameter values
    // Called during editor construction to restore UI state
    
    // Example: Update gain slider
    // float gain = parameterManager.getGain();
    // editor.gainSlider.setValue(gain, juce::dontSendNotification);
    
    // Example: Update mix slider
    // float mix = parameterManager.getMix();
    // editor.mixSlider.setValue(mix, juce::dontSendNotification);
    
    // Example: Update bypass button
    // bool bypass = parameterManager.getBypass();
    // editor.bypassButton.setToggleState(bypass, juce::dontSendNotification);
    
    // Example: Update mode combo box
    // int mode = parameterManager.getMode();
    // editor.modeComboBox.setSelectedItemIndex(mode, juce::dontSendNotification);
}

//==============================================================================
// Parameter Change Callbacks

void ParameterIntegration::onGainChanged(float value)
{
    // Handle gain parameter change
    // Update custom UI elements that aren't directly attached
    
    // Example: Update a custom display label
    // editor.gainLabel.setText(juce::String(value, 1) + " dB", juce::dontSendNotification);
}

void ParameterIntegration::onMixChanged(float value)
{
    // Handle mix parameter change
    // Update custom UI elements that aren't directly attached
    
    // Example: Update a percentage display
    // editor.mixLabel.setText(juce::String(static_cast<int>(value * 100)) + "%", juce::dontSendNotification);
}

void ParameterIntegration::onBypassChanged(float value)
{
    // Handle bypass parameter change
    // Update custom UI elements or visual state
    
    // Example: Change UI appearance when bypassed
    // bool bypassed = value > 0.5f;
    // editor.setAlpha(bypassed ? 0.5f : 1.0f);
}

void ParameterIntegration::onModeChanged(float value)
{
    // Handle mode parameter change
    // Update custom UI elements or switch between UI layouts
    
    // Example: Show/hide different UI sections based on mode
    // int mode = static_cast<int>(value);
    // editor.modeASection.setVisible(mode == 0);
    // editor.modeBSection.setVisible(mode == 1);
    // editor.modeCSection.setVisible(mode == 2);
}

//==============================================================================
ParameterManager& ParameterIntegration::getParameterManager() const
{
    return processor.getParameterManager();
}

