#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "ControlPanel.h"
#include "AnalyzerPanel.h"

class MainPanel : public juce::Component
{
public:
    MainPanel(juce::AudioProcessorValueTreeState& apvts,
              std::function<float()> grGetter);

    void resized() override;

private:
    ControlPanel control;
    AnalyzerPanel analyzer;
};
