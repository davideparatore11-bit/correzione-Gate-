#pragma once

struct Smoothing
{
    static float onePole(float current, float target, float coeff)
    {
        return current + coeff * (target - current);
    }
};
