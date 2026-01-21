#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

struct MouseHandler
{
    static void setHandCursor(juce::Component& c)
    {
        c.setMouseCursor(juce::MouseCursor::PointingHandCursor);
    }

    static void setDefaultCursor(juce::Component& c)
    {
        c.setMouseCursor(juce::MouseCursor::NormalCursor);
    }
};
