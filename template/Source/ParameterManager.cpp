#include "ParameterManager.h"

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout ParameterManager::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> parameters;
    
    // Example: Gain parameter (float, dB range)
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
        GAIN_PARAM_ID,
        "Gain",
        juce::NormalisableRange<float>(-60.0f, 12.0f, 0.1f, 2.0f), // Skewed towards 0dB
        0.0f,  // Default
        juce::AudioParameterFloatAttributes()
            .withLabel("dB")
            .withStringFromValueFunction([](float value, int) { 
                return juce::String(value, 1) + " dB"; 
            })
    ));
    
    // Example: Mix parameter (float, 0-1 normalized)
    parameters.push_back(std::make_unique<juce::AudioParameterFloat>(
        MIX_PARAM_ID,
        "Mix",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f, 1.0f), // Linear
        0.5f,  // Default to 50%
        juce::AudioParameterFloatAttributes()
            .withLabel("%")
            .withStringFromValueFunction([](float value, int) { 
                return juce::String(static_cast<int>(value * 100)) + "%"; 
            })
    ));
    
    // Example: Bypass parameter (bool)
    parameters.push_back(std::make_unique<juce::AudioParameterBool>(
        BYPASS_PARAM_ID,
        "Bypass",
        false,  // Default to not bypassed
        juce::AudioParameterBoolAttributes()
            .withLabel("enabled")
            .withStringFromValueFunction([](bool value, int) { 
                return value ? "Bypassed" : "Active"; 
            })
    ));
    
    // Example: Mode parameter (choice)
    parameters.push_back(std::make_unique<juce::AudioParameterChoice>(
        MODE_PARAM_ID,
        "Mode",
        juce::StringArray{"Mode A", "Mode B", "Mode C"},
        0,  // Default to Mode A (index 0)
        juce::AudioParameterChoiceAttributes()
            .withLabel("mode")
    ));
    
    return { parameters.begin(), parameters.end() };
}

//==============================================================================
ParameterManager::ParameterManager(juce::AudioProcessorValueTreeState& apvtsRef)
    : apvts(apvtsRef)
{
}

ParameterManager::~ParameterManager()
{
    detachAll();
}

//==============================================================================
// Parameter Accessor Methods

float ParameterManager::getGain() const
{
    return getFloatParameterValue(GAIN_PARAM_ID, 0.0f);
}

float ParameterManager::getMix() const
{
    return getFloatParameterValue(MIX_PARAM_ID, 0.5f);
}

bool ParameterManager::getBypass() const
{
    return getBoolParameterValue(BYPASS_PARAM_ID, false);
}

int ParameterManager::getMode() const
{
    return getChoiceParameterValue(MODE_PARAM_ID, 0);
}

//==============================================================================
// Parameter Listener Management

void ParameterManager::addParameterListener(const juce::String& parameterID, 
                                           juce::AudioProcessorValueTreeState::Listener* listener)
{
    apvts.addParameterListener(parameterID, listener);
}

void ParameterManager::removeParameterListener(const juce::String& parameterID, 
                                               juce::AudioProcessorValueTreeState::Listener* listener)
{
    apvts.removeParameterListener(parameterID, listener);
}

//==============================================================================
// Parameter Attachment Management

void ParameterManager::attachSlider(juce::Slider& slider, const juce::String& parameterID)
{
    auto attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, parameterID, slider);
    sliderAttachments.push_back(std::move(attachment));
}

void ParameterManager::attachButton(juce::Button& button, const juce::String& parameterID)
{
    auto attachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        apvts, parameterID, button);
    buttonAttachments.push_back(std::move(attachment));
}

void ParameterManager::attachComboBox(juce::ComboBox& comboBox, const juce::String& parameterID)
{
    auto attachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        apvts, parameterID, comboBox);
    comboBoxAttachments.push_back(std::move(attachment));
}

void ParameterManager::detachAll()
{
    // Clear all attachments (they will be automatically destroyed)
    sliderAttachments.clear();
    buttonAttachments.clear();
    comboBoxAttachments.clear();
}

//==============================================================================
// Helper Methods

float ParameterManager::getFloatParameterValue(const juce::String& paramId, float defaultValue) const
{
    auto floatParam = dynamic_cast<juce::AudioParameterFloat*>(apvts.getParameter(paramId));
    return floatParam ? floatParam->get() : defaultValue;
}

bool ParameterManager::getBoolParameterValue(const juce::String& paramId, bool defaultValue) const
{
    auto boolParam = dynamic_cast<juce::AudioParameterBool*>(apvts.getParameter(paramId));
    return boolParam ? boolParam->get() : defaultValue;
}

int ParameterManager::getChoiceParameterValue(const juce::String& paramId, int defaultValue) const
{
    auto choiceParam = dynamic_cast<juce::AudioParameterChoice*>(apvts.getParameter(paramId));
    return choiceParam ? choiceParam->getIndex() : defaultValue;
}

