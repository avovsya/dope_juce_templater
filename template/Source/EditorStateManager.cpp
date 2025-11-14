#include "EditorStateManager.h"
#include "PluginEditor.h"

//==============================================================================
EditorStateManager::EditorStateManager(PluginEditor& e)
    : editor(e)
{
    // Initialize with clean state
    clearPlaybackFeedback();
    clearMidiIndicators();
}

//==============================================================================
// Playback Feedback State Management

void EditorStateManager::setCurrentStep(int step)
{
    playbackFeedback.currentStep = step;
    
    // Trigger UI repaint if needed
    // editor.repaint();
}

void EditorStateManager::setCurrentPlayingNote(int note)
{
    playbackFeedback.currentPlayingNote = note;
    
    // Trigger UI repaint if needed
    // editor.repaint();
}

void EditorStateManager::setPlayheadPosition(float position)
{
    playbackFeedback.playheadPosition = juce::jlimit(0.0f, 1.0f, position);
    
    // Trigger UI repaint if needed
    // editor.repaint();
}

void EditorStateManager::clearPlaybackFeedback()
{
    playbackFeedback.clear();
}

//==============================================================================
// MIDI Indicator State Management

void EditorStateManager::updateMidiIndicator(MidiEventType eventType)
{
    auto currentTime = juce::Time::getMillisecondCounter();
    
    switch (eventType)
    {
        case MidiEventType::NoteOn:
        case MidiEventType::NoteOff:
            midiIndicators.noteActive = true;
            midiIndicators.lastNoteTime = currentTime;
            break;
            
        case MidiEventType::ClockTick:
            midiIndicators.clockActive = true;
            midiIndicators.lastClockTime = currentTime;
            break;
            
        case MidiEventType::Transport:
            midiIndicators.transportActive = true;
            midiIndicators.lastTransportTime = currentTime;
            break;
    }
    
    // Trigger UI repaint to show indicator
    // editor.repaint();
}

void EditorStateManager::clearMidiIndicators()
{
    midiIndicators.clear();
}

void EditorStateManager::clearStaleMidiIndicators(int timeoutMs)
{
    auto currentTime = juce::Time::getMillisecondCounter();
    bool needsRepaint = false;
    
    // Clear note indicator if timed out
    if (midiIndicators.noteActive && 
        (currentTime - midiIndicators.lastNoteTime) > static_cast<juce::uint32>(timeoutMs))
    {
        midiIndicators.noteActive = false;
        needsRepaint = true;
    }
    
    // Clear clock indicator if timed out
    if (midiIndicators.clockActive && 
        (currentTime - midiIndicators.lastClockTime) > static_cast<juce::uint32>(timeoutMs))
    {
        midiIndicators.clockActive = false;
        needsRepaint = true;
    }
    
    // Clear transport indicator if timed out
    if (midiIndicators.transportActive && 
        (currentTime - midiIndicators.lastTransportTime) > static_cast<juce::uint32>(timeoutMs))
    {
        midiIndicators.transportActive = false;
        needsRepaint = true;
    }
    
    // Trigger UI repaint if any indicator changed
    if (needsRepaint)
    {
        // editor.repaint();
    }
}

