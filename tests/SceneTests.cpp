// The four scenes of a preset, and echoes that go on when their pedal is switched off.

#include "AppTesting.h"
#include "Testing.h"

namespace
{
using barulheira::AmpRig;
using barulheira::Plugin;
using barulheira::Presets;
using barulheira::Scenes;

const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };
juce::String at (double rate)                                   { return " at " + juce::String (rate / 1000.0, 1) + " kHz"; }

struct Sounds
{
    explicit Sounds (juce::File presets = noPresets()) : plugin (std::move (presets))
    {
        plugin.history.update();
    }

    void turn (const juce::String& id, float value)
    {
        auto& p = *plugin.params.getParameter (id);
        barulheira::turn (p, p.convertTo0to1 (value));
        plugin.history.update();
    }

    float get (const juce::String& id) const                    { return *plugin.params.getRawParameterValue (id); }

    void go (int scene)
    {
        plugin.scenes.go (scene);
        plugin.history.update();
    }

    /** What a control is in each scene. */
    juce::String all (const juce::String& id)
    {
        const auto before = plugin.scenes.getState();
        juce::StringArray values;

        for (int scene = 0; scene < Scenes::count; ++scene)
            values.add (plugin.scenes.isUsed (scene) ? juce::String (juce::roundToInt (valueIn (scene, id))) : "-");

        check (before == plugin.scenes.getState(), "looking changes nothing");
        return values.joinIntoString (" ");
    }

    float valueIn (int scene, const juce::String& id) const
    {
        const auto* p = plugin.params.getParameter (id);
        return p->convertFrom0to1 ((*plugin.scenes.get (scene))[(size_t) p->getParameterIndex()]);
    }

    void restore (const juce::MemoryBlock& saved)               { plugin.setStateInformation (saved.getData(), (int) saved.getSize()); }
    juce::MemoryBlock save()
    {
        juce::MemoryBlock saved;
        plugin.getStateInformation (saved);
        return saved;
    }

    Plugin plugin;
};

void choosing()
{
    Sounds s;
    auto& scenes = s.plugin.scenes;
    check (scenes.getCurrent() == 0 && ! scenes.areUsed() && ! s.plugin.presets.isModified(), "a new project has one scene");

    s.turn ("pelo_tone", 20.0f);
    s.go (1);
    check (scenes.getCurrent() == 1 && juce::exactlyEqual (s.get ("scene"), 1.0f), "goes to the second one");
    check (juce::exactlyEqual (s.get ("pelo_tone"), 20.0f) && ! scenes.isUsed (1), "which is a copy until something changes");
    s.go (0);
    s.turn ("pelo_tone", 30.0f);
    s.go (1);
    checkNear (s.get ("pelo_tone"), 30.0, 0.001, "an unused one is a copy each time");

    s.turn ("pelo_tone", 80.0f);
    s.turn ("pelo_on", 1.0f);
    s.turn ("gate", -40.0f);
    s.turn ("transpose", -2.0f);
    s.turn ("output", 3.0f);
    check (scenes.isUsed (1) && scenes.areUsed(), "a change makes it a scene of its own");
    s.turn ("input", 6.0f);
    s.turn ("mono", 0.0f);
    s.go (0);
    check (s.all ("pelo_tone") == "30 80 - -" && s.all ("pelo_on") == "0 1 - -", "each has its own knobs and switches: " + s.all ("pelo_tone"));
    checkNear (s.get ("gate"), -65.0, 0.01, "and gate");
    checkNear (s.get ("transpose"), 0.0, 0.01, "and transpose");
    checkNear (s.get ("output"), 0.0, 0.01, "and output level");
    check (std::abs (s.get ("input") - 6.0f) < 0.001f && s.get ("mono") < 0.5f, "input level and mono are the same in all");
    s.go (1);
    checkNear (s.get ("pelo_tone"), 80.0, 0.001, "it is still there");

    // A DAW turns the parameter.
    auto& parameter = *s.plugin.params.getParameter (Scenes::parameterID);
    parameter.setValueNotifyingHost (0.0f);
    scenes.refresh();
    check (scenes.getCurrent() == 0 && s.all ("pelo_tone") == "30 80 - -", "the DAW can choose");
    parameter.setValueNotifyingHost (1.0f);
    scenes.refresh();
    check (scenes.getCurrent() == 3, "the last one too");
    s.go (0);

    // Names and copies
    scenes.setName (1, "  Lead ");
    check (scenes.getName (1) == "Lead", "has a name");
    scenes.copy (1, 2);
    check (s.all ("pelo_tone") == "30 80 80 -", "copies to one that is not heard");
    scenes.copy (1, 0);
    checkNear (s.get ("pelo_tone"), 80.0, 0.001, "copies to the one that is heard");

    // Back to the preset, which has one scene
    s.plugin.presets.resetScene (0);
    checkNear (s.get ("pelo_tone"), 50.0, 0.5, "the first scene as in the preset");
    s.plugin.presets.resetScene (1);
    s.plugin.presets.resetScene (2);
    check (! scenes.areUsed() && scenes.getName (1).isEmpty() && ! s.plugin.presets.isModified(), "everything as in the preset");
    s.go (2);
    s.turn ("pelo_tone", 5.0f);
    s.plugin.presets.resetScene (2);
    check (scenes.getCurrent() == 2 && ! scenes.isUsed (2) && s.get ("pelo_tone") > 40.0f, "also the one that is heard");
}

