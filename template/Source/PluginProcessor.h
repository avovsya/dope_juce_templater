#pragma once

#include <JuceHeader.h>
#include "ParameterManager.h"
#include "StateManager.h"
#include "TempoSync.h"

//==============================================================================
/**
 * PluginProcessor - Main audio processor for the plugin.
 * 
 * This class handles all audio processing and state management:
 * - Audio processing (processBlock)
 * - APVTS parameter management
 * - StateManager for persisted state
 * - Tempo synchronization
 * - DAW integration (save/load state)
 * 
 * HOW TO USE THIS TEMPLATE:
 * 1. Implement your audio processing in processBlock()
 * 2. Add parameters via ParameterManager
 * 3. Add persisted state via StateManager
 * 4. Handle MIDI if needed
 * 5. Test with/without editor open
 * 
 * BEST PRACTICES:
 * - Never assume editor exists (works headless)
 * - All state accessible from processor
 * - Thread-safe state access
 * - Validate sample rate and buffer size
 */
class PluginProcessor  : public juce::AudioProcessor,
                          public juce::AudioProcessorValueTreeState::Listener,
                          public StateManager::Listener
{
public:
    //==============================================================================
    PluginProcessor();
    ~PluginProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    //==============================================================================
    // Public API for editor and components
    
    /**
     * Gets the APVTS.
     * @return Reference to AudioProcessorValueTreeState
     */
    juce::AudioProcessorValueTreeState& getValueTreeState() { return valueTreeState; }
    
    /**
     * Gets the ParameterManager.
     * @return Reference to ParameterManager
     */
    ParameterManager& getParameterManager() { return parameterManager; }
    
    /**
     * Gets the StateManager.
     * @return Reference to StateManager
     */
    StateManager& getStateManager() { return *stateManager; }
    
    /**
     * Gets the TempoSync.
     * @return Reference to TempoSync
     */
    TempoSync& getTempoSync() { return tempoSync; }
    
    //==============================================================================
    // AudioProcessorValueTreeState::Listener implementation
    void parameterChanged(const juce::String& parameterID, float newValue) override;
    
    // StateManager::Listener implementation
    void stateChanged(const juce::Identifier& property) override;

private:
    //==============================================================================
    // State Management
    
    juce::AudioProcessorValueTreeState valueTreeState;
    ParameterManager parameterManager;
    std::unique_ptr<StateManager> stateManager;
    
    // Tempo Synchronization
    TempoSync tempoSync;
    
    // Audio Processing State
    double currentSampleRate = 44100.0;
    int currentBlockSize = 512;
    
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginProcessor)
};

