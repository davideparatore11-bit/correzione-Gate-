#pragma once
#include <juce_graphics/juce_graphics.h>

namespace Assets
{
    inline juce::Colour background() { return juce::Colour(0xff0c0f14); }
    inline juce::Colour panel()      { return juce::Colour(0xff141821); }
    inline juce::Colour accent()     { return juce::Colour(0xff5ddcff); }
    inline juce::Colour warning()    { return juce::Colour(0xffff5555); }

    inline juce::Font titleFont()
    {
        return juce::Font("Montserrat", 18.0f, juce::Font::bold);
    }

    inline juce::Font smallFont()
    {
        return juce::Font("Montserrat", 12.0f, juce::Font::plain);
    }
}
