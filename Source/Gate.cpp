#include "Gate.h"

void Gate::prepare(double sampleRate, int, int)
{
    sr = sampleRate;
    envL.prepare(sr);
    envR.prepare(sr);
    reset();
}

void Gate::reset()
{
    envL.reset();
    envR.reset();
    gateOpenL = gateOpenR = false;
    holdL = holdR = 0;
    grDb = 0.0f;
}

void Gate::setParams(const Params& p)
{
    params = p;

    const auto mode = params.detector == 1
        ? EnvelopeFollower::Mode::RMS
        : EnvelopeFollower::Mode::Peak;

    envL.setMode(mode);
    envR.setMode(mode);

    envL.setAttack(params.attackMs);
    envL.setRelease(params.releaseMs);
    envR.setAttack(params.attackMs);
    envR.setRelease(params.releaseMs);
}

float Gate::computeGain(float level, bool& open, int& holdCounter)
{
    const float thrOpen  = dsp::dbToLin(params.thresholdDb);
    const float thrClose = dsp::dbToLin(params.thresholdDb - params.hysteresisDb);
    const float rangeMin = dsp::dbToLin(params.rangeDb);

    const int holdSamples = (int)((params.holdMs * 0.001) * sr);

    if (!open && level >= thrOpen)
    {
        open = true;
        holdCounter = holdSamples;
    }
    else if (open)
    {
        if (level < thrClose)
        {
            if (holdCounter > 0)
                --holdCounter;
            else
                open = false;
        }
        else
        {
            holdCounter = holdSamples;
        }
    }

    if (open)
        return 1.0f;

    const float over = std::max(level / thrOpen, 1.0e-6f);
    float g = std::pow(over, params.ratio);
    return juce::jlimit(rangeMin, 1.0f, g);
}

void Gate::process(juce::AudioBuffer<float>& audio,
                   const juce::AudioBuffer<float>* sidechain)
{
    if (params.bypass)
        return;

    const int nS = audio.getNumSamples();
    const int nC = audio.getNumChannels();
    const float makeupLin = dsp::dbToLin(params.makeupDb);

    const juce::AudioBuffer<float>* sc =
        (params.externalSC && sidechain) ? sidechain : &audio;

    for (int i = 0; i < nS; ++i)
    {
        const float scL = sc->getSample(0, i);
        const float scR = (sc->getNumChannels() > 1) ? sc->getSample(1, i) : scL;

        float lvlL = envL.process(scL);
        float lvlR = envR.process(scR);

        float gL = computeGain(lvlL, gateOpenL, holdL);
        float gR = computeGain(lvlR, gateOpenR, holdR);

        if (params.stereoLink)
        {
            const float g = std::min(gL, gR);
            gL = gR = g;
        }

        for (int ch = 0; ch < nC; ++ch)
        {
            const float g = (ch == 0 ? gL : gR) * makeupLin;
            audio.setSample(ch, i, audio.getSample(ch, i) * g);
        }

        const float gAvg = params.stereoLink ? gL : 0.5f * (gL + gR);
        const float gr = -dsp::linToDb(std::max(gAvg, 1.0e-6f));
        grDb = 0.98f * grDb + 0.02f * gr;
    }
}
