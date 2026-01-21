#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "ParameterIDs.h"

inline juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    using AP = juce::AudioParameterFloat;
    using AB = juce::AudioParameterBool;
    using AC = juce::AudioParameterChoice;

    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<AP>(
        ParamIDs::threshold, "Threshold",
        juce::NormalisableRange<float>(-80.0f, 0.0f, 0.01f), -30.0f));

    params.push_back(std::make_unique<AP>(
        ParamIDs::ratio, "Ratio",
        juce::NormalisableRange<float>(1.0f, 20.0f, 0.01f), 6.0f));

    params.push_back(std::make_unique<AP>(
        ParamIDs::attackMs, "Attack",
        juce::NormalisableRange<float>(0.1f, 200.0f, 0.01f, 0.35f), 5.0f));

    params.push_back(std::make_unique<AP>(
        ParamIDs::releaseMs, "Release",
        juce::NormalisableRange<float>(5.0f, 500.0f, 0.01f, 0.35f), 120.0f));

    params.push_back(std::make_unique<AP>(
        ParamIDs::holdMs, "Hold",
        juce::NormalisableRange<float>(0.0f, 500.0f, 0.01f), 20.0f));

    params.push_back(std::make_unique<AP>(
        ParamIDs::rangeDb, "Range",
        juce::NormalisableRange<float>(-80.0f, 0.0f, 0.01f), -60.0f));

    params.push_back(std::make_unique<AP>(
        ParamIDs::hysteresis, "Hysteresis",
        juce::NormalisableRange<float>(0.0f, 24.0f, 0.01f), 3.0f));

    params.push_back(std::make_unique<AP>(
        ParamIDs::makeupDb, "Makeup",
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.01f), 0.0f));

    params.push_back(std::make_unique<AC>(
        ParamIDs::detector, "Detector",
        juce::StringArray{ "Peak", "RMS" }, 0));

    params.push_back(std::make_unique<AB>(
        ParamIDs::stereoLink, "Stereo Link", true));

    params.push_back(std::make_unique<AB>(
        ParamIDs::externalSC, "External Sidechain", false));

    params.push_back(std::make_unique<AP>(
        ParamIDs::lookaheadMs, "Lookahead",
        juce::NormalisableRange<float>(0.0f, 20.0f, 0.01f), 0.0f));

    params.push_back(std::make_unique<AB>(
        ParamIDs::bypass, "Bypass", false));

    return { params.begin(), params.end() };
}
