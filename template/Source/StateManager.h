#pragma once

#include <JuceHeader.h>

// Forward declaration
class PluginProcessor;

//==============================================================================
/**
 * StateManager - Centralized thread-safe state management using ValueTree.
 * 
 * This class demonstrates the pattern for managing persisted plugin state:
 * - Thread-safe state access (ValueTree has internal locking)
 * - Automatic serialization/deserialization with DAW projects
 * - Listener notifications for state changes
 * - Clear separation between persisted and transient state
 * 
 * HOW TO USE THIS TEMPLATE:
 * 1. Add your state property identifiers to StateIDs namespace
 * 2. Add getter/setter methods following the example patterns below
 * 3. Update initializeState() with default values
 * 4. Update serialization in getStateTree()/loadStateTree()
 * 5. Add notification call in triggerInitialStateNotifications()
 * 6. Components implement StateManager::Listener to receive updates
 * 
 * BEST PRACTICES:
 * - Store ALL user-modifiable state here (survives editor close/reopen)
 * - Don't cache state in components - read from StateManager
 * - Use listener pattern for automatic UI synchronization
 * - Validate and clamp values in setters
 * - Use sample-rate independent storage (e.g., beats not samples)
 */

namespace StateIDs
{
    // Root state identifier
    const juce::Identifier STATE("PluginState");
    
    // Example state properties - replace/extend these with your own
    const juce::Identifier EXAMPLE_VALUE("ExampleValue");           // Single value example
    const juce::Identifier EXAMPLE_ARRAY("ExampleArray");           // Array example (stored as comma-separated string)
    const juce::Identifier EXAMPLE_SELECTION("ExampleSelection");   // Choice/selection example
}

class StateManager
{
public:
    //==============================================================================
    /**
     * Constructs a StateManager for the given processor.
     * @param processor Reference to the audio processor
     */
    explicit StateManager(PluginProcessor& processor);
    
    /**
     * Destructor.
     */
    ~StateManager() = default;
    
    //==============================================================================
    // Example State Property - Single Value
    // Pattern: float value with range validation
    
    /**
     * Sets an example float value.
     * @param value Float value (0.0 - 1.0)
     */
    void setExampleValue(float value);
    
    /**
     * Gets the example float value.
     * @return Float value (0.0 - 1.0)
     */
    float getExampleValue() const;
    
    //==============================================================================
    // Example State Property - Array
    // Pattern: Array of values stored as comma-separated string
    
    /**
     * Sets a value in the example array.
     * @param index Array index (0-15)
     * @param value Value to set
     */
    void setExampleArrayValue(int index, float value);
    
    /**
     * Gets a value from the example array.
     * @param index Array index (0-15)
     * @return Value at index
     */
    float getExampleArrayValue(int index) const;
    
    //==============================================================================
    // Example State Property - Selection/Choice
    // Pattern: Integer choice with validation
    
    /**
     * Sets the example selection.
     * @param selection Selection index (0-3)
     */
    void setExampleSelection(int selection);
    
    /**
     * Gets the example selection.
     * @return Selection index (0-3)
     */
    int getExampleSelection() const;
    
    //==============================================================================
    // Serialization - Used by PluginProcessor for DAW project save/load
    
    /**
     * Gets the complete state as a ValueTree for serialization.
     * @return ValueTree containing all state
     */
    juce::ValueTree getStateTree() const;
    
    /**
     * Loads state from a ValueTree (e.g., when opening DAW project).
     * @param tree ValueTree containing saved state
     */
    void loadStateTree(const juce::ValueTree& tree);
    
    //==============================================================================
    // Listener Pattern - Components implement this to receive state updates
    
    /**
     * Listener interface for state change notifications.
     */
    class Listener
    {
    public:
        virtual ~Listener() = default;
        
        /**
         * Called when a state property changes.
         * @param property The identifier of the changed property
         */
        virtual void stateChanged(const juce::Identifier& property) = 0;
    };
    
    /**
     * Adds a state change listener.
     * @param listener The listener to add
     */
    void addListener(Listener* listener);
    
    /**
     * Removes a state change listener.
     * @param listener The listener to remove
     */
    void removeListener(Listener* listener);
    
    /**
     * Triggers initial state notifications for all persisted state.
     * Called during editor construction to restore component state via listeners.
     * Components will receive stateChanged() callbacks and restore themselves from StateManager.
     */
    void triggerInitialStateNotifications();

private:
    //==============================================================================
    // Member Variables
    
    PluginProcessor& processor;
    juce::ValueTree state;
    juce::ListenerList<Listener> listeners;
    
    //==============================================================================
    // Helper Methods
    
    /**
     * Initializes the state tree with default values.
     */
    void initializeState();
    
    /**
     * Notifies all listeners of a state change.
     * @param property The identifier of the changed property
     */
    void notifyStateChanged(const juce::Identifier& property);
    
    /**
     * Validates array index is within valid range.
     * @param index Index to validate
     * @return True if valid
     */
    bool isValidArrayIndex(int index) const;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StateManager)
};

