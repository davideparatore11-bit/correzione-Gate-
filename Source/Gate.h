#pragma once
#include "EnvelopeFollower.h"
#include "DSPMath.h"
#include <juce_audio_basics/juce_audio_basics.h>

class Gate
{
public:
    struct Params
    {
        float thresholdDb  = -30.0f;
        float ratio        = 6.0f;
        float attackMs     = 5.0f;
        float releaseMs    = 120.0f;
        float holdMs       = 20.0f;
        float rangeDb      = -60.0f;
        float hysteresisDb = 3.0f;
        float makeupDb     = 0.0f;
        int   detector     = 0;
        bool  stereoLink   = true;
        bool  externalSC   = false;
        float lookaheadMs  = 0.0f;
        bool  bypass       = false;
    };

    void prepare(double sampleRate, int maxBlock, int numChannels);
    void reset();

    void setParams(const Params& p);
    void process(juce::AudioBuffer<float>& audio,
                 const juce::AudioBuffer<float>* sidechain);

    float getGainReductionDb() const { return grDb; }

private:
    float computeGain(float level, bool& open, int& holdCounter);

    double sr { 44100.0 };

    EnvelopeFollower envL, envR;

    bool gateOpenL { false };
    bool gateOpenR { false };
    int  holdL { 0 };
    int  holdR { 0 };

    Params params;
    float grDb { 0.0f };
};
