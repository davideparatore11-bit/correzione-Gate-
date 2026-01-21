#include "PluginState.h"

void PluginState::save(juce::AudioProcessorValueTreeState& apvts,
                       juce::MemoryBlock& destData)
{
    auto xml = apvts.copyState().createXml();
    juce::copyXmlToBinary(*xml, destData);
}

void PluginState::load(juce::AudioProcessorValueTreeState& apvts,
                       const void* data, int sizeInBytes)
{
    auto xml = juce::getXmlFromBinary(data, sizeInBytes);
    if (xml != nullptr)
    {
        auto tree = juce::ValueTree::fromXml(*xml);
        if (tree.isValid())
            apvts.replaceState(tree);
    }
}
