#pragma once
#include "EnvelopeFollower.h"
#include "DSPMath.h"
#include <juce_audio_basics/juce_audio_basics.h>

class Compressor
{
public:
    struct Params
    {
        float thresholdDb = -24.0f;
        float ratio       = 4.0f;
        float attackMs    = 10.0f;
        float releaseMs   = 120.0f;
        float makeupDb    = 0.0f;
        bool  bypass      = false;
    };

    void prepare(double sampleRate)
    {
        sr = sampleRate;
        env.prepare(sr);
        reset();
    }

    void reset()
    {
        env.reset();
        gain = 1.0f;
    }

    void setParams(const Params& p)
    {
        params = p;
        env.setAttack(params.attackMs);
        env.setRelease(params.releaseMs);
    }

    inline float process(float x)
    {
        if (params.bypass)
            return x;

        const float level = env.process(x);
        const float thr = dsp::dbToLin(params.thresholdDb);

        float gainDb = 0.0f;
        if (level > thr)
        {
            const float overDb = dsp::linToDb(level / thr);
            gainDb = -overDb * (1.0f - 1.0f / params.ratio);
        }

        const float target = dsp::dbToLin(gainDb + params.makeupDb);
        gain += 0.05f * (target - gain);
        return x * gain;
    }

private:
    double sr { 44100.0 };
    EnvelopeFollower env;
    Params params;
    float gain { 1.0f };
};
