#pragma once
#include <juce_dsp/juce_dsp.h>

class EQ
{
public:
    void prepare(double sampleRate)
    {
        juce::dsp::ProcessSpec spec { sampleRate, 512, 2 };
        filter.prepare(spec);
        reset();
    }

    void reset()
    {
        filter.reset();
    }

    void setLowShelf(float freq, float gainDb)
    {
        *filter.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(
            filter.state->getSampleRate(), freq, 0.707f, juce::Decibels::decibelsToGain(gainDb));
    }

    inline float process(float x)
    {
        return filter.processSample(x);
    }

private:
    juce::dsp::IIR::Filter<float> filter;
};
