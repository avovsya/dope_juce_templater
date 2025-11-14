#pragma once

#include <JuceHeader.h>

// Forward declarations
class PluginEditor;

//==============================================================================
/**
 * EditorStateManager - Manages transient UI state (NOT persisted to disk).
 * 
 * This class handles temporary UI feedback and visualization state that
 * should NOT be saved with projects:
 * - Playback indicators (current step, playing note, etc.)
 * - MIDI activity indicators  
 * - UI synchronization flags
 * - Visual feedback state
 * 
 * HOW TO USE THIS TEMPLATE:
 * 1. Add your transient state structures (see examples below)
 * 2. Add getter/setter methods for state access
 * 3. Update from audio thread (via processor callbacks)
 * 4. Components read state for visual feedback
 * 
 * KEY DIFFERENCE FROM StateManager:
 * - StateManager: Persisted state (saved to disk, survives editor close)
 * - EditorStateManager: Transient state (runtime only, resets on editor open)
 * 
 * BEST PRACTICES:
 * - Never persist this state to disk
 * - Use for high-frequency updates (playhead, indicators)
 * - UI thread only - never access from audio thread directly
 * - Reset to clean state when editor opens
 */
class EditorStateManager
{
public:
    //==============================================================================
    // Example: Playback Feedback State
    // Use for visualizing current playback position, active notes, etc.
    
    /**
     * Structure containing playback visualization state.
     */
    struct PlaybackFeedbackState
    {
        int currentStep = -1;              // Current step being played (e.g., 0-15)
        int currentPlayingNote = -1;       // Currently playing MIDI note
        float playheadPosition = 0.0f;     // Playhead position (0.0-1.0)
        
        // Clear all playback indicators
        void clear()
        {
            currentStep = -1;
            currentPlayingNote = -1;
            playheadPosition = 0.0f;
        }
    };
    
    //==============================================================================
    // Example: MIDI Indicator State
    // Use for showing MIDI activity (notes, clock, transport)
    
    /**
     * MIDI event types for indicator visualization.
     */
    enum class MidiEventType
    {
        NoteOn,         // MIDI note received
        NoteOff,        // MIDI note off
        ClockTick,      // MIDI clock tick
        Transport       // Transport start/stop
    };
    
    /**
     * Structure containing MIDI indicator state.
     */
    struct MidiIndicatorState
    {
        bool noteActive = false;
        bool clockActive = false;
        bool transportActive = false;
        juce::uint32 lastNoteTime = 0;
        juce::uint32 lastClockTime = 0;
        juce::uint32 lastTransportTime = 0;
        
        // Clear all indicators
        void clear()
        {
            noteActive = false;
            clockActive = false;
            transportActive = false;
        }
        
        // Get indicator color based on active events
        juce::Colour getIndicatorColor() const
        {
            if (noteActive)
                return juce::Colours::green;
            else if (transportActive)
                return juce::Colours::blue;
            else if (clockActive)
                return juce::Colours::orange;
            else
                return juce::Colour(0xff808080); // Gray when inactive
        }
    };
    
    //==============================================================================
    // Constructor and Destructor
    
    /**
     * Constructs an EditorStateManager for the given editor.
     * @param editor Reference to the PluginEditor
     */
    explicit EditorStateManager(PluginEditor& editor);
    
    /**
     * Destructor.
     */
    ~EditorStateManager() = default;
    
    //==============================================================================
    // Playback Feedback State Management
    
    /**
     * Gets the current playback feedback state.
     * @return Reference to playback feedback state
     */
    const PlaybackFeedbackState& getPlaybackFeedbackState() const { return playbackFeedback; }
    
    /**
     * Sets the current step being played.
     * @param step Current step index (-1 for none)
     */
    void setCurrentStep(int step);
    
    /**
     * Sets the currently playing MIDI note.
     * @param note MIDI note number (-1 for none)
     */
    void setCurrentPlayingNote(int note);
    
    /**
     * Sets the playhead position.
     * @param position Normalized position (0.0-1.0)
     */
    void setPlayheadPosition(float position);
    
    /**
     * Clears all playback feedback.
     */
    void clearPlaybackFeedback();
    
    //==============================================================================
    // MIDI Indicator State Management
    
    /**
     * Gets the current MIDI indicator state.
     * @return Reference to MIDI indicator state
     */
    const MidiIndicatorState& getMidiIndicatorState() const { return midiIndicators; }
    
    /**
     * Updates MIDI indicator for a specific event type.
     * @param eventType The type of MIDI event
     */
    void updateMidiIndicator(MidiEventType eventType);
    
    /**
     * Clears all MIDI indicators.
     */
    void clearMidiIndicators();
    
    /**
     * Clears stale MIDI indicators (older than timeout).
     * Call this from a timer to fade out indicators.
     * @param timeoutMs Timeout in milliseconds
     */
    void clearStaleMidiIndicators(int timeoutMs = 100);

private:
    //==============================================================================
    // Member Variables
    
    PluginEditor& editor;
    
    // State variables
    PlaybackFeedbackState playbackFeedback;
    MidiIndicatorState midiIndicators;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EditorStateManager)
};

