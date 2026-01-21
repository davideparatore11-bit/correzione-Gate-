#include "ControlPanel.h"

ControlPanel::ControlPanel(juce::AudioProcessorValueTreeState& apvts)
{
    auto addS = [&](juce::Slider& s)
    {
        setupSlider(s);
        addAndMakeVisible(s);
    };

    addS(threshold);
    addS(ratio);
    addS(attack);
    addS(release);
    addS(hold);
    addS(range);
    addS(hysteresis);

    detector.addItem("Peak", 1);
    detector.addItem("RMS", 2);
    addAndMakeVisible(detector);

    stereoLink.setButtonText("Link");
    externalSC.setButtonText("Ext SC");
    bypass.setButtonText("Bypass");

    addAndMakeVisible(stereoLink);
    addAndMakeVisible(externalSC);
    addAndMakeVisible(bypass);

    thrAtt   = std::make_unique<ParameterAttachments::SliderAtt>(apvts, ParamIDs::threshold, threshold);
    ratioAtt = std::make_unique<ParameterAttachments::SliderAtt>(apvts, ParamIDs::ratio, ratio);
    atkAtt   = std::make_unique<ParameterAttachments::SliderAtt>(apvts, ParamIDs::attackMs, attack);
    relAtt   = std::make_unique<ParameterAttachments::SliderAtt>(apvts, ParamIDs::releaseMs, release);
    holdAtt  = std::make_unique<ParameterAttachments::SliderAtt>(apvts, ParamIDs::holdMs, hold);
    rangeAtt = std::make_unique<ParameterAttachments::SliderAtt>(apvts, ParamIDs::rangeDb, range);
    hystAtt  = std::make_unique<ParameterAttachments::SliderAtt>(apvts, ParamIDs::hysteresis, hysteresis);

    linkAtt  = std::make_unique<ParameterAttachments::ButtonAtt>(apvts, ParamIDs::stereoLink, stereoLink);
    scAtt    = std::make_unique<ParameterAttachments::ButtonAtt>(apvts, ParamIDs::externalSC, externalSC);
    bypassAtt= std::make_unique<ParameterAttachments::ButtonAtt>(apvts, ParamIDs::bypass, bypass);

    detAtt   = std::make_unique<ParameterAttachments::ComboAtt>(apvts, ParamIDs::detector, detector);
}

void ControlPanel::setupSlider(juce::Slider& s)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 18);
}

void ControlPanel::resized()
{
    auto r = getLocalBounds();
    auto row = r.removeFromTop(140);

    auto knob = [&](juce::Slider& s)
    {
        s.setBounds(row.removeFromLeft(110));
    };

    knob(threshold);
    knob(ratio);
    knob(attack);
    knob(release);
    knob(hold);
    knob(range);
    knob(hysteresis);

    auto bottom = r.removeFromBottom(40);
    detector.setBounds(bottom.removeFromLeft(100));
    stereoLink.setBounds(bottom.removeFromLeft(80));
    externalSC.setBounds(bottom.removeFromLeft(80));
    bypass.setBounds(bottom.removeFromLeft(80));
}
