#include "LookAndFeel.h"

//==============================================================================
CustomLookAndFeel::CustomLookAndFeel()
{
    // Set up custom color scheme
    setColour(juce::TextButton::buttonColourId, juce::Colour(0xff404040));
    setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff606060));
    setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    
    setColour(juce::Slider::thumbColourId, juce::Colour(0xff4080ff));
    setColour(juce::Slider::trackColourId, juce::Colour(0xff202020));
    setColour(juce::Slider::backgroundColourId, juce::Colour(0xff303030));
}

//==============================================================================
void CustomLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button, 
                                            const juce::Colour& backgroundColour,
                                            bool shouldDrawButtonAsHighlighted, 
                                            bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat();
    
    // Draw background
    g.setColour(backgroundColour);
    g.fillRoundedRectangle(bounds, 4.0f);
    
    // Draw highlight if needed
    if (shouldDrawButtonAsHighlighted || shouldDrawButtonAsDown)
    {
        g.setColour(backgroundColour.brighter(0.2f));
        g.fillRoundedRectangle(bounds, 4.0f);
    }
    
    // Draw border
    g.setColour(backgroundColour.darker(0.3f));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
}

void CustomLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float minSliderPos, float maxSliderPos,
                                        const juce::Slider::SliderStyle style, juce::Slider& slider)
{
    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat();
    
    // Draw track
    g.setColour(slider.findColour(juce::Slider::trackColourId));
    
    if (style == juce::Slider::LinearVertical)
    {
        auto trackWidth = bounds.getWidth() * 0.4f;
        auto trackX = bounds.getCentreX() - trackWidth / 2.0f;
        g.fillRect(trackX, bounds.getY(), trackWidth, bounds.getHeight());
    }
    else if (style == juce::Slider::LinearHorizontal)
    {
        auto trackHeight = bounds.getHeight() * 0.4f;
        auto trackY = bounds.getCentreY() - trackHeight / 2.0f;
        g.fillRect(bounds.getX(), trackY, bounds.getWidth(), trackHeight);
    }
    
    // Draw thumb
    g.setColour(slider.findColour(juce::Slider::thumbColourId));
    
    if (style == juce::Slider::LinearVertical)
    {
        auto thumbWidth = bounds.getWidth() * 0.8f;
        auto thumbHeight = 8.0f;
        auto thumbX = bounds.getCentreX() - thumbWidth / 2.0f;
        auto thumbY = sliderPos - thumbHeight / 2.0f;
        g.fillRoundedRectangle(thumbX, thumbY, thumbWidth, thumbHeight, 4.0f);
    }
    else if (style == juce::Slider::LinearHorizontal)
    {
        auto thumbWidth = 8.0f;
        auto thumbHeight = bounds.getHeight() * 0.8f;
        auto thumbX = sliderPos - thumbWidth / 2.0f;
        auto thumbY = bounds.getCentreY() - thumbHeight / 2.0f;
        g.fillRoundedRectangle(thumbX, thumbY, thumbWidth, thumbHeight, 4.0f);
    }
}

