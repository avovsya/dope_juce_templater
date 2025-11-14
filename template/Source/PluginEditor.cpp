#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
PluginEditor::PluginEditor (PluginProcessor& p)
    : AudioProcessorEditor (&p), 
      audioProcessor (p),
      layoutManager(*this),
      parameterIntegration(*this, p),
      editorStateManager(*this)
{
    // Set custom look and feel
    setLookAndFeel(&customLookAndFeel);
    
    // Initialize title label
    titleLabel.setText("{{PRODUCT_NAME}}", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    titleLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(titleLabel);
    
    // Initialize gain slider
    gainSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    addAndMakeVisible(gainSlider);
    
    gainLabel.setText("Gain", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(gainLabel);
    
    // Initialize mix slider
    mixSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 60, 20);
    addAndMakeVisible(mixSlider);
    
    mixLabel.setText("Mix", juce::dontSendNotification);
    mixLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(mixLabel);
    
    // Initialize bypass button
    bypassButton.setButtonText("Bypass");
    addAndMakeVisible(bypassButton);
    
    // Initialize mode combo box
    modeComboBox.addItem("Mode A", 1);
    modeComboBox.addItem("Mode B", 2);
    modeComboBox.addItem("Mode C", 3);
    addAndMakeVisible(modeComboBox);
    
    modeLabel.setText("Mode", juce::dontSendNotification);
    modeLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(modeLabel);
    
    // Initialize status label
    statusLabel.setText("Ready", juce::dontSendNotification);
    statusLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(statusLabel);
    
    // Setup parameter attachments
    parameterIntegration.setupParameterAttachments();
    
    // Restore UI from parameters
    parameterIntegration.updateUIFromParameters();
    
    // Add as StateManager listener
    audioProcessor.getStateManager().addListener(this);
    
    // Trigger initial state notifications to restore persisted state
    audioProcessor.getStateManager().triggerInitialStateNotifications();
    
    // Start timer for visual updates (60 fps)
    startTimerHz(60);
    
    // Set editor size
    setSize (600, 400);
}

PluginEditor::~PluginEditor()
{
    // Stop timer
    stopTimer();
    
    // Remove listeners
    audioProcessor.getStateManager().removeListener(this);
    
    // Restore default look and feel
    setLookAndFeel(nullptr);
}

//==============================================================================
void PluginEditor::paint (juce::Graphics& g)
{
    // Fill background
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
    
    // Example: Draw MIDI indicator
    auto midiIndicatorBounds = juce::Rectangle<int>(getWidth() - 30, 10, 20, 20);
    g.setColour(editorStateManager.getMidiIndicatorState().getIndicatorColor());
    g.fillEllipse(midiIndicatorBounds.toFloat());
    
    // Example: Draw playback position indicator
    const auto& playbackState = editorStateManager.getPlaybackFeedbackState();
    if (playbackState.playheadPosition > 0.0f)
    {
        int xPos = static_cast<int>(playbackState.playheadPosition * getWidth());
        g.setColour(juce::Colours::white.withAlpha(0.5f));
        g.drawLine(static_cast<float>(xPos), 0.0f, 
                   static_cast<float>(xPos), static_cast<float>(getHeight()), 2.0f);
    }
}

void PluginEditor::resized()
{
    // Delegate all layout to LayoutManager
    auto bounds = getLocalBounds();
    
    // Simple example layout (replace with LayoutManager)
    auto headerBounds = bounds.removeFromTop(60);
    titleLabel.setBounds(headerBounds.reduced(10));
    
    auto contentBounds = bounds.reduced(20);
    
    // Gain control
    auto gainBounds = contentBounds.removeFromTop(40);
    gainLabel.setBounds(gainBounds.removeFromLeft(80));
    gainSlider.setBounds(gainBounds);
    
    contentBounds.removeFromTop(10); // Spacing
    
    // Mix control
    auto mixBounds = contentBounds.removeFromTop(40);
    mixLabel.setBounds(mixBounds.removeFromLeft(80));
    mixSlider.setBounds(mixBounds);
    
    contentBounds.removeFromTop(10); // Spacing
    
    // Mode control
    auto modeBounds = contentBounds.removeFromTop(40);
    modeLabel.setBounds(modeBounds.removeFromLeft(80));
    modeComboBox.setBounds(modeBounds.removeFromLeft(200));
    
    contentBounds.removeFromTop(10); // Spacing
    
    // Bypass button
    bypassButton.setBounds(contentBounds.removeFromTop(40).removeFromLeft(120));
    
    // Status label at bottom
    auto footerBounds = bounds.removeFromBottom(30);
    statusLabel.setBounds(footerBounds.reduced(10));
}

void PluginEditor::timerCallback()
{
    // Update visual feedback
    
    // Example: Clear stale MIDI indicators
    editorStateManager.clearStaleMidiIndicators(100);
    
    // Example: Update status label with tempo info
    auto& tempoSync = audioProcessor.getTempoSync();
    if (tempoSync.isPlaying())
    {
        statusLabel.setText(
            juce::String("Playing - ") + 
            juce::String(tempoSync.getCurrentTempo(), 1) + " BPM - Bar " + 
            juce::String(tempoSync.getCurrentBar()),
            juce::dontSendNotification);
    }
    else
    {
        statusLabel.setText("Stopped", juce::dontSendNotification);
    }
    
    // Trigger repaint if needed
    repaint();
}

//==============================================================================
// StateManager::Listener implementation

void PluginEditor::stateChanged(const juce::Identifier& property)
{
    // Handle state changes from StateManager
    // This is called when persisted state changes
    
    if (property == StateIDs::EXAMPLE_VALUE)
    {
        // Handle example value change
        // Update UI components that display this value
        // float value = audioProcessor.getStateManager().getExampleValue();
    }
    else if (property == StateIDs::EXAMPLE_ARRAY)
    {
        // Handle example array change
        // Update UI components that display this array
    }
    else if (property == StateIDs::EXAMPLE_SELECTION)
    {
        // Handle example selection change
        // int selection = audioProcessor.getStateManager().getExampleSelection();
    }
}