void parts()
{
    Sounds s;
    s.plugin.setBoard ({ "aperto", AmpRig::id });
    s.go (1);
    s.turn ("aperto_on", 0.0f);
    s.go (2);
    s.turn ("aperto_boost", 5.0f);
    s.go (0);
    s.turn ("crista_gain", 70.0f);
    s.turn ("crista_on", 1.0f);
    s.plugin.setBoard ({ "crista", "aperto", AmpRig::id });
    check (s.all ("crista_on") == "1 1 1 -" && s.all ("crista_gain") == "70 70 70 -", "a new pedal is the same in all scenes");
    s.go (1);
    s.turn ("crista_on", 0.0f);
    check (s.all ("crista_on") == "1 0 1 -", "until it is changed in one");
    s.plugin.setBoard ({ "aperto", "crista", AmpRig::id });
    check (s.all ("crista_on") == "1 0 1 -", "another order changes no scene");

    // A clean and a lead amp
    s.go (0);
    s.turn ("amp2_banco_2c_volume", 33.0f);
    s.plugin.setAmp (1, "banco_2c");
    check (s.all ("amp2_on") == "1 1 1 -" && s.all ("amp2_banco_2c_volume") == "33 33 33 -", "so is a new amp");
    check (s.all ("amp1_pan") == "-100 -100 -100 -" && s.all ("amp2_pan") == "100 100 100 -", "they play left and right in all scenes");
    s.turn ("amp2_on", 0.0f);
    s.go (1);
    s.turn ("amp1_on", 0.0f);
    s.go (0);
    check (s.all ("amp1_on") == "1 0 1 -" && s.all ("amp2_on") == "0 1 1 -", "one scene for each");
    s.plugin.setAmp (1, "voz_30");
    check (s.all ("amp2_on") == "0 1 1 -", "another amp in the same place does not change that");
    s.plugin.setAmp (1, {});
    check (s.all ("amp1_pan") == "0 0 0 -", "one that is left goes back to the middle");
}

