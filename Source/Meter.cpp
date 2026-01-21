#include "Meter.h"

void Meter::setLevel(float newLevel)
{
    level = juce::jlimit(0.0f, 1.0f, newLevel);
    repaint();
}

void Meter::paint(juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat();
    g.fillAll(juce::Colours::black.withAlpha(0.6f));

    auto h = r.getHeight() * level;
    auto bar = r.removeFromBottom(h);

    g.setColour(juce::Colours::lime);
    g.fillRect(bar);
}
