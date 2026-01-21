#pragma once
#include <cmath>
#include <algorithm>

class RMSDetector
{
public:
    void prepare(double sampleRate)
    {
        sr = sampleRate;
        reset();
        setTimeMs(300.0f);
    }

    void reset()
    {
        rms = 0.0f;
    }

    void setTimeMs(float ms)
    {
        const float t = std::max(0.0001f, ms * 0.001f);
        coeff = 1.0f - std::exp(-1.0f / (t * (float)sr));
    }

    inline float process(float x)
    {
        rms += coeff * ((x * x) - rms);
        return std::sqrt(std::max(rms, 0.0f));
    }

private:
    double sr { 44100.0 };
    float rms { 0.0f };
    float coeff { 0.001f };
};
