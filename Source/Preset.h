#pragma once
#include <juce_core/juce_core.h>

struct Preset
{
    juce::String name;
    juce::String category;   // "Factory" / "User" / custom
    juce::ValueTree state;   // APVTS copy (or subtree)

    bool isFactory { false };
};
