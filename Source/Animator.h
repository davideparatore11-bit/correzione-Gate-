#pragma once
#include <cmath>

struct Animator
{
    static float smooth(float current, float target, float amount = 0.15f)
    {
        return current + amount * (target - current);
    }
};
