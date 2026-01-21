#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "ParameterAttachments.h"
#include "ParameterIDs.h"

class ControlPanel : public juce::Component
{
public:
    ControlPanel(juce::AudioProcessorValueTreeState& apvts);

    void resized() override;

private:
    juce::Slider threshold, ratio, attack, release, hold, range, hysteresis;
    juce::ToggleButton stereoLink, externalSC, bypass;
    juce::ComboBox detector;

    std::unique_ptr<ParameterAttachments::SliderAtt> thrAtt, ratioAtt, atkAtt, relAtt, holdAtt, rangeAtt, hystAtt;
    std::unique_ptr<ParameterAttachments::ButtonAtt> linkAtt, scAtt, bypassAtt;
    std::unique_ptr<ParameterAttachments::ComboAtt> detAtt;

    void setupSlider(juce::Slider&);
};
