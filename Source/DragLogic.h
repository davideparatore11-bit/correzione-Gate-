#pragma once

struct DragLogic
{
    static float applyDrag(float start, float delta, float sensitivity = 0.01f)
    {
        return start + delta * sensitivity;
    }
};
