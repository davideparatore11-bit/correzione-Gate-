#pragma once
#include <cmath>
#include <algorithm>

class EnvelopeFollower
{
public:
    enum class Mode { Peak, RMS };

    void prepare(double sampleRate)
    {
        sr = sampleRate;
        reset();
        setAttack(5.0f);
        setRelease(120.0f);
    }

    void reset()
    {
        env = 0.0f;
        rms = 0.0f;
    }

    void setMode(Mode m) { mode = m; }

    void setAttack(float ms)  { a = coeff(ms); }
    void setRelease(float ms) { r = coeff(ms); }

    inline float process(float x)
    {
        const float absx = std::fabs(x);

        if (mode == Mode::Peak)
        {
            env += (absx > env ? a : r) * (absx - env);
            return env;
        }

        rms += r * ((absx * absx) - rms);
        return std::sqrt(std::max(rms, 0.0f));
    }

private:
    float coeff(float ms) const
    {
        const float t = std::max(0.0001f, ms * 0.001f);
        return 1.0f - std::exp(-1.0f / (t * (float)sr));
    }

    double sr { 44100.0 };
    Mode mode { Mode::Peak };

    float env { 0.0f };
    float rms { 0.0f };
    float a { 0.01f };
    float r { 0.001f };
};
