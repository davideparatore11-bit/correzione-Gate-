#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

struct TooltipManager
{
    static void set(juce::Component& c, const juce::String& text)
    {
        c.setTooltip(text);
    }
};
s
