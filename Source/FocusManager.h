#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

struct FocusManager
{
    static void grab(juce::Component& c) { c.grabKeyboardFocus(); }
};
