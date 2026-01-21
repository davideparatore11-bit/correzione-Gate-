#pragma once
#include <cmath>
#include <algorithm>

class PeakDetector
{
public:
    void prepare(double sampleRate)
    {
        sr = sampleRate;
        reset();
        setReleaseMs(100.0f);
    }

    void reset()
    {
        peak = 0.0f;
    }

    void setReleaseMs(float ms)
    {
        const float t = std::max(0.0001f, ms * 0.001f);
        releaseCoeff = std::exp(-1.0f / (t * (float)sr));
    }

    inline float process(float x)
    {
        const float v = std::fabs(x);
        peak = (v > peak) ? v : (peak * releaseCoeff);
        return peak;
    }

private:
    double sr { 44100.0 };
    float peak { 0.0f };
    float releaseCoeff { 0.999f };
};
