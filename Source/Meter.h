#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class Meter : public juce::Component
{
public:
    void setLevel(float newLevel);
    void paint(juce::Graphics&) override;

private:
    float level { 0.0f };
};
