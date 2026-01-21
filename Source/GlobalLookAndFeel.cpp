#include "GlobalLookAndFeel.h"

GlobalLookAndFeel::GlobalLookAndFeel()
{
    setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::white);
    setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::white.withAlpha(0.2f));
    setColour(juce::Label::textColourId, juce::Colours::white);
}

juce::Font GlobalLookAndFeel::getLabelFont(juce::Label&)
{
    return juce::Font(13.0f, juce::Font::plain);
}

void GlobalLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                                        float pos, float start, float end, juce::Slider&)
{
    auto r = juce::Rectangle<float>((float)x, (float)y, (float)w, (float)h).reduced(6);
    auto centre = r.getCentre();
    float radius = r.getWidth() * 0.5f;

    g.setColour(juce::Colours::white.withAlpha(0.15f));
    g.drawEllipse(r, 1.5f);

    auto angle = start + pos * (end - start);
    juce::Line<float> pointer(centre,
                              centre + juce::Point<float>(std::cos(angle), std::sin(angle)) * radius);

    g.setColour(juce::Colours::white);
    g.drawLine(pointer, 2.0f);
}
