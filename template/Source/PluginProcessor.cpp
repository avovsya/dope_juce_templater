#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
PluginProcessor::PluginProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#else
    :
#endif
      valueTreeState(*this, nullptr, "Parameters", ParameterManager::createParameterLayout()),
      parameterManager(valueTreeState)
{
    // Initialize StateManager
    stateManager = std::make_unique<StateManager>(*this);
    
    // Add this processor as APVTS parameter listener
    valueTreeState.addParameterListener(ParameterManager::GAIN_PARAM_ID, this);
    valueTreeState.addParameterListener(ParameterManager::MIX_PARAM_ID, this);
    valueTreeState.addParameterListener(ParameterManager::BYPASS_PARAM_ID, this);
    valueTreeState.addParameterListener(ParameterManager::MODE_PARAM_ID, this);
    
    // Add this processor as StateManager listener
    stateManager->addListener(this);
}

PluginProcessor::~PluginProcessor()
{
    // Remove parameter listeners
    valueTreeState.removeParameterListener(ParameterManager::GAIN_PARAM_ID, this);
    valueTreeState.removeParameterListener(ParameterManager::MIX_PARAM_ID, this);
    valueTreeState.removeParameterListener(ParameterManager::BYPASS_PARAM_ID, this);
    valueTreeState.removeParameterListener(ParameterManager::MODE_PARAM_ID, this);
    
    // Remove state listener
    stateManager->removeListener(this);
}

//==============================================================================
const juce::String PluginProcessor::getName() const
{
    return JucePlugin_Name;
}

bool PluginProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool PluginProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool PluginProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double PluginProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int PluginProcessor::getNumPrograms()
{
    return 1;
}

int PluginProcessor::getCurrentProgram()
{
    return 0;
}

void PluginProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused(index);
}

const juce::String PluginProcessor::getProgramName (int index)
{
    juce::ignoreUnused(index);
    return {};
}

void PluginProcessor::changeProgramName (int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

//==============================================================================
void PluginProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlock;
    
    // Initialize audio processing here
    // Example: Reset filters, clear buffers, etc.
}

void PluginProcessor::releaseResources()
{
    // Release audio resources here
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool PluginProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // Support stereo only for this template
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
   #endif

    return true;
  #endif
}
#endif

void PluginProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // Clear any output channels that don't have input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // Update tempo sync
    tempoSync.update(getPlayHead(), buffer.getNumSamples(), currentSampleRate);
    
    // Get current parameters
    float gain = parameterManager.getGain();
    float mix = parameterManager.getMix();
    bool bypass = parameterManager.getBypass();
    
    // Process MIDI if needed
    for (const auto metadata : midiMessages)
    {
        auto message = metadata.getMessage();
        // Handle MIDI messages here
        juce::ignoreUnused(message);
    }
    
    // Audio processing example - apply gain
    if (!bypass)
    {
        float gainLinear = juce::Decibels::decibelsToGain(gain);
        
        for (int channel = 0; channel < totalNumInputChannels; ++channel)
        {
            auto* channelData = buffer.getWritePointer(channel);
            
            for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
            {
                // Example: Apply gain
                channelData[sample] *= gainLinear;
            }
        }
    }
    
    // Reset tempo sync flags after processing
    tempoSync.resetFlags();
}

//==============================================================================
bool PluginProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return new PluginEditor (*this);
}

//==============================================================================
void PluginProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // Save APVTS state (parameters)
    auto apvtsState = valueTreeState.copyState();
    
    // Save StateManager state (persisted state)
    auto stateTree = stateManager->getStateTree();
    
    // Combine both into a root tree
    juce::ValueTree rootTree("PluginState");
    rootTree.appendChild(apvtsState, nullptr);
    rootTree.appendChild(stateTree, nullptr);
    
    // Serialize to MemoryBlock
    std::unique_ptr<juce::XmlElement> xml(rootTree.createXml());
    copyXmlToBinary(*xml, destData);
}

void PluginProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // Deserialize from MemoryBlock
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    
    if (xml != nullptr)
    {
        auto rootTree = juce::ValueTree::fromXml(*xml);
        
        if (rootTree.isValid())
        {
            // Restore APVTS state (parameters)
            auto apvtsState = rootTree.getChildWithName("Parameters");
            if (apvtsState.isValid())
                valueTreeState.replaceState(apvtsState);
            
            // Restore StateManager state (persisted state)
            auto stateTree = rootTree.getChildWithName(StateIDs::STATE);
            if (stateTree.isValid())
                stateManager->loadStateTree(stateTree);
        }
    }
}

//==============================================================================
// AudioProcessorValueTreeState::Listener implementation

void PluginProcessor::parameterChanged(const juce::String& parameterID, float newValue)
{
    // Handle parameter changes that affect audio processing
    // This is called from both UI changes and DAW automation
    
    if (parameterID == ParameterManager::GAIN_PARAM_ID)
    {
        // Handle gain change
        juce::ignoreUnused(newValue);
    }
    else if (parameterID == ParameterManager::MIX_PARAM_ID)
    {
        // Handle mix change
        juce::ignoreUnused(newValue);
    }
    else if (parameterID == ParameterManager::BYPASS_PARAM_ID)
    {
        // Handle bypass change
        juce::ignoreUnused(newValue);
    }
    else if (parameterID == ParameterManager::MODE_PARAM_ID)
    {
        // Handle mode change
        juce::ignoreUnused(newValue);
    }
}

// StateManager::Listener implementation

void PluginProcessor::stateChanged(const juce::Identifier& property)
{
    // Handle state changes that affect audio processing
    // This is called when StateManager state changes
    
    if (property == StateIDs::EXAMPLE_VALUE)
    {
        // Handle example value change
        // float value = stateManager->getExampleValue();
    }
    else if (property == StateIDs::EXAMPLE_ARRAY)
    {
        // Handle example array change
        // Update any audio processing that depends on this array
    }
    else if (property == StateIDs::EXAMPLE_SELECTION)
    {
        // Handle example selection change
        // int selection = stateManager->getExampleSelection();
    }
}

//==============================================================================
// This creates new instances of the plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}

