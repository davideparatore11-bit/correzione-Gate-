#pragma once
#include <cmath>
#include <algorithm>

namespace dsp
{
    inline float dbToLin(float db)
    {
        return std::pow(10.0f, db / 20.0f);
    }

    inline float linToDb(float lin)
    {
        lin = std::max(lin, 1.0e-9f);
        return 20.0f * std::log10(lin);
    }

    inline float clamp(float v, float lo, float hi)
    {
        return std::min(hi, std::max(lo, v));
    }
}
