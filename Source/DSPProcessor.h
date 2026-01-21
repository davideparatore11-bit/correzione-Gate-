#pragma once
#include "Gate.h"

class DSPProcessor
{
public:
    void prepare(double sampleRate, int blockSize, int channels)
    {
        gate.prepare(sampleRate, blockSize, channels);
    }

    void reset()
    {
        gate.reset();
    }

    void setGateParams(const Gate::Params& p)
    {
        gate.setParams(p);
    }

    void process(juce::AudioBuffer<float>& audio,
                 const juce::AudioBuffer<float>* sidechain)
    {
        gate.process(audio, sidechain);
    }

    float getGateGR() const { return gate.getGainReductionDb(); }

private:
    Gate gate;
};
