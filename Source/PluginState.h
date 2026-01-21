#pragma once
#include <juce_core/juce_core.h>

class PluginState
{
public:
    PluginState() = default;

    void save(juce::AudioProcessorValueTreeState& apvts,
              juce::MemoryBlock& destData);

    void load(juce::AudioProcessorValueTreeState& apvts,
              const void* data, int sizeInBytes);
};
