#pragma once

#include <JuceHeader.h>
#include "ParameterManager.h"

// Forward declarations
class PluginEditor;
class PluginProcessor;

/**
 * ParameterIntegration - Manages APVTS parameter-to-UI attachments.
 * 
 * This class centralizes all parameter attachments and UI synchronization:
 * - Attaches UI controls to APVTS parameters
 * - Handles parameter change callbacks
 * - Updates UI from parameters (for editor restoration)
 * - Manages parameter listener lifecycle
 * 
 * HOW TO USE THIS TEMPLATE:
 * 1. Add UI control attachments in setupParameterAttachments()
 * 2. Add parameter change handlers in onParameterChanged methods
 * 3. Add UI updates in updateUIFromParameters()
 * 4. Call updateUIFromParameters() during editor construction
 * 
 * BEST PRACTICES:
 * - Centralize ALL parameter attachments here
 * - Don't create attachments directly in components
 * - Use updateUIFromParameters() to restore UI on editor open
 * - Handle parameter→UI and UI→parameter flows separately
 */
class ParameterIntegration
{
public:
    //==============================================================================
    /**
     * Constructs a ParameterIntegration.
     * @param editorRef Reference to the PluginEditor
     * @param processorRef Reference to the PluginProcessor
     */
    ParameterIntegration(PluginEditor& editorRef, PluginProcessor& processorRef);
    
    /**
     * Destructor.
     */
    ~ParameterIntegration() = default;
    
    //==============================================================================
    /**
     * Sets up all parameter attachments.
     * Call this during editor construction after UI components are created.
     */
    void setupParameterAttachments();
    
    /**
     * Updates UI from current parameter values.
     * Call this during editor construction to restore UI state.
     */
    void updateUIFromParameters();

private:
    //==============================================================================
    // Parameter Change Callbacks
    
    /**
     * Called when gain parameter changes.
     * @param value New parameter value
     */
    void onGainChanged(float value);
    
    /**
     * Called when mix parameter changes.
     * @param value New parameter value
     */
    void onMixChanged(float value);
    
    /**
     * Called when bypass parameter changes.
     * @param value New parameter value
     */
    void onBypassChanged(float value);
    
    /**
     * Called when mode parameter changes.
     * @param value New parameter value (index)
     */
    void onModeChanged(float value);
    
    //==============================================================================
    // Helper Methods
    
    /**
     * Gets the ParameterManager from processor.
     * @return Reference to ParameterManager
     */
    ParameterManager& getParameterManager() const;
    
    //==============================================================================
    // Member Variables
    
    PluginEditor& editor;
    PluginProcessor& processor;
    ParameterManager& parameterManager;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ParameterIntegration)
};

