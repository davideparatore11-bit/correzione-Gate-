#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

struct HostSync
{
    double bpm { 120.0 };
    bool playing { false };

    void update(juce::AudioPlayHead* head)
    {
        if (!head) return;

        if (auto pos = head->getPosition())
        {
            if (pos->getBpm().hasValue())
                bpm = *pos->getBpm();

            playing = pos->getIsPlaying();
        }
    }
};