void undoing()
{
    Sounds s;
    auto& history = s.plugin.history;
    s.turn ("pelo_tone", 10.0f);
    s.go (1);
    check (history.getUndoText() == "Pelo Tone", "going to a scene is no step: " + history.getUndoText());
    s.turn ("pelo_tone", 90.0f);
    check (history.getUndoText() == "Pelo Tone in scene 2", "names the scene: " + history.getUndoText());
    s.go (2);
    s.turn ("pelo_sustain", 5.0f);
    s.go (0);
    check (s.all ("pelo_tone") == "10 90 90 -", "three scenes: " + s.all ("pelo_tone"));

    history.undo();
    check (s.plugin.scenes.getCurrent() == 2 && s.get ("pelo_sustain") > 50.0f, "undo goes to the scene of the step");
    history.undo();
    check (s.plugin.scenes.getCurrent() == 1 && juce::exactlyEqual (s.get ("pelo_tone"), 10.0f), "and to the one before");
    history.undo();
    check (s.plugin.scenes.getCurrent() == 0 && ! history.canUndo(), "up to the start");
    history.redo();
    history.redo();
    history.redo();
    check (s.plugin.scenes.getCurrent() == 2 && s.all ("pelo_tone") == "10 90 90 -", "redo brings everything back: " + s.all ("pelo_tone"));

    s.plugin.scenes.copy (0, 1);
    history.update();
    check (s.all ("pelo_tone") == "10 10 90 -", "a copy over another scene");
    history.undo();
    check (s.all ("pelo_tone") == "10 90 90 -", "can be undone: " + s.all ("pelo_tone"));
    s.plugin.scenes.setName (0, "Clean");
    history.update();
    history.undo();
    check (s.plugin.scenes.getName (0).isEmpty(), "so can a name");

    // A preset has scenes of its own.
    const auto before = s.all ("pelo_tone");
    s.plugin.presets.load (*s.plugin.presets.find ("Djent Machine"));
    history.update();
    check (s.plugin.scenes.getCurrent() == 0 && ! s.plugin.scenes.areUsed() && ! s.plugin.presets.isModified(), "a preset starts with its first scene");
    history.undo();
    check (s.plugin.scenes.getCurrent() == 2 && s.all ("pelo_tone") == before, "undo brings back all scenes: " + s.all ("pelo_tone"));
    history.redo();
    check (! s.plugin.scenes.areUsed(), "and redo the preset");
    history.undo();

    // A and B, each with all scenes
    s.go (1);
    history.switchSide();
    s.turn ("pelo_tone", 40.0f);
    s.go (0);
    s.turn ("pelo_tone", 45.0f);
    check (s.all ("pelo_tone") == "45 40 90 -", "B is changed: " + s.all ("pelo_tone"));
    history.switchSide();
    check (s.plugin.scenes.getCurrent() == 0 && s.all ("pelo_tone") == "10 90 90 -", "A is not, and the same scene is heard: " + s.all ("pelo_tone"));
    s.go (2);
    history.switchSide();
    check (s.plugin.scenes.getCurrent() == 2 && s.all ("pelo_tone") == "45 40 90 -", "and back in another scene: " + s.all ("pelo_tone"));
    history.undo();
    check (s.all ("pelo_tone") == "10 90 90 -", "undo changes sides too: " + s.all ("pelo_tone"));
}

