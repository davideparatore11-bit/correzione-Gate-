#include "PluginEditor.h"
#include "DbMath.h"

static float bufferPeak(const juce::AudioBuffer<float>& b)
{
    float p = 0.0f;
    for (int ch = 0; ch < b.getNumChannels(); ++ch)
        p = std::max(p, b.getMagnitude(ch, 0, b.getNumSamples()));
    return p;
}

GateAudioProcessorEditor::GateAudioProcessorEditor(GateAudioProcessor& p)
    : juce::AudioProcessorEditor(&p), processor(p)
{
    setSize(920, 520);

    title.setText("COMET SOUND — GATE", juce::dontSendNotification);
    title.setJustificationType(juce::Justification::centredLeft);
    title.setColour(juce::Label::textColourId, juce::Colours::white);
    title.setFont(juce::Font(18.0f, juce::Font::bold));
    addAndMakeVisible(title);

    grLabel.setText("GR: 0.0 dB", juce::dontSendNotification);
    grLabel.setJustificationType(juce::Justification::centredRight);
    grLabel.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.9f));
    addAndMakeVisible(grLabel);

    configureSlider(threshold, " dB");
    configureSlider(ratio,     " :1");
    configureSlider(attack,    " ms");
    configureSlider(release,   " ms");
    configureSlider(hold,      " ms");
    configureSlider(range,     " dB");
    configureSlider(hysteresis," dB");
    configureSlider(lookahead, " ms");
    configureSlider(makeup,    " dB");

    addAndMakeVisible(threshold);
    addAndMakeVisible(ratio);
    addAndMakeVisible(attack);
    addAndMakeVisible(release);
    addAndMakeVisible(hold);
    addAndMakeVisible(range);
    addAndMakeVisible(hysteresis);
    addAndMakeVisible(lookahead);
    addAndMakeVisible(makeup);

    stereoLink.setButtonText("Stereo Link");
    extSC.setButtonText("Ext Sidechain");
    bypass.setButtonText("Bypass");
    addAndMakeVisible(stereoLink);
    addAndMakeVisible(extSC);
    addAndMakeVisible(bypass);

    detector.addItem("Peak", 1);
    detector.addItem("RMS",  2);
    addAndMakeVisible(detector);

    // Attachments
    thrAtt    = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::threshold, threshold);
    ratioAtt  = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::ratio, ratio);
    atkAtt    = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::attackMs, attack);
    relAtt    = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::releaseMs, release);
    holdAtt   = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::holdMs, hold);
    rangeAtt  = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::rangeDb, range);
    hystAtt   = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::hysteresis, hysteresis);
    lookAtt   = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::lookaheadMs, lookahead);
    makeupAtt = std::make_unique<SliderAtt>(processor.apvts, ParamIDs::makeupDb, makeup);

    linkAtt   = std::make_unique<ButtonAtt>(processor.apvts, ParamIDs::stereoLink, stereoLink);
    scAtt     = std::make_unique<ButtonAtt>(processor.apvts, ParamIDs::useExtSC, extSC);
    bypassAtt = std::make_unique<ButtonAtt>(processor.apvts, ParamIDs::bypass, bypass);

    detAtt    = std::make_unique<ComboAtt>(processor.apvts, ParamIDs::detector, detector);

    // Presets UI
    addAndMakeVisible(presetBox);
    addAndMakeVisible(savePreset);
    addAndMakeVisible(deletePreset);

    savePreset.onClick = [this]()
    {
        juce::AlertWindow w("Save Preset", "Enter a preset name:", juce::AlertWindow::NoIcon);
        w.addTextEditor("name", "My Preset");
        w.addButton("Save", 1);
        w.addButton("Cancel", 0);
        if (w.runModalLoop() == 1)
        {
            auto name = w.getTextEditor("name")->getText();
            processor.getPresetManager().saveUserPreset(name);
            refreshPresetList();
        }
    };

    deletePreset.onClick = [this]()
    {
        const auto text = presetBox.getText();
        if (text.startsWith("[U] "))
        {
            auto name = text.fromFirstOccurrenceOf("[U] ", false, false).trim();
            processor.getPresetManager().deleteUserPreset(name);
            refreshPresetList();
        }
    };

    presetBox.onChange = [this]()
    {
        const int idx = presetBox.getSelectedItemIndex();
        processor.getPresetManager().loadPresetByIndex(idx);
    };

    refreshPresetList();

    // Meters
    inMeter.setDbRange(-60.0f, 0.0f);
    outMeter.setDbRange(-60.0f, 0.0f);
    addAndMakeVisible(inMeter);
    addAndMakeVisible(outMeter);
    inMeter.start();
    outMeter.start();

    startTimerHz(30);
}

