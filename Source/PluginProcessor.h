#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

#include "ParameterLayout.h"
#include "DSPProcessor.h"

class PluginProcessor : public juce::AudioProcessor
{
public:
    PluginProcessor();
    ~PluginProcessor() override = default;

    void prepareToPlay(double, int) override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;

    float getGateGR() const { return lastGR.load(); }

private:
    Gate::Params pullGateParams();

    DSPProcessor dsp;
    std::atomic<float> lastGR { 0.0f };
};
