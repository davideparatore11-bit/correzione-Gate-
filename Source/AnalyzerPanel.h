#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <functional>

class AnalyzerPanel : public juce::Component, private juce::Timer
{
public:
    AnalyzerPanel(std::function<float()> grGetter);
    ~AnalyzerPanel() override;

    void paint(juce::Graphics&) override;

private:
    void timerCallback() override;

    std::function<float()> getGR;
    float smoothedGR { 0.0f };
};
