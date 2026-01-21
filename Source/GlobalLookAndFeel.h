#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class GlobalLookAndFeel : public juce::LookAndFeel_V4
{
public:
    GlobalLookAndFeel();

    void drawRotarySlider(juce::Graphics&, int x, int y, int w, int h,
                          float sliderPos, float rotaryStart, float rotaryEnd,
                          juce::Slider&) override;

    juce::Font getLabelFont(juce::Label&) override;
};
