#pragma once
#include "Preset.h"
#include "ParameterIDs.h"
#include <juce_audio_processors/juce_audio_processors.h>

class PresetManager
{
public:
    explicit PresetManager(juce::AudioProcessorValueTreeState& s)
        : apvts(s)
    {
        createFactoryPresets();
        ensureUserPresetFolder();
        reloadUserPresets();
    }

    const juce::Array<Preset>& getFactoryPresets() const { return factory; }
    const juce::Array<Preset>& getUserPresets() const { return user; }

    juce::Array<juce::String> getAllPresetNames() const
    {
        juce::Array<juce::String> names;
        for (auto& p : factory) names.add("[F] " + p.name);
        for (auto& p : user)    names.add("[U] " + p.name);
        return names;
    }

    bool loadPresetByIndex(int index)
    {
        const int fN = factory.size();
        if (index < 0) return false;

        if (index < fN)
            return applyPreset(factory.getReference(index));

        const int uIndex = index - fN;
        if (uIndex >= 0 && uIndex < user.size())
            return applyPreset(user.getReference(uIndex));

        return false;
    }

    bool saveUserPreset(const juce::String& presetName)
    {
        if (presetName.trim().isEmpty())
            return false;

        ensureUserPresetFolder();

        Preset p;
        p.name = presetName.trim();
        p.category = "User";
        p.isFactory = false;
        p.state = apvts.copyState();

        const auto file = getUserPresetFileForName(p.name);
        if (! writePresetToFile(p, file))
            return false;

        reloadUserPresets();
        return true;
    }

    bool deleteUserPreset(const juce::String& presetName)
    {
        const auto file = getUserPresetFileForName(presetName);
        if (file.existsAsFile())
        {
            file.deleteFile();
            reloadUserPresets();
            return true;
        }
        return false;
    }

private:
    void ensureUserPresetFolder()
    {
        auto dir = getUserPresetFolder();
        if (!dir.exists())
            dir.createDirectory();
    }

