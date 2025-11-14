#include "StateManager.h"
#include "PluginProcessor.h"

//==============================================================================
StateManager::StateManager(PluginProcessor& p)
    : processor(p), state(StateIDs::STATE)
{
    initializeState();
}

//==============================================================================
// Example State Property - Single Value

void StateManager::setExampleValue(float value)
{
    // Clamp to valid range
    value = juce::jlimit(0.0f, 1.0f, value);
    
    // Store in ValueTree
    state.setProperty(StateIDs::EXAMPLE_VALUE, value, nullptr);
    
    // Notify listeners
    notifyStateChanged(StateIDs::EXAMPLE_VALUE);
}

float StateManager::getExampleValue() const
{
    // Retrieve from ValueTree with default fallback
    return state.getProperty(StateIDs::EXAMPLE_VALUE, 0.5f);
}

//==============================================================================
// Example State Property - Array

void StateManager::setExampleArrayValue(int index, float value)
{
    if (!isValidArrayIndex(index))
        return;
    
    // Clamp value
    value = juce::jlimit(0.0f, 1.0f, value);
    
    // Get or create array as comma-separated string
    juce::String arrayStr = state.getProperty(StateIDs::EXAMPLE_ARRAY, "").toString();
    juce::StringArray tokens;
    tokens.addTokens(arrayStr, ",", "");
    
    // Ensure we have 16 values
    while (tokens.size() < 16)
        tokens.add("0.5");
    
    // Update the specific index
    tokens.set(index, juce::String(value, 6)); // 6 decimal places
    
    // Store back
    state.setProperty(StateIDs::EXAMPLE_ARRAY, tokens.joinIntoString(","), nullptr);
    
    // Notify listeners
    notifyStateChanged(StateIDs::EXAMPLE_ARRAY);
}

float StateManager::getExampleArrayValue(int index) const
{
    if (!isValidArrayIndex(index))
        return 0.5f;
    
    juce::String arrayStr = state.getProperty(StateIDs::EXAMPLE_ARRAY, "").toString();
    juce::StringArray tokens;
    tokens.addTokens(arrayStr, ",", "");
    
    if (index < tokens.size())
        return juce::jlimit(0.0f, 1.0f, tokens[index].getFloatValue());
    
    return 0.5f; // Default
}

//==============================================================================
// Example State Property - Selection/Choice

void StateManager::setExampleSelection(int selection)
{
    // Clamp to valid range (0-3 for 4 choices)
    selection = juce::jlimit(0, 3, selection);
    
    // Store in ValueTree
    state.setProperty(StateIDs::EXAMPLE_SELECTION, selection, nullptr);
    
    // Notify listeners
    notifyStateChanged(StateIDs::EXAMPLE_SELECTION);
}

int StateManager::getExampleSelection() const
{
    // Retrieve from ValueTree with default fallback
    return state.getProperty(StateIDs::EXAMPLE_SELECTION, 0);
}

//==============================================================================
// Serialization

juce::ValueTree StateManager::getStateTree() const
{
    return state.createCopy();
}

void StateManager::loadStateTree(const juce::ValueTree& tree)
{
    if (!tree.isValid() || tree.getType() != StateIDs::STATE)
        return;
    
    // Copy all properties from the loaded tree
    state = tree.createCopy();
    
    // Notify listeners of all potential changes
    notifyStateChanged(StateIDs::EXAMPLE_VALUE);
    notifyStateChanged(StateIDs::EXAMPLE_ARRAY);
    notifyStateChanged(StateIDs::EXAMPLE_SELECTION);
}

//==============================================================================
// Listener Management

void StateManager::addListener(Listener* listener)
{
    listeners.add(listener);
}

void StateManager::removeListener(Listener* listener)
{
    listeners.remove(listener);
}

void StateManager::triggerInitialStateNotifications()
{
    // Trigger notifications for all persisted state properties
    // Components will receive these and restore themselves from StateManager
    notifyStateChanged(StateIDs::EXAMPLE_VALUE);
    notifyStateChanged(StateIDs::EXAMPLE_ARRAY);
    notifyStateChanged(StateIDs::EXAMPLE_SELECTION);
}

//==============================================================================
// Private Helper Methods

void StateManager::initializeState()
{
    // Initialize example value
    state.setProperty(StateIDs::EXAMPLE_VALUE, 0.5f, nullptr);
    
    // Initialize example array (16 values)
    juce::StringArray array;
    for (int i = 0; i < 16; ++i)
        array.add("0.5");
    state.setProperty(StateIDs::EXAMPLE_ARRAY, array.joinIntoString(","), nullptr);
    
    // Initialize example selection
    state.setProperty(StateIDs::EXAMPLE_SELECTION, 0, nullptr);
}

void StateManager::notifyStateChanged(const juce::Identifier& property)
{
    // Safety check - ensure we have a valid state before notifying
    if (!state.isValid())
        return;
    
    // Use callCheckedExcluding with a dummy bail-out checker to safely handle potential listener issues
    struct DummyBailOutChecker {
        bool shouldBailOut() const { return false; }
    };
    
    // Wrap in try-catch for safety
    try {
        listeners.callCheckedExcluding(nullptr, DummyBailOutChecker{}, [&property](Listener& l) { 
            try {
                l.stateChanged(property); 
            } catch (...) {
                // Silently ignore listener exceptions to prevent crashes
            }
        });
    } catch (...) {
        // Silently ignore listener list exceptions to prevent crashes
    }
}

bool StateManager::isValidArrayIndex(int index) const
{
    return index >= 0 && index < 16;
}

