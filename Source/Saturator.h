#pragma once
#include <cmath>

class Saturator
{
public:
    struct Params
    {
        float drive = 1.0f;
        bool bypass = false;
    };

    void setParams(const Params& p)
    {
        params = p;
    }

    inline float process(float x)
    {
        if (params.bypass)
            return x;

        const float d = params.drive;
        return std::tanh(x * d);
    }

private:
    Params params;
};
