#pragma once

#include <JuceHeader.h>

/**
 * ParameterManager - Centralized APVTS parameter management.
 * 
 * This class manages all plugin parameters using AudioProcessorValueTreeState (APVTS):
 * - Automatic DAW automation
 * - Preset management
 * - Thread-safe parameter access
 * - Consistent parameter definitions
 * 
 * HOW TO USE THIS TEMPLATE:
 * 1. Define parameter IDs as static constants
 * 2. Add parameters in createParameterLayout()
 * 3. Add accessor methods (getters)
 * 4. Use ParameterIntegration for UI attachments
 * 
 * BEST PRACTICES:
 * - All automatable parameters MUST go through APVTS
 * - Use descriptive parameter IDs (e.g., "gain", "mix", "frequency")
 * - Provide sensible defaults and ranges
 * - Add string-from-value functions for proper display
 * - Use appropriate parameter types (Float, Int, Bool, Choice)
 */
class ParameterManager
{
public:
    //==============================================================================
    // Parameter IDs - Define all plugin parameters here
    
    // Example parameters - replace/extend with your own
    static inline const juce::String GAIN_PARAM_ID = "gain";
    static inline const juce::String MIX_PARAM_ID = "mix";
    static inline const juce::String BYPASS_PARAM_ID = "bypass";
    static inline const juce::String MODE_PARAM_ID = "mode";
    
    //==============================================================================
    /**
     * Creates the APVTS parameter layout.
     * Called during AudioProcessor construction.
     * @return Parameter layout for APVTS
     */
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    
    //==============================================================================
    /**
     * Constructs a ParameterManager.
     * @param apvtsRef Reference to the AudioProcessorValueTreeState
     */
    explicit ParameterManager(juce::AudioProcessorValueTreeState& apvtsRef);
    
    /**
     * Destructor - cleans up attachments and listeners.
     */
    ~ParameterManager();
    
    //==============================================================================
    // Parameter Accessor Methods
    
    /**
     * Gets the gain parameter value (example float parameter).
     * @return Gain in dB (-60.0 to 12.0)
     */
    float getGain() const;
    
    /**
     * Gets the mix parameter value (example normalized float).
     * @return Mix value (0.0 to 1.0)
     */
    float getMix() const;
    
    /**
     * Gets the bypass parameter value (example bool parameter).
     * @return True if bypassed
     */
    bool getBypass() const;
    
    /**
     * Gets the mode parameter value (example choice parameter).
     * @return Mode index (0-2)
     */
    int getMode() const;
    
    //==============================================================================
    // Parameter Listener Management
    
    /**
     * Adds a parameter listener (JUCE standard pattern).
     * @param parameterID Parameter ID to listen to
     * @param listener Listener to add
     */
    void addParameterListener(const juce::String& parameterID, 
                             juce::AudioProcessorValueTreeState::Listener* listener);
    
    /**
     * Removes a parameter listener.
     * @param parameterID Parameter ID
     * @param listener Listener to remove
     */
    void removeParameterListener(const juce::String& parameterID, 
                                 juce::AudioProcessorValueTreeState::Listener* listener);
    
    //==============================================================================
    // Parameter Attachment Management (used by ParameterIntegration)
    
    /**
     * Attaches a slider to a parameter.
     * @param slider Slider to attach
     * @param parameterID Parameter ID
     */
    void attachSlider(juce::Slider& slider, const juce::String& parameterID);
    
    /**
     * Attaches a button to a parameter.
     * @param button Button to attach
     * @param parameterID Parameter ID
     */
    void attachButton(juce::Button& button, const juce::String& parameterID);
    
    /**
     * Attaches a combo box to a parameter.
     * @param comboBox ComboBox to attach
     * @param parameterID Parameter ID
     */
    void attachComboBox(juce::ComboBox& comboBox, const juce::String& parameterID);
    
    /**
     * Detaches all parameter attachments.
     * Called during destruction.
     */
    void detachAll();

private:
    //==============================================================================
    // Member Variables
    
    juce::AudioProcessorValueTreeState& apvts;
    
    // Parameter attachments (managed internally)
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAttachments;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboBoxAttachments;
    
    //==============================================================================
    // Helper Methods
    
    float getFloatParameterValue(const juce::String& paramId, float defaultValue) const;
    bool getBoolParameterValue(const juce::String& paramId, bool defaultValue) const;
    int getChoiceParameterValue(const juce::String& paramId, int defaultValue) const;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ParameterManager)
};

