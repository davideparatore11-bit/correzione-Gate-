#pragma once
#include <juce_core/juce_core.h>

struct AIContext
{
    float rms { 0.0f };
    float crest { 0.0f };

    void reset()
    {
        rms = 0.0f;
        crest = 0.0f;
    }
};
