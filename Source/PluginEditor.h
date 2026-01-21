#pragma once
#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"
#include "ParameterIDs.h"
#include "Meter.h"

class GateAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit GateAudioProcessorEditor(GateAudioProcessor&);
    ~GateAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    GateAudioProcessor& processor;

    // Controls
    juce::Slider threshold, ratio, attack, release, hold, range, hysteresis, lookahead, makeup;
    juce::ToggleButton stereoLink, extSC, bypass;
    juce::ComboBox detector;

    // Presets
    juce::ComboBox presetBox;
    juce::TextButton savePreset { "Save" };
    juce::TextButton deletePreset { "Delete" };

    // Labels
    juce::Label title;
    juce::Label grLabel;

    // Attachments
    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    std::unique_ptr<SliderAtt> thrAtt, ratioAtt, atkAtt, relAtt, holdAtt, rangeAtt, hystAtt, lookAtt, makeupAtt;
    std::unique_ptr<ButtonAtt> linkAtt, scAtt, bypassAtt;
    std::unique_ptr<ComboAtt>  detAtt;

    // Meters (simple)
    SimpleMeter inMeter, outMeter;

    float inPeak { 0.0f };
    float outPeak { 0.0f };

    void configureSlider(juce::Slider& s, const juce::String& suffix);
    void refreshPresetList();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GateAudioProcessorEditor)
};
