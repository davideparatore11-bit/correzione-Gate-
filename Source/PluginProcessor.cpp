#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "ParameterIDs.h"

PluginProcessor::PluginProcessor()
: AudioProcessor(BusesProperties()
    .withInput ("Input",  juce::AudioChannelSet::stereo(), true)
    .withOutput("Output", juce::AudioChannelSet::stereo(), true)
    .withInput ("Sidechain", juce::AudioChannelSet::stereo(), false)),
  apvts(*this, nullptr, "PARAMS", createParameterLayout())
{}

void PluginProcessor::prepareToPlay(double sr, int block)
{
    dsp.prepare(sr, block, getTotalNumOutputChannels());
    dsp.reset();
}

Gate::Params PluginProcessor::pullGateParams()
{
    Gate::Params p;

    auto v = [&](const char* id) { return apvts.getRawParameterValue(id)->load(); };

    p.thresholdDb  = v(ParamIDs::threshold);
    p.ratio        = v(ParamIDs::ratio);
    p.attackMs     = v(ParamIDs::attackMs);
    p.releaseMs    = v(ParamIDs::releaseMs);
    p.holdMs       = v(ParamIDs::holdMs);
    p.rangeDb      = v(ParamIDs::rangeDb);
    p.hysteresisDb = v(ParamIDs::hysteresis);
    p.makeupDb     = v(ParamIDs::makeupDb);
    p.detector     = (int)v(ParamIDs::detector);
    p.stereoLink   = v(ParamIDs::stereoLink) > 0.5f;
    p.externalSC   = v(ParamIDs::externalSC) > 0.5f;
    p.lookaheadMs  = v(ParamIDs::lookaheadMs);
    p.bypass       = v(ParamIDs::bypass) > 0.5f;

    return p;
}

void PluginProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    auto p = pullGateParams();
    dsp.setGateParams(p);

    const juce::AudioBuffer<float>* sc = nullptr;
    if (getBusCount(true) > 1)
    {
        auto& scBuf = getBusBuffer(buffer, true, 1);
        if (scBuf.getNumChannels() > 0)
            sc = &scBuf;
    }

    dsp.process(buffer, sc);
    lastGR.store(dsp.getGateGR());
}

void PluginProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto xml = apvts.copyState().createXml();
    copyXmlToBinary(*xml, dest);
}

void PluginProcessor::setStateInformation(const void* data, int size)
{
    auto xml = getXmlFromBinary(data, size);
    if (xml)
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return new GateAudioProcessorEditor(*this);
}
