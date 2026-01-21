#pragma once
#include <juce_dsp/juce_dsp.h>

class OversamplingManager
{
public:
    void prepare(int channels, double sampleRate, int blockSize, int factor)
    {
        oversamplingFactor = factor;

        if (factor <= 1)
            return;

        oversampler = std::make_unique<juce::dsp::Oversampling<float>>(
            channels,
            (int)std::log2(factor),
            juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR);

        oversampler->initProcessing((size_t)blockSize);
        oversampler->reset();
    }

    bool isActive() const { return oversampler != nullptr; }

    juce::dsp::AudioBlock<float> upsample(juce::AudioBuffer<float>& buffer)
    {
        return oversampler->processSamplesUp(juce::dsp::AudioBlock<float>(buffer));
    }

    void downsample(juce::dsp::AudioBlock<float>& block)
    {
        oversampler->processSamplesDown(block);
    }

private:
    int oversamplingFactor { 1 };
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampler;
};