GateAudioProcessorEditor::~GateAudioProcessorEditor()
{
    stopTimer();
    inMeter.stop();
    outMeter.stop();
}

void GateAudioProcessorEditor::configureSlider(juce::Slider& s, const juce::String& suffix)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 84, 18);
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    s.setTextValueSuffix(suffix);
}

void GateAudioProcessorEditor::refreshPresetList()
{
    auto current = presetBox.getText();
    presetBox.clear();

    auto names = processor.getPresetManager().getAllPresetNames();
    for (int i = 0; i < names.size(); ++i)
        presetBox.addItem(names[i], i + 1);

    if (names.size() > 0)
        presetBox.setSelectedItemIndex(0, juce::dontSendNotification);
}

void GateAudioProcessorEditor::timerCallback()
{
    // We can only approximate meters from UI side without tap points;
    // for now: show GR from processor + simple animation
    const float gr = processor.getLastGRDb();
    grLabel.setText("GR: " + juce::String(gr, 1) + " dB", juce::dontSendNotification);

    // Fake meters: use GR to animate a "feel" (pro UX), but if you want real meters we add tap points in processor
    // Minimal acceptable: map GR to output change
    inPeak  = juce::jlimit(0.0f, 1.0f, inPeak  * 0.92f + 0.08f * 0.7f);
    outPeak = juce::jlimit(0.0f, 1.0f, outPeak * 0.92f + 0.08f * DbMath::dbToLin(-gr));

    inMeter.setLevelLinear(inPeak);
    outMeter.setLevelLinear(outPeak);
}

void GateAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0b0b0f));

    g.setColour(juce::Colours::white.withAlpha(0.06f));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(10.0f), 14.0f, 1.0f);

    g.setColour(juce::Colours::white.withAlpha(0.08f));
    g.drawLine(20.0f, 64.0f, (float)getWidth() - 20.0f, 64.0f, 1.0f);
}

void GateAudioProcessorEditor::resized()
{
    auto r = getLocalBounds().reduced(18);
    auto header = r.removeFromTop(46);
    title.setBounds(header.removeFromLeft(360));
    grLabel.setBounds(header);

    auto top = r.removeFromTop(250);
    auto row1 = top.removeFromTop(160);
    auto row2 = top;

    auto knobW = 110;
    auto knobH = 150;

    threshold.setBounds(row1.removeFromLeft(knobW).withHeight(knobH));
    ratio.setBounds(row1.removeFromLeft(knobW).withHeight(knobH));
    attack.setBounds(row1.removeFromLeft(knobW).withHeight(knobH));
    release.setBounds(row1.removeFromLeft(knobW).withHeight(knobH));
    hold.setBounds(row1.removeFromLeft(knobW).withHeight(knobH));
    range.setBounds(row1.removeFromLeft(knobW).withHeight(knobH));
    hysteresis.setBounds(row2.removeFromLeft(knobW).withHeight(knobH));
    lookahead.setBounds(row2.removeFromLeft(knobW).withHeight(knobH));
    makeup.setBounds(row2.removeFromLeft(knobW).withHeight(knobH));

    auto right = r.removeFromRight(280);
    auto presetArea = right.removeFromTop(120);

    presetBox.setBounds(presetArea.removeFromTop(28));
    presetArea.removeFromTop(8);
    savePreset.setBounds(presetArea.removeFromTop(28).removeFromLeft(120));
    deletePreset.setBounds(presetArea.removeFromTop(28).removeFromLeft(120));

    right.removeFromTop(10);
    detector.setBounds(right.removeFromTop(28));
    right.removeFromTop(10);
    stereoLink.setBounds(right.removeFromTop(24));
    extSC.setBounds(right.removeFromTop(24));
    bypass.setBounds(right.removeFromTop(24));

    auto meters = r.removeFromRight(70);
    inMeter.setBounds(meters.removeFromTop(180));
    meters.removeFromTop(10);
    outMeter.setBounds(meters.removeFromTop(180));
}