void saving()
{
    const TemporaryFolder place;
    Sounds s (place.folder);
    s.turn ("pelo_tone", 10.0f);
    s.go (2);
    s.turn ("pelo_tone", 90.0f);
    s.turn ("neblina_on", 1.0f);
    s.plugin.scenes.setName (2, "Solo & more");
    s.plugin.scenes.setName (0, "Verse");
    check (s.plugin.presets.save ("Song", false).wasOk() && ! s.plugin.presets.isModified(), "saves a preset");
    const auto file = place.folder.getChildFile ("Song.barulheira");

    // An older version plays the first scene, whichever was heard while saving.
    const auto xml = juce::parseXML (file);
    check (juce::exactlyEqual (xml->getChildByAttribute ("id", "pelo_tone")->getDoubleAttribute ("value"), 10.0), "outside of scenes is the first one");
    check (xml->getChildByName ("Scene") != nullptr, "scenes are saved");
    auto withoutScenes = *xml;
    withoutScenes.deleteAllChildElementsWithTagName ("Scene");
    const auto all = xml->toString().length(), rest = withoutScenes.toString().length();
    check (all - rest < rest / 20, "scenes only keep what is different: " + juce::String (all - rest) + " of " + juce::String (all) + " letters");

    s.turn ("pelo_tone", 80.0f);
    check (s.plugin.presets.isModified(), "a change in a scene is one of the preset");
    s.go (0);
    check (s.plugin.presets.isModified(), "seen from every scene");
    s.plugin.presets.resetScene (2);
    check (! s.plugin.presets.isModified() && s.all ("pelo_tone") == "10 - 90 -", "and can be taken back");
    s.go (1);
    check (! s.plugin.presets.isModified(), "a look at an unused scene is no change");
    s.turn ("pelo_tone", 11.0f);
    check (s.plugin.presets.isModified(), "using it is one");

    const auto isTheSame = [] (Sounds& other, const juce::String& where)
    {
        check (other.all ("pelo_tone") == "10 - 90 -" && other.all ("neblina_on") == "0 - 1 -", where + " has the scenes: " + other.all ("pelo_tone"));
        check (other.plugin.scenes.getName (0) == "Verse" && other.plugin.scenes.getName (2) == "Solo & more", where + " has their names");
        check (! other.plugin.presets.isModified(), where + " is as it was saved");
    };

    Sounds second (place.folder);
    second.go (3);
    check (second.plugin.presets.load (*second.plugin.presets.find ("Song")).wasOk() && second.plugin.scenes.getCurrent() == 0, "loads it");
    isTheSame (second, "the preset");

    // In a project
    second.go (2);
    const auto project = second.save();
    Sounds third (place.folder);
    third.go (1);
    third.turn ("pelo_tone", 1.0f);
    third.restore (project);
    third.plugin.scenes.refresh();
    check (third.plugin.scenes.getCurrent() == 2 && juce::exactlyEqual (third.get ("pelo_tone"), 90.0f), "a project opens in the same scene");
    isTheSame (third, "the project");
    third.go (0);
    isTheSame (third, "the project in another scene");

    // One from before there were scenes
    auto old = juce::AudioProcessor::getXmlFromBinary (project.getData(), (int) project.getSize());
    for (const auto* name : { "scenes", "echoesRingOn" })
        old->removeAttribute (name);
    old->removeChildElement (old->getChildByAttribute ("id", "scene"), true);
    juce::MemoryBlock before;
    juce::AudioProcessor::copyXmlToBinary (*old, before);
    third.restore (before);
    third.plugin.scenes.refresh();
    check (third.plugin.scenes.getCurrent() == 0 && ! third.plugin.scenes.areUsed() && juce::exactlyEqual (third.get ("pelo_tone"), 90.0f), "an old project has one scene");
    check (second.plugin.doEchoesRingOn() && ! third.plugin.doEchoesRingOn(), "and its echoes stop as they did");
    AppRig app ({}, 48000.0, 512, {});
    app.plugin.setStateInformation (before.getData(), (int) before.getSize());
    check (app.plugin.doEchoesRingOn(), "in the app they always ring on");

    // Damaged
    old->setAttribute ("scenes", "{\"scenes\":[{\"values\":3},{\"values\":{\"pelo_tone\":\"x\",\"pelo_volume\":1e300,\"nothing\":1}}]}");
    old->setAttribute ("echoesRingOn", "1");
    juce::AudioProcessor::copyXmlToBinary (*old, before);
    third.restore (before);
    check (third.plugin.scenes.isUsed (1) && std::isfinite (third.valueIn (1, "pelo_volume")) && third.valueIn (1, "pelo_volume") <= 100.0f && third.plugin.doEchoesRingOn(), "nonsense does no harm");
}

void logic (double)
{
    choosing();
    parts();
    undoing();
    saving();
}

//==============================================================================
float loudest (const Buffer& audio, double rate, double from, double to)
{
    return audio.getMagnitude ((int) (from * rate), (int) ((to - from) * rate));
}

/** A tone of half a second into an echo, which is switched off right after it. "Before" is what happens just before that. */
Buffer ring (const juce::String& pedal, double rate, const Settings& settings, bool ringsOn, double seconds, const Settings& before = {})
{
    Rig rig (pedal, rate, 2, 256, settings);
    rig.plugin.setEchoesRingOn (ringsOn);
    rig.plugin.prepareToPlay (rate, 256);
    Buffer audio (2, (int) (seconds * rate));
    audio.clear();
    const auto tone = sine (rate, 2, 0.5, 440.0, -12.0);
    for (int ch = 0; ch < 2; ++ch)
        audio.copyFrom (ch, 0, tone, ch, 0, tone.getNumSamples());

    const auto off = (int) (0.52 * rate) / 256 * 256, shortly = (int) (0.4 * rate) / 256 * 256;
    rig.run (audio, 0, shortly);
    rig.apply (before);
    rig.run (audio, shortly, off);
    rig.apply ({ { "on", 0.0f } });
    rig.run (audio, off);
    return audio;
}