    juce::File getUserPresetFolder() const
    {
        auto base = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory);
        return base.getChildFile("CometSound").getChildFile("Gate").getChildFile("Presets");
    }

    juce::File getUserPresetFileForName(const juce::String& name) const
    {
        auto safe = name;
        safe = safe.retainCharacters("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 _-");
        safe = safe.trim();
        if (safe.isEmpty()) safe = "Preset";
        return getUserPresetFolder().getChildFile(safe + ".xml");
    }

    bool writePresetToFile(const Preset& p, const juce::File& file)
    {
        juce::ValueTree root("COMETSOUND_PRESET");
        root.setProperty("name", p.name, nullptr);
        root.setProperty("category", p.category, nullptr);
        root.setProperty("isFactory", p.isFactory, nullptr);

        auto stateCopy = p.state.createCopy();
        stateCopy.setType("APVTS_STATE");
        root.addChild(stateCopy, -1, nullptr);

        std::unique_ptr<juce::XmlElement> xml(root.createXml());
        return xml != nullptr && xml->writeTo(file);
    }

    bool readPresetFromFile(Preset& outPreset, const juce::File& file)
    {
        auto xml = juce::XmlDocument::parse(file);
        if (xml == nullptr) return false;

        auto root = juce::ValueTree::fromXml(*xml);
        if (!root.isValid() || root.getType().toString() != "COMETSOUND_PRESET")
            return false;

        outPreset.name = root.getProperty("name").toString();
        outPreset.category = root.getProperty("category").toString();
        outPreset.isFactory = (bool) root.getProperty("isFactory");

        auto state = root.getChildWithName("APVTS_STATE");
        if (!state.isValid())
            return false;

        outPreset.state = state;
        return true;
    }

    bool applyPreset(const Preset& p)
    {
        if (!p.state.isValid()) return false;

        // Replace APVTS state safely
        apvts.replaceState(p.state.createCopy());
        return true;
    }

    void reloadUserPresets()
    {
        user.clear();

        auto dir = getUserPresetFolder();
        if (!dir.exists()) return;

        auto files = dir.findChildFiles(juce::File::findFiles, false, "*.xml");
        for (auto& f : files)
        {
            Preset p;
            if (readPresetFromFile(p, f))
            {
                p.isFactory = false;
                if (p.category.isEmpty()) p.category = "User";
                user.add(p);
            }
        }
    }

    void createFactoryPresets()
    {
        factory.clear();

        auto makePreset = [&](const juce::String& name,
                              float thr, float ratio, float atk, float rel, float hold,
                              float rangeDb, float hyst, int detector, bool link, bool extSC,
                              float look, float makeup, bool bypass)
        {
            Preset p;
            p.name = name;
            p.category = "Factory";
            p.isFactory = true;

            // Build a state starting from default and overriding values:
            auto st = apvts.copyState();

            auto setF = [&](const char* id, float v) { st.setProperty(id, v, nullptr); };
            auto setB = [&](const char* id, bool v)  { st.setProperty(id, v, nullptr); };
            auto setI = [&](const char* id, int v)   { st.setProperty(id, v, nullptr); };

            // NOTE: APVTS state is a tree; for robustness we set via APVTS parameters in editor,
            // but factory preset needs to be independent; so we set properties AND later replaceState.
            // We'll instead build by setting parameters via ValueTree children if present:
            // The APVTS root usually is "PARAMETERS" with children.
            // We'll do safe traversal: if children exist, set by matching property name "id".
            // If not, fallback to root properties.

            auto applyToChildren = [&](juce::ValueTree& tree, const juce::String& pid, const juce::String& value)
            {
                for (int i = 0; i < tree.getNumChildren(); ++i)
                {
                    auto c = tree.getChild(i);
                    if (c.hasProperty("id") && c.getProperty("id").toString() == pid)
                    {
                        c.setProperty("value", value, nullptr);
                        return;
                    }
                }
            };

            auto setParam = [&](const char* id, const juce::String& v)
            {
                applyToChildren(st, id, v);
            };

            setParam(ParamIDs::threshold,   juce::String(thr));
            setParam(ParamIDs::ratio,       juce::String(ratio));
            setParam(ParamIDs::attackMs,    juce::String(atk));
            setParam(ParamIDs::releaseMs,   juce::String(rel));
            setParam(ParamIDs::holdMs,      juce::String(hold));
            setParam(ParamIDs::rangeDb,     juce::String(rangeDb));
            setParam(ParamIDs::hysteresis,  juce::String(hyst));
            setParam(ParamIDs::detector,    juce::String(detector));
            setParam(ParamIDs::stereoLink,  link ? "1" : "0");
            setParam(ParamIDs::useExtSC,    extSC ? "1" : "0");
            setParam(ParamIDs::lookaheadMs, juce::String(look));
            setParam(ParamIDs::makeupDb,    juce::String(makeup));
            setParam(ParamIDs::bypass,      bypass ? "1" : "0");

            p.state = st;
            factory.add(p);
        };

        // Factory presets (pro, realistic)
        makePreset("Tight Drums Gate",   -25.0f, 10.0f,  1.0f,  80.0f,  5.0f,  -80.0f, 4.0f, 0, true,  false, 0.0f, 0.0f, false);
        makePreset("Vocal Cleanup",      -35.0f,  6.0f,  5.0f, 160.0f, 30.0f,  -60.0f, 3.0f, 1, true,  false, 0.0f, 0.0f, false);
        makePreset("Room Noise Tight",   -45.0f,  8.0f,  2.5f, 120.0f, 20.0f,  -70.0f, 6.0f, 0, true,  false, 0.0f, 0.0f, false);
        makePreset("Soft Expander",      -40.0f,  2.5f, 15.0f, 220.0f, 50.0f,  -24.0f, 2.0f, 1, true,  false, 0.0f, 0.0f, false);
        makePreset("Aggressive Chop",    -30.0f, 18.0f,  0.5f,  60.0f,  0.0f,  -80.0f, 8.0f, 0, true,  false, 0.0f, 0.0f, false);
        makePreset("Sidechain Pump",     -28.0f, 12.0f,  1.5f, 110.0f,  5.0f,  -80.0f, 3.0f, 0, true,  true,  2.0f, 0.0f, false);
        makePreset("Lookahead Clean",    -32.0f,  8.0f,  1.0f, 120.0f, 10.0f,  -80.0f, 3.0f, 1, true,  false, 5.0f, 0.0f, false);
        makePreset("Guitar Tight",       -38.0f,  7.0f,  3.0f, 160.0f, 12.0f,  -70.0f, 4.0f, 0, true,  false, 0.0f, 0.0f, false);
        makePreset("Podcast Gate",       -42.0f,  6.0f,  8.0f, 200.0f, 60.0f,  -60.0f, 2.0f, 1, true,  false, 0.0f, 3.0f, false);
        makePreset("Fast Perc Gate",     -22.0f, 14.0f,  0.3f,  45.0f,  0.0f,  -80.0f, 6.0f, 0, true,  false, 0.0f, 0.0f, false);
    }

    juce::AudioProcessorValueTreeState& apvts;
    juce::Array<Preset> factory;
    juce::Array<Preset> user;
};
