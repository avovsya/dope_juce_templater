#pragma once

#include <JuceHeader.h>

/**
 * CustomLookAndFeel - Custom appearance for plugin UI.
 * 
 * This class provides custom drawing for JUCE components:
 * - Custom button styles
 * - Custom slider appearances
 * - Color schemes
 * - Typography
 * 
 * HOW TO USE THIS TEMPLATE:
 * 1. Customize colors in constructor
 * 2. Override draw methods for custom appearances
 * 3. Set as LookAndFeel in editor: setLookAndFeel(&customLookAndFeel)
 * 4. Test with all UI components
 * 
 * BEST PRACTICES:
 * - Define color scheme in constructor
 * - Keep consistent visual style across all components
 * - Test with both light and dark themes
 * - Consider accessibility (contrast, readability)
 */
class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:
    //==============================================================================
    /**
     * Constructor - sets up custom colors and styles.
     */
    CustomLookAndFeel();
    
    /**
     * Destructor.
     */
    ~CustomLookAndFeel() override = default;
    
    //==============================================================================
    // Custom Drawing Methods - Override these for custom appearances
    
    /**
     * Draws a custom button background.
     */
    void drawButtonBackground(juce::Graphics& g, juce::Button& button, 
                             const juce::Colour& backgroundColour,
                             bool shouldDrawButtonAsHighlighted, 
                             bool shouldDrawButtonAsDown) override;
    
    /**
     * Draws a custom linear slider.
     */
    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                         float sliderPos, float minSliderPos, float maxSliderPos,
                         const juce::Slider::SliderStyle style, juce::Slider& slider) override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CustomLookAndFeel)
};