void echoes (double rate)
{
    const std::vector<std::tuple<juce::String, Settings, double>> pedals {       // and when they have to be gone
        { "saudade", { { "blend", 60.0f }, { "delay", 50.0f }, { "feedback", 45.0f } }, 12.0 },
        { "orbita",  { { "instrument", 30.0f }, { "level", 1.0f }, { "mode", 7.0f }, { "echo", 80.0f }, { "intensity", 35.0f }, { "reverb", 60.0f } }, 18.0 },
        { "vaivem",  { { "volume", 15.0f }, { "delay", 60.0f }, { "sustain", 40.0f } }, 18.0 },
        { "beira",   { { "delay", 30.0f }, { "balance", 60.0f }, { "feedback", 35.0f } }, 18.0 },
        { "repete",  { { "level", 80.0f }, { "time", 30.0f }, { "feedback", 35.0f } }, 20.0 },
        { "lembra", { { "delay", 45.0f }, { "feedback", 40.0f } }, 18.0 },
        { "nuvens",  { { "mode", 2.0f }, { "position", 30.0f }, { "blend", 70.0f }, { "feedback", 30.0f } }, 18.0 },
        { "neblina", { { "mix", 70.0f }, { "decay", 45.0f } }, 12.0 },
        { "feitio",  { { "mix", 60.0f }, { "wet_mode", 1.0f }, { "time", 40.0f } }, 18.0 } };

    for (const auto& [pedal, settings, end] : pedals)
    {
        const auto on = ring (pedal, rate, settings, true, 20.0), off = ring (pedal, rate, settings, false, 1.0);
        check (loudest (on, rate, 0.56, 0.96) > 0.003f, pedal + " rings on, " + juce::String (juce::Decibels::gainToDecibels (loudest (on, rate, 0.56, 0.96)), 1) + " dB" + at (rate));
        check (loudest (off, rate, 0.56, 0.96) <= 0.0f, pedal + " stops at once if wanted" + at (rate));
        check (loudest (on, rate, end, 20.0) <= 0.0f, pedal + " is silent in the end" + at (rate));
    }

    // Echoes that would never end are faded out in two seconds.
    for (const auto& [pedal, settings, before] : std::vector<std::tuple<juce::String, Settings, Settings>> {
             { "saudade", { { "blend", 60.0f }, { "delay", 40.0f }, { "feedback", 100.0f } }, {} }, { "orbita", { { "echo", 80.0f }, { "intensity", 100.0f } }, {} }, { "vaivem", { { "volume", 60.0f }, { "sustain", 100.0f } }, {} },
             { "beira", { { "delay", 30.0f }, { "balance", 60.0f }, { "feedback", 100.0f } }, {} }, { "beira", { { "delay", 30.0f }, { "balance", 60.0f } }, { { "hold", 1.0f } } },
             { "repete", { { "level", 80.0f }, { "time", 30.0f }, { "feedback", 100.0f } }, {} },
             { "lembra", { { "delay", 45.0f }, { "feedback", 100.0f } }, {} }, { "lembra", { { "delay", 45.0f } }, { { "type", 9.0f } } },
             { "nuvens", { { "position", 10.0f }, { "density", 90.0f }, { "blend", 80.0f } }, { { "freeze", 1.0f } } },
             { "feitio", { { "mix", 60.0f }, { "wet_mode", 1.0f }, { "time", 20.0f } }, { { "freeze", 1.0f } } },
             { "feitio", { { "mix", 60.0f }, { "wet_on", 0.0f } }, { { "loop_on", 1.0f } } } })
    {
        const auto audio = ring (pedal, rate, settings, true, 5.0, before);
        check (loudest (audio, rate, 0.6, 1.2) > 0.001f && loudest (audio, rate, 2.6, 5.0) <= 0.0f, pedal + " without an end fades out, " + juce::String (juce::Decibels::gainToDecibels (loudest (audio, rate, 0.6, 1.2)), 1) + " dB" + at (rate));
    }

    // While it is off, the guitar goes past the pedal unchanged, and nothing jumps.
    for (const auto& [pedal, settings, end] : pedals)
    {
        juce::ignoreUnused (end);
        Rig rig (pedal, rate, 2, 256, with (settings, { { "on", 0.0f } }));
        const auto input = sine (rate, 2, 2.0, 220.0, -12.0);
        Buffer audio;
        audio.makeCopyOf (input);
        const auto part = (int) (0.3 * rate) / 256 * 256, delay = rig.plugin.getLatencySamples();
        rig.run (audio, 0, part);
        const Buffer early (audio.getArrayOfWritePointers(), 2, delay, part - delay);
        check (maxDifference (early, Buffer (const_cast<float* const*> (input.getArrayOfReadPointers()), 2, 0, part - delay)) <= 0.0, pedal + " that was never on lets everything pass" + at (rate));

        for (int i = 1; i < 6; ++i)
        {
            rig.apply ({ { "on", i % 2 == 1 ? 1.0f : 0.0f } });
            rig.run (audio, i * part, (i + 1) * part);
        }

        const auto steps = maxStep (audio, 0, 6 * part), limit = 1.6 * juce::MathConstants<double>::twoPi * 220.0 / rate * 0.5 + 0.6 / (0.010 * rate);
        check (steps < limit, pedal + " does not click, step " + juce::String (steps, 4) + ", limit " + juce::String (limit, 4) + at (rate));
    }
}

