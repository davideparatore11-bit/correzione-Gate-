#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class Toggle : public juce::ToggleButton
{
public:
    Toggle(const juce::String& text = {});
};
