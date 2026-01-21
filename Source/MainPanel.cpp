#include "MainPanel.h"

MainPanel::MainPanel(juce::AudioProcessorValueTreeState& apvts,
                     std::function<float()> grGetter)
    : control(apvts),
      analyzer(grGetter)
{
    addAndMakeVisible(control);
    addAndMakeVisible(analyzer);
}

void MainPanel::resized()
{
    auto r = getLocalBounds().reduced(16);
    auto right = r.removeFromRight(200);

    control.setBounds(r);
    analyzer.setBounds(right);
}
