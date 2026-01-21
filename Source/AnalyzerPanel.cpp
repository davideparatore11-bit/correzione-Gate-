#include "AnalyzerPanel.h"

AnalyzerPanel::AnalyzerPanel(std::function<float()> grGetter)
    : getGR(grGetter)
{
    startTimerHz(30);
}

AnalyzerPanel::~AnalyzerPanel()
{
    stopTimer();
}

void AnalyzerPanel::timerCallback()
{
    smoothedGR += 0.15f * (getGR() - smoothedGR);
    repaint();
}

void AnalyzerPanel::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black.withAlpha(0.6f));

    auto r = getLocalBounds().toFloat().reduced(10.0f);

    g.setColour(juce::Colours::white.withAlpha(0.1f));
    g.drawRect(r);

    const float norm = juce::jlimit(0.0f, 1.0f, smoothedGR / 40.0f);
    const float h = norm * r.getHeight();

    auto bar = r;
    bar.setY(r.getBottom() - h);
    bar.setHeight(h);

    g.setColour(juce::Colours::red.withAlpha(0.8f));
    g.fillRect(bar);
}
