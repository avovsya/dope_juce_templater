#pragma once

#include <JuceHeader.h>

// Forward declarations
class PluginEditor;

/**
 * LayoutManager - Centralizes UI layout calculations.
 * 
 * This class manages all component positioning and sizing:
 * - Responsive layout calculations
 * - Consistent spacing and margins
 * - Section-based organization
 * - Window resizing support
 * 
 * HOW TO USE THIS TEMPLATE:
 * 1. Add layout calculation methods for your UI sections
 * 2. Call performLayout() from Editor::resized()
 * 3. Define spacing constants and section sizes
 * 4. Keep all layout logic here (not scattered in components)
 * 
 * BEST PRACTICES:
 * - All layout calculations in one place
 * - Use relative positioning (percentages, ratios)
 * - Define margin/padding constants
 * - Test at different window sizes
 */
class LayoutManager
{
public:
    //==============================================================================
    /**
     * Constructs a LayoutManager for the given editor.
     * @param editorRef Reference to the PluginEditor
     */
    explicit LayoutManager(PluginEditor& editorRef);
    
    /**
     * Destructor.
     */
    ~LayoutManager() = default;
    
    //==============================================================================
    /**
     * Performs complete layout of all UI components.
     * Call this from PluginEditor::resized().
     */
    void performLayout();

private:
    //==============================================================================
    // Layout Constants
    
    static constexpr int MARGIN = 10;
    static constexpr int SPACING = 5;
    static constexpr int CONTROL_HEIGHT = 30;
    static constexpr int LABEL_HEIGHT = 20;
    
    //==============================================================================
    // Layout Methods - Add your own sections here
    
    /**
     * Layouts the header section (example).
     */
    void layoutHeaderSection();
    
    /**
     * Layouts the main content section (example).
     */
    void layoutMainSection();
    
    /**
     * Layouts the footer section (example).
     */
    void layoutFooterSection();
    
    //==============================================================================
    // Member Variables
    
    PluginEditor& editor;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LayoutManager)
};