/** From one scene to another in the middle of a tone, with another amp, other pedals and other knobs. */
void switching (double rate)
{
    Rig rig ({}, rate, 2, 64, { { "mono", 1.0f } });
    auto& plugin = rig.plugin;
    plugin.setBoard ({ "crista", AmpRig::id, "saudade", "neblina" }, { AmpRig::Choice { "fenda_dupla", {}, nullptr }, AmpRig::Choice { "marechal_800_2203", {}, nullptr } });
    rig.apply ({ { "mono", 0.0f }, { "amp2_on", 0.0f }, { "neblina_on", 1.0f }, { "neblina_mix", 60.0f }, { "output", -6.0f } });
    plugin.prepareToPlay (rate, 64);
    plugin.scenes.go (1);
    rig.apply ({ { "amp1_on", 0.0f }, { "amp2_on", 1.0f }, { "crista_on", 1.0f }, { "neblina_on", 0.0f }, { "saudade_on", 1.0f }, { "output", -20.0f } });
    plugin.scenes.go (0);

    auto audio = sine (rate, 2, 3.0, 110.0, -20.0);
    const auto part = (int) (0.5 * rate) / 64 * 64;
    juce::MidiBuffer midi;
    AllocationCounter::count = 0;

    for (int i = 0; i < 6; ++i)
    {
        plugin.scenes.go (i % 2);

        for (int start = i * part; start < (i + 1) * part; start += 64)
        {
            Buffer block (audio.getArrayOfWritePointers(), 2, start, 64);
            AllocationCounter::active = true;
            plugin.processBlock (block, midi);
            AllocationCounter::active = false;
        }
    }

    check (AllocationCounter::count == 0, "the audio thread needs no memory for a scene" + at (rate));
    check (barulheira::isFinite (audio), "scenes keep the sound finite" + at (rate));

    for (int i = 1; i < 6; ++i)
    {
        const auto steady = juce::jmax (maxStep (audio, (i - 1) * part + part / 2, i * part), maxStep (audio, i * part + part / 2, (i + 1) * part));
        const auto changed = maxStep (audio, i * part - 1, i * part + (int) (0.1 * rate));
        const auto level = juce::jmax (audio.getMagnitude (i * part - part / 2, part / 2), audio.getMagnitude (i * part + part / 2, part / 2));
        check (changed <= 2.5 * steady + 2.0 * level / (0.010 * rate), "change " + juce::String (i) + " does not click, step " + juce::String (changed, 5) + ", steady " + juce::String (steady, 5) + ", level " + juce::String (level, 3) + at (rate));
    }
}

void sound (double rate)
{
    switching (rate);
    echoes (rate);
}
}

std::vector<TestGroup> sceneTests()
{
    return { { "Scenes", {}, logic }, { "Echoes", rates, sound } };
}
