// Everything in the top strip: levels, gate, doubler, meters, tuner and presets.

#include "Testing.h"
#include "dsp/PitchDetector.h"

namespace
{
juce::String at (double rate)       { return " at " + juce::String (rate); }

/** The strip alone: an empty board. */
struct StripRig : Rig
{
    StripRig (double rate, int channels, int block, const Settings& settings) : Rig ({}, rate, channels, block, settings)
    {
        plugin.setBoard ({});
        plugin.prepareToPlay (rate, block);
    }
};

double rmsDb (const Buffer& b, double from, double to, double rate, int ch = 0)
{
    return juce::Decibels::gainToDecibels ((double) b.getRMSLevel (ch, (int) (from * rate), (int) ((to - from) * rate)), -200.0);
}

//==============================================================================
void levels (double rate)
{
    for (const auto* id : { "input", "output" })
    {
        for (const auto db : { -24.0f, 0.0f, 24.0f })
        {
            StripRig rig (rate, 2, 128, { { id, db } });
            auto audio = sine (rate, 2, 0.5, 997.0, -30.0);
            rig.run (audio);
            checkNear (analyse (audio, rate, 997.0, 0.3).levelDb, -30.0 + db, 0.01, juce::String (id) + " level " + juce::String (db) + " dB" + at (rate));
        }
    }

    StripRig rig (rate, 2, 128, { { "input", 6.0f }, { "output", -12.0f } });
    auto audio = sine (rate, 2, 0.5, 997.0, -20.0);
    rig.plugin.inputMeter.take();
    rig.run (audio);
    checkNear (juce::Decibels::gainToDecibels (rig.plugin.inputMeter.take()), -14.0, 0.1, "input meter" + at (rate));
    checkNear (juce::Decibels::gainToDecibels (rig.plugin.outputMeter.take()), -26.0, 0.1, "output meter" + at (rate));
    check (rig.plugin.inputMeter.take() <= 0.0f, "meters start over after reading" + at (rate));
}

void monoAndStereo (double rate)
{
    const auto input = noise (2, 8192, 0.5f);

    StripRig mono (rate, 2, 128, { { "mono", 1.0f } });
    auto audio = input;
    mono.run (audio);
    check (maxDifference (Buffer (audio.getArrayOfWritePointers(), 1, 8192), Buffer (const_cast<float**> (input.getArrayOfReadPointers()), 1, 8192)) < 1.0e-7
               && maxDifference (Buffer (audio.getArrayOfWritePointers(), 1, 8192), Buffer (audio.getArrayOfWritePointers() + 1, 1, 8192)) <= 0.0,
           "mono plays the left input on both sides" + at (rate));

    StripRig stereo (rate, 2, 128, { { "mono", 0.0f } });
    audio = input;
    stereo.run (audio);
    check (maxDifference (audio, input) < 1.0e-7, "stereo leaves both sides alone" + at (rate));
}

void doubler (double rate)
{
    const auto input = noise (2, (int) (0.3 * rate), 0.5f);

    for (const auto ms : { 1.0f, 12.0f, 30.0f })
    {
        StripRig rig (rate, 2, 100, { { "doubler_on", 1.0f }, { "doubler", ms } });
        auto audio = input;
        rig.run (audio);
        const auto delay = juce::roundToInt (0.001 * ms * rate), rest = audio.getNumSamples() - delay;
        auto* in = const_cast<float**> (input.getArrayOfReadPointers());
        check (maxDifference (Buffer (audio.getArrayOfWritePointers(), 1, audio.getNumSamples()), Buffer (in, 1, audio.getNumSamples())) < 1.0e-7,
               "doubler leaves the left side alone" + at (rate));
        check (maxDifference (Buffer (audio.getArrayOfWritePointers() + 1, 1, delay, rest), Buffer (in, 1, 0, rest)) < 1.0e-7,
               "right side comes " + juce::String (ms) + " ms later" + at (rate));
        check (rig.plugin.getLatencySamples() == 0, "doubler reports no delay, left is on time" + at (rate));
    }

    // Switching it and turning the knob, in the middle of a tone.
    StripRig rig (rate, 2, 64, { { "doubler_on", 0.0f }, { "doubler", 7.0f } });
    auto audio = sine (rate, 2, 1.0, 110.0, -12.0);
    const auto quarter = audio.getNumSamples() / 4 / 64 * 64;
    rig.run (audio, 0, quarter);
    rig.apply ({ { "doubler_on", 1.0f } });
    rig.run (audio, quarter, 2 * quarter);
    rig.apply ({ { "doubler", 23.0f } });
    rig.run (audio, 2 * quarter, 3 * quarter);
    rig.apply ({ { "doubler_on", 0.0f } });
    rig.run (audio, 3 * quarter);
    const Buffer right (audio.getArrayOfWritePointers() + 1, 1, audio.getNumSamples());
    const auto steady = maxStep (right, 1, quarter), limit = steady + 0.5 / (0.020 * rate);
    check (maxStep (right, quarter, audio.getNumSamples()) <= limit, "doubler does not click" + at (rate));
}

void gate (double rate)
{
    // A note until 0.5 s, then hiss at -72 dB.
    const auto play = [rate] (const Settings& settings)
    {
        StripRig rig (rate, 1, 64, settings);
        auto audio = noise (1, (int) (1.5 * rate), 0.0003f);
        audio.addFrom (0, 0, sine (rate, 1, 0.5, 196.0, -15.0), 0, 0, (int) (0.5 * rate));
        rig.run (audio);
        return audio;
    };

    const auto off = play ({ { "gate_on", 0.0f }, { "gate", -60.0f } }), on = play ({ { "gate_on", 1.0f }, { "gate", -60.0f } }), low = play ({ { "gate_on", 1.0f }, { "gate", -90.0f } });
    check (rmsDb (off, 1.2, 1.5, rate) > -80.0, "gate off lets hiss through" + at (rate));
    check (rmsDb (on, 1.2, 1.5, rate) < -120.0, "gate silences hiss, " + juce::String (rmsDb (on, 1.2, 1.5, rate), 1) + " dB" + at (rate));
    checkNear (rmsDb (on, 0.1, 0.5, rate), rmsDb (off, 0.1, 0.5, rate), 0.01, "gate leaves the note alone" + at (rate));
    checkNear (rmsDb (low, 1.2, 1.5, rate), rmsDb (off, 1.2, 1.5, rate), 0.1, "a low threshold lets hiss through" + at (rate));
}

/** While the tuner is open the plugin is silent, and the tuner gets every sample of the input. */
void tunerFeed (double rate)
{
    StripRig rig (rate, 2, 128, {});
    auto audio = noise (2, 12800, 0.3f);
    const auto input = audio;
    rig.plugin.tuner.open = true;
    rig.run (audio);
    const auto faded = juce::jmin (6400, (int) (0.011 * rate) + 128);
    check (audio.getMagnitude (faded, 12800 - faded) <= 0.0f, "silent while the tuner is open" + at (rate));

    std::vector<float> heard (20000);
    const auto count = rig.plugin.tuner.pull (heard.data(), (int) heard.size());
    check (count == 12800 && maxDifference (Buffer (std::array { heard.data() }.data(), 1, 12800), Buffer (const_cast<float**> (input.getArrayOfReadPointers()), 1, 12800)) < 1.0e-7,
           "the tuner hears the input" + at (rate));

    rig.plugin.tuner.open = false;
    audio = noise (2, 12800, 0.3f);
    rig.run (audio);
    check (audio.getRMSLevel (0, 6400, 6400) > 0.1f && rig.plugin.tuner.pull (heard.data(), 100) == 0, "sound is back after closing the tuner" + at (rate));
}

void stripChecks (double rate)
{
    levels (rate);
    monoAndStereo (rate);
    doubler (rate);
    gate (rate);
    tunerFeed (rate);
}

//==============================================================================
void tunerChecks (double rate)
{
    barulheira::dsp::PitchDetector detector;

    // How strong the 1st, 2nd, 3rd... harmonic are. A picked low string often has a weak fundamental.
    const std::vector<std::pair<juce::String, std::vector<double>>> sounds {
        { "pure", { 1.0 } }, { "string", { 1.0, 0.8, 0.5, 0.35, 0.2, 0.1 } }, { "weak fundamental", { 0.15, 1.0, 0.7, 0.5, 0.3 } } };

    auto worst = 0.0;
    juce::Random random (5);

    for (const auto& [sound, harmonics] : sounds)
    {
        for (const auto hz : { 30.87, 41.2, 55.3, 73.42, 82.41, 98.0, 110.9, 146.83, 196.0, 246.94, 329.63, 440.0, 659.26, 880.0, 1046.5, 1318.5 })
        {
            detector.prepare (rate);
            std::vector<float> samples ((size_t) (0.5 * rate));

            for (size_t i = 0; i < samples.size(); ++i)
            {
                const auto t = (double) i / rate;
                auto x = 0.0003 * (random.nextDouble() - 0.5);

                for (size_t h = 0; h < harmonics.size(); ++h)
                    x += 0.1 * harmonics[h] * std::sin (juce::MathConstants<double>::twoPi * hz * (double) (h + 1) * t + (double) h) * std::exp (-2.0 * t);

                samples[i] = (float) x;
            }

            detector.push (samples.data(), (int) samples.size());
            const auto pitch = detector.detect();
            const auto cents = pitch ? 1200.0 * std::log2 (pitch->hz / hz) : 9999.0;
            worst = juce::jmax (worst, std::abs (cents));
            check (std::abs (cents) < 1.0, "tuner finds " + juce::String (hz) + " Hz, " + sound + ", error " + juce::String (cents, 2) + " cents" + at (rate));
        }
    }

    std::cout << "tuner: largest error " << juce::String (worst, 2) << " cents" << at (rate) << std::endl;

    detector.prepare (rate);
    const Buffer silence = noise (1, (int) rate / 2, 0.00005f), hiss = noise (1, (int) rate / 2, 0.1f);
    detector.push (silence.getReadPointer (0), silence.getNumSamples());
    check (! detector.detect(), "tuner shows nothing for silence" + at (rate));
    detector.push (hiss.getReadPointer (0), hiss.getNumSamples());
    check (! detector.detect(), "tuner shows nothing for noise" + at (rate));

    using View = barulheira::TunerView;
    const auto low = View::noteFor (30.8677, 440.0), sharp = View::noteFor (445.0, 440.0), other = View::noteFor (443.0, 443.0);
    check (low.name == "B" && low.octave == 0 && std::abs (low.cents) < 0.1, "30.87 Hz is a low B");
    check (sharp.name == "A" && sharp.octave == 4, "445 Hz is an A");
    checkNear (sharp.cents, 19.56, 0.1, "445 Hz is sharp");
    checkNear (other.cents, 0.0, 0.001, "the reference moves the scale");
}

//==============================================================================
/** A slip in one of the files would otherwise only be a sound that is not what it should be. */
void factoryFiles (barulheira::Plugin& plugin)
{
    for (const auto& file : juce::File (TEST_FOLDER).getSiblingFile ("presets").findChildFiles (juce::File::findFiles, false, "*.json"))
    {
        const auto json = juce::JSON::parse (file);
        check (json["folder"].toString() == file.getFileNameWithoutExtension(), file.getFileName() + " has the name of its folder");

        for (const auto& preset : *json["presets"].getArray())
        {
            const auto name = "factory preset " + preset["name"].toString();
            const auto board = juce::StringArray::fromTokens (preset["board"].toString(), ",", {});
            plugin.setBoard (board, barulheira::AmpRig::ofNewProject());
            check (plugin.getBoard().getOrder() == barulheira::Board::withAmps (board), name + " only has pedals that exist");
            check (board.contains ("amps") == (preset["amps"].size() > 0), name + " has the amps in the row if there are any");

            for (int i = 0; i < preset["amps"].size(); ++i)
                check (barulheira::findAmpType (preset["amps"][i]["amp"].toString()) != nullptr && barulheira::findCabType (preset["amps"][i]["cab"].toString()) != nullptr, name + " has amps and cabinets that exist");

            for (const auto& value : preset["values"].getDynamicObject()->getProperties())
            {
                const auto id = value.name.toString();
                const auto* parameter = plugin.params.getParameter (id);
                check (parameter != nullptr, name + ": there is a knob " + id);
                if (parameter == nullptr)
                    continue;

                const auto& range = parameter->getNormalisableRange();
                check ((float) value.value >= range.start && (float) value.value <= range.end, name + ": " + id + " is in its range");

                // Knobs of what is not there would do nothing.
                const auto owner = id.upToFirstOccurrenceOf ("_", false, false);
                const auto slot = owner == "amp1" ? 0 : owner == "amp2" ? 1 : -1;
                if (slot >= 0)
                {
                    const auto rest = id.fromFirstOccurrenceOf ("_", false, false);
                    check (slot < preset["amps"].size() && (! rest.containsChar ('_') || rest.startsWith (preset["amps"][slot]["amp"].toString() + "_")), name + ": " + id + " belongs to an amp of it");
                }
                else if (barulheira::Board::everyPedal().contains (owner))
                    check (board.contains (owner), name + ": " + id + " belongs to a pedal of it");
            }
        }
    }
}

void presetChecks (double)
{
    const auto folder = juce::File::createTempFile ("barulheira-presets");
    const auto elsewhere = juce::File::createTempFile ("barulheira-other");
    folder.createDirectory();
    elsewhere.createDirectory();

    {
        barulheira::Plugin plugin (folder);
        auto& presets = plugin.presets;
        const auto value = [&plugin] (const juce::String& id) { return plugin.params.getRawParameterValue (id)->load(); };
        const auto set = [&plugin] (const juce::String& id, float v)
        {
            auto* p = plugin.params.getParameter (id);
            p->setValueNotifyingHost (p->convertTo0to1 (v));
        };
        const auto load = [&presets] (const juce::String& name) { return presets.load (*presets.find (name)); };

        // Factory presets
        const auto factory = presets.getEntries();
        check (factory.size() == 201 && factory.front().path() == "Default", "Default and 200 factory presets");
        juce::StringArray names, folders;

        for (const auto& entry : factory)
        {
            names.addIfNotAlreadyThere (entry.name, true);
            folders.addIfNotAlreadyThere (entry.folder);
            check (entry.name == presets.legalName (entry.name) && (entry.folder.isEmpty() || entry.genre.isNotEmpty()), "factory preset " + entry.name + " has a usable name and a genre");
        }

        check (names.size() == (int) factory.size(), "every name is there once");
        check (folders.joinIntoString (",") == ",Clean,Dirty,Rhythm,Heavy,Lead,Ambient,Weird,Bass,Pedals Only", "the folders have their order: " + folders.joinIntoString (","));
        factoryFiles (plugin);

        for (const auto& entry : factory)
        {
            check (presets.load (entry).wasOk() && ! presets.isModified() && presets.getCurrentName() == entry.name, "factory preset " + entry.name + " loads");
            check (! plugin.getBoard().getOrder().isEmpty(), "factory preset " + entry.name + " has pedals");
            check (presets.save (entry.name, true).failed() && presets.remove (entry).failed(), "factory preset " + entry.name + " is protected");
        }

        // Save, change, load
        load ("Default");
        set ("pelo_sustain", 91.0f);
        set ("input", 7.0f);
        set ("mono", 0.0f);
        check (presets.isModified(), "a turned knob marks the preset as changed");
        plugin.setBoard ({ "pelo", "aperto" });
        check (presets.save ("  Mein Ton / 1 ", false).wasOk(), "saves");
        const auto name = presets.getCurrentName();
        check (name == "Mein Ton  1" && folder.getChildFile (name + ".barulheira").existsAsFile() && ! presets.isModified(), "saved under a legal file name: " + name);
        check (presets.save (name, false).failed(), "does not overwrite without asking");

        load ("Default");
        checkNear (value ("pelo_sustain"), 60.0, 0.01, "loading another preset resets knobs");
        checkNear (value ("input"), 7.0, 0.01, "presets leave the input level alone");
        check (value ("mono") < 0.5f, "presets leave mono/stereo alone");
        set ("input", -3.0f);
        check (load (name).wasOk(), "loads again");
        checkNear (value ("pelo_sustain"), 91.0, 0.01, "loads the saved knob");
        checkNear (value ("input"), -3.0, 0.01, "loading leaves the input level alone");
        check (plugin.getBoard().getOrder() == juce::StringArray { "pelo", "aperto" }, "loads the saved order");
        plugin.setBoard ({ "pelo" });
        check (presets.isModified(), "a changed board marks the preset as changed");

        // Amps are part of a preset, and an old one has none
        using barulheira::AmpRig;
        load ("Default");
        check (plugin.getAmps().get() == AmpRig::ofNewProject(), "Default has one amp");
        plugin.setAmp (1, "marechal_800_2203");
        check (presets.isModified(), "another amp marks the preset as changed");
        set ("amp2_marechal_800_2203_gain", 12.0f);
        const auto two = plugin.getAmps().get();
        check (presets.save ("Two Amps", false).wasOk() && ! presets.isModified(), "saves amps");
        load ("Brute Riff");
        check (plugin.getAmps().isEmpty(), "a preset without amps takes them away");
        check (load ("Two Amps").wasOk() && plugin.getAmps().get() == two && ! presets.isModified(), "loads amps");
        checkNear (value ("amp2_marechal_800_2203_gain"), 12.0, 0.01, "with their knobs");

        // With two amps, mono or stereo is part of the sound.
        check (value ("mono") < 0.5f, "and stereo, as it was saved");
        check (juce::approximatelyEqual (value ("amp1_pan"), -100.0f) && juce::approximatelyEqual (value ("amp2_pan"), 100.0f), "and Pan");
        set ("mono", 1.0f);
        check (presets.isModified(), "mono marks a preset with two amps as changed");
        load ("Two Storms");
        check (value ("mono") < 0.5f && ! presets.isModified(), "a preset with two amps side by side switches to stereo");
        load ("Two Amps");
        plugin.setCab (1, {});
        check (presets.isModified(), "another cabinet marks the preset as changed");

        // An impulse response stays where it is. The preset only knows the way to it.
        const auto sound = elsewhere.getChildFile ("My Cab.wav");
        juce::File (TEST_FOLDER).getChildFile ("spice/marechal_800_2203_clean.wav").copyFileTo (sound);
        check (plugin.loadCabFile (1, sound).wasOk() && presets.save ("With File", false).wasOk(), "saves a preset with a file");
        check (folder.getChildFile ("With File.barulheira").getSize() < 40000, "without the sound of the file");
        load ("Default");
        check (load ("With File").wasOk() && plugin.getAmps().get()[1].getPath() == sound.getFullPathName(), "finds the file again");
        load ("Default");
        sound.deleteFile();
        const auto result = load ("With File");
        check (result.failed() && result.getErrorMessage().contains ("My Cab.wav") && plugin.getAmps().get()[1].cab == "v30_4x12", "tells when it is gone, and takes the usual cabinet");
        for (const auto* gone : { "Two Amps", "With File" })
            presets.remove (*presets.find (gone));

        // A project remembers its preset
        juce::MemoryBlock state;
        load (name);
        plugin.getStateInformation (state);
        barulheira::Plugin again (folder);
        again.setStateInformation (state.getData(), (int) state.getSize());
        check (again.presets.getCurrentName() == name && ! again.presets.isModified(), "a project knows its preset");

        // Folders
        check (presets.getFolders().isEmpty() && presets.createFolder (" Live / Set. ").wasOk() && presets.getFolders() == juce::StringArray { "Live  Set" }, "makes a folder with a legal name");
        check (presets.createFolder ("live  set").failed() && presets.createFolder ("..").failed() && presets.createFolder (" ").failed(), "refuses a folder that exists, and names that are none");
        presets.createFolder ("Another");
        check (presets.getFolders() == juce::StringArray { "Another", "Live  Set" }, "folders are in alphabetical order");
        load ("Default");
        set ("pelo_sustain", 12.0f);
        check (presets.save (name, false, "Live  Set").wasOk() && presets.getCurrentPath() == "Live  Set/" + name && presets.getCurrentName() == name && presets.getCurrentFolder() == "Live  Set", "the same name can be in another folder");
        check (presets.save (name, false, "Live  Set").failed() && presets.save ("Jazz Club Corner", true, "Live  Set").failed(), "but not twice in one, and not that of a factory preset");
        load (name);
        checkNear (value ("pelo_sustain"), 91.0, 0.01, "the name alone finds the one without a folder");
        load ("Live  Set/" + name);
        checkNear (value ("pelo_sustain"), 12.0, 0.01, "with the folder it finds the other");
        plugin.getStateInformation (state);
        again.setStateInformation (state.getData(), (int) state.getSize());
        check (again.presets.getCurrentPath() == "Live  Set/" + name && ! again.presets.isModified(), "a project knows the folder of its preset");
        check (presets.move (*presets.getCurrent(), {}).failed(), "does not move a preset over another");
        check (presets.move (*presets.getCurrent(), "Another").wasOk() && presets.getCurrentPath() == "Another/" + name && ! presets.isModified() && presets.find ("Another/" + name), "moves a preset");
        check (presets.move (*presets.find ("Glass Clean"), "Another").failed(), "a factory preset stays where it is");
        const auto all = presets.getEntries();
        check (all.back().path() == "Another/" + name && all[all.size() - 2].path() == name, "folders come last");
        check (presets.removeFolder ("Another").wasOk() && ! presets.getCurrent() && presets.isModified() && ! folder.getChildFile ("Another").exists(), "removes a folder with its presets");
        check (presets.removeFolder ("..").failed() && presets.removeFolder ("Clean").failed() && presets.removeFolder ({}).failed() && folder.isDirectory(), "only removes folders of its own");
        check (presets.removeFolder ("Live  Set").wasOk() && presets.getFolders().isEmpty(), "removes an empty folder");

        // Browsing goes round
        const auto count = (int) presets.getEntries().size();
        load ("Default");
        presets.step (-1);
        check (presets.getCurrentName() == name, "back from the first goes to the last");
        for (int i = 0; i < count; ++i)
            presets.step (1);
        check (presets.getCurrentName() == name, "stepping through all comes back");

        // Files from others
        const auto write = [&elsewhere] (const juce::String& fileName, const juce::String& text) { auto f = elsewhere.getChildFile (fileName); f.replaceWithText (text); return f; };
        check (presets.exportTo (elsewhere.getChildFile ("Shared")).wasOk() && elsewhere.getChildFile ("Shared.barulheira").existsAsFile(), "exports");
        load ("Default");
        check (presets.import (elsewhere.getChildFile ("Shared.barulheira")).wasOk() && presets.getCurrentName() == "Shared", "imports");
        checkNear (value ("pelo_sustain"), 91.0, 0.01, "imported preset sounds the same");
        check (presets.import (elsewhere.getChildFile ("Shared.barulheira")).wasOk() && presets.getCurrentName() == "Shared imported", "a second import gets its own name");

        check (presets.import (write ("Future.barulheira", "<BarulheiraPreset board='flanger,pelo'><Value id='pelo_tone' value='33'/><Value id='flanger_x' value='1'/>"
                                                           "<Value id='pelo_blend' value='nan'/><Value id='pelo_volume' value='99999'/></BarulheiraPreset>")).wasOk(), "loads a preset with an unknown pedal");
        check (plugin.getBoard().getOrder() == juce::StringArray { "pelo" }, "leaves the unknown pedal out");
        checkNear (value ("pelo_tone"), 33.0, 0.01, "keeps the known values");
        checkNear (value ("pelo_blend"), 100.0, 0.01, "ignores what is not a number");
        checkNear (value ("pelo_volume"), 100.0, 0.01, "limits values to the knob's range");

        check (presets.import (write ("Old.barulheira", "<BarulheiraPreset board='hairy'><Value id='hairy_tone' value='21'/></BarulheiraPreset>")).wasOk(), "loads a preset from before Pelo had its name");
        check (plugin.getBoard().getOrder() == juce::StringArray { "pelo" }, "puts Pelo on the board");
        checkNear (value ("pelo_tone"), 21.0, 0.01, "keeps its knobs");

        const auto before = value ("pelo_tone");
        const auto current = presets.getCurrentName();
        for (const auto* text : { "", "hello", "<Other/>", "<BarulheiraPreset board='aperto'><Value" })
            check (presets.import (write ("Broken.barulheira", text)).failed(), "refuses a damaged file");
        check (juce::exactlyEqual (before, value ("pelo_tone")) && presets.getCurrentName() == current && ! presets.find ("Broken"), "a damaged file changes nothing");
        check (presets.import (elsewhere.getChildFile ("missing.barulheira")).failed(), "refuses a missing file");

        // Deleted by hand while the plugin runs
        load (name);
        folder.getChildFile (name + ".barulheira").deleteFile();
        check (! presets.find (name) && presets.step (1).wasOk(), "survives a preset deleted by hand");
    }

    folder.deleteRecursively();
    elsewhere.deleteRecursively();
}

//==============================================================================
/** Loudness as in ITU-R BS.1770, without its gates. */
double loudnessOf (const Buffer& audio, double rate, int from)
{
    using Coefficients = juce::dsp::IIR::Coefficients<float>;
    auto power = 0.0;

    for (int ch = 0; ch < audio.getNumChannels(); ++ch)
    {
        juce::dsp::IIR::Filter<float> shelf (Coefficients::makeHighShelf (rate, 1681.97f, 0.7072f, juce::Decibels::decibelsToGain (4.0f))), low (Coefficients::makeHighPass (rate, 38.14f, 0.5003f));

        for (int i = 0; i < audio.getNumSamples(); ++i)
        {
            const auto x = low.processSample (shelf.processSample (audio.getSample (ch, i)));
            if (i >= from)
                power += x * x / (audio.getNumSamples() - from);
        }
    }

    return 10.0 * std::log10 (power + 1.0e-12) - 0.69;
}

/** Stepping through the presets should not make anyone jump. */
void presetLevels (const juce::String& folder)
{
    constexpr auto rate = 48000.0;
    const auto guitar = chords();
    barulheira::Plugin plugin (noPresets());
    plugin.setRateAndBufferSizeDetails (rate, 512);
    juce::MidiBuffer midi;

    for (const auto& entry : plugin.presets.getEntries())
    {
        if (entry.folder != folder)
            continue;

        plugin.presets.load (entry);
        plugin.prepareToPlay (rate, 512);
        Buffer audio (2, 4 * 48000);

        for (int ch = 0; ch < 2; ++ch)
            audio.copyFrom (ch, 0, guitar, ch, 0, audio.getNumSamples());

        const auto start = juce::Time::getMillisecondCounterHiRes();

        for (int from = 0; from + 512 <= audio.getNumSamples(); from += 512)
        {
            Buffer block (audio.getArrayOfWritePointers(), 2, from, 512);
            plugin.processBlock (block, midi);
        }

        const auto percent = (juce::Time::getMillisecondCounterHiRes() - start) / 10.0 * rate / audio.getNumSamples();

        const auto loudness = loudnessOf (audio, rate, 48000);
        const auto side = [&] (int ch) { Buffer one (audio.getArrayOfWritePointers() + ch, 1, audio.getNumSamples()); return juce::String (loudnessOf (one, rate, 48000), 1); };
        std::cout << "Preset " << entry.name.paddedRight (' ', 24) << juce::String (loudness, 1) << " LUFS, left " << side (0) << ", right " << side (1)
                  << ", peak " << juce::String (toDb (audio.getMagnitude (0, audio.getNumSamples())), 1) << " dB, " << juce::roundToInt (percent) << "% of a core" << std::endl;
        check (loudness > -25.0 && loudness < -16.0, "preset " + entry.name + " is about as loud as the others: " + juce::String (loudness, 1) + " LUFS");
        check (audio.getMagnitude (0, audio.getNumSamples()) < 0.9f, "preset " + entry.name + " does not clip");
    }
}
}

std::vector<TestGroup> stripTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };
    std::vector<TestGroup> groups { { "Strip", rates, stripChecks }, { "Tuner", rates, tunerChecks }, { "Presets", {}, presetChecks } };

    // One for each folder, so they can run at the same time.
    for (const auto* folder : { "", "Clean", "Dirty", "Rhythm", "Heavy", "Lead", "Ambient", "Weird", "Bass", "Pedals Only" })
        groups.push_back ({ (juce::String ("Preset levels ") + folder).trim(), {}, [folder] (double) { presetLevels (folder); } });

    return groups;
}
