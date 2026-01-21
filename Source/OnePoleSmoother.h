#pragma once
#include <cmath>
#include <algorithm>

class OnePoleSmoother
{
public:
    void prepare(double sampleRate)
    {
        sr = sampleRate;
        reset();
        setTimeMs(10.0f);
    }

    void reset()
    {
        z = 0.0f;
        target = 0.0f;
    }

    void setTimeMs(float ms)
    {
        const float t = std::max(0.0001f, ms * 0.001f);
        a = 1.0f - std::exp(-1.0f / (t * (float)sr));
    }

    void setTarget(float v) { target = v; }

    inline float process()
    {
        z += a * (target - z);
        return z;
    }

    inline float get() const { return z; }

private:
    double sr { 44100.0 };
    float a { 0.01f };
    float z { 0.0f };
    float target { 0.0f };
};
