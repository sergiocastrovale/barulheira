// The board as a whole: order, changes while playing, delay and cost.

#include "Testing.h"

#include <thread>

namespace
{
using barulheira::AmpRig;
using barulheira::Board;
const juce::StringArray both { "aperto", "pelo" }, reversed { "pelo", "aperto" };

const Settings bothOn { { "mono", 0.0f }, { "aperto_on", 1.0f }, { "aperto_boost_on", 1.0f }, { "aperto_boost", 12.0f }, { "pelo_on", 1.0f } };

juce::String at (double rate)       { return " at " + juce::String (rate); }

Buffer play (const juce::StringArray& board, double rate, const Settings& settings, const Buffer& input)
{
    Rig rig ({}, rate, input.getNumChannels(), 256, settings);
    rig.plugin.setBoard (board);
    rig.plugin.prepareToPlay (rate, 256);
    auto audio = input;
    rig.run (audio);
    return audio;
}

//==============================================================================
/** Two pedals on the board must equal the two played one after the other. */
void order (double rate)
{
    const auto input = noise (2, 16384, 0.2f);
    const auto aperto = play ({ "aperto" }, rate, bothOn, input), pelo = play ({ "pelo" }, rate, bothOn, input);
    const auto first = play (both, rate, bothOn, input), second = play (reversed, rate, bothOn, input);

    check (maxDifference (first,  play ({ "pelo" },  rate, bothOn, aperto)) < 1.0e-6, "Aperto then Pelo is what sounds" + at (rate));
    check (maxDifference (second, play ({ "aperto" }, rate, bothOn, pelo)) < 1.0e-6, "Pelo then Aperto is what sounds" + at (rate));
    check (maxDifference (first, second) > 0.05, "the order makes a difference" + at (rate));
    check (maxDifference (play ({}, rate, bothOn, input), input) < 1.0e-7, "an empty board changes nothing" + at (rate));
}

/** What the DAW is told must be the real delay, for every board. */
void latency (double rate)
{
    Buffer click (2, 4096);
    click.clear();
    click.setSample (0, 1000, 1.0f);
    click.setSample (1, 1000, 1.0f);

    for (const auto& board : { juce::StringArray(), juce::StringArray { "aperto" }, juce::StringArray { "pelo" }, both, reversed, Board::everyPedal() })
    {
        for (const auto on : { 0.0f, 1.0f })
        {
            // Comp off, or Blend at 0% with Volume at 25%, send the clean signal through a pedal that is on.
            Rig rig ({}, rate, 2, 64, { { "aperto_on", on }, { "aperto_comp_on", 0.0f }, { "pelo_on", on }, { "pelo_blend", 0.0f } });
            rig.plugin.setBoard (board);
            rig.plugin.prepareToPlay (rate, 64);
            auto audio = click;
            rig.run (audio);
            const auto expected = 1000 + rig.plugin.getLatencySamples();
            check (std::abs (audio.getSample (0, expected) - 1.0f) < 0.001f,
                   "delay as reported with \"" + board.joinIntoString (",") + "\", pedals " + (on > 0.5f ? "on" : "off") + at (rate));
        }
    }
}

/** Changes the board in the middle of a low tone. No step may be larger than those of the sound itself. */
void changesDoNotClick (double rate)
{
    const Settings quietPedals { { "aperto_on", 1.0f }, { "aperto_comp_on", 0.0f }, { "aperto_bass", 6.0f }, { "pelo_on", 1.0f }, { "pelo_blend", 0.0f } };

    for (const auto& [name, from, to] : std::vector<std::tuple<juce::String, juce::StringArray, juce::StringArray>> {
             { "reordering", both, reversed }, { "adding", { "aperto" }, both }, { "removing", both, { "aperto" } }, { "emptying", both, {} } })
    {
        Rig rig ({}, rate, 2, 64, quietPedals);
        rig.plugin.setBoard (from);
        rig.plugin.prepareToPlay (rate, 64);
        auto audio = sine (rate, 2, 1.0, 110.0, -12.0);
        const auto half = audio.getNumSamples() / 2 / 64 * 64;
        rig.run (audio, 0, half);
        rig.plugin.setBoard (to);
        rig.run (audio, half);

        const auto steady = maxStep (audio, half / 2, half), changed = maxStep (audio, half - 1, half + (int) (0.1 * rate));
        const auto fadeLimit = 0.6 / (0.010 * rate);        // the loudest signal here, faded over 10 ms
        check (changed <= steady + fadeLimit, name + " does not click, step " + juce::String (changed, 5) + ", limit " + juce::String (steady + fadeLimit, 5) + at (rate));
        check (rig.plugin.getBoard().getOrder() == to, name + " arrives" + at (rate));

        // Afterwards it must sound as if the board had always been like that.
        const auto expected = play (to, rate, quietPedals, sine (rate, 2, 1.0, 110.0, -12.0));
        const auto from2 = (int) (0.8 * rate), rest = audio.getNumSamples() - from2;
        check (maxDifference (Buffer (audio.getArrayOfWritePointers(), 2, from2, rest),
                              Buffer (const_cast<float**> (expected.getArrayOfReadPointers()), 2, from2, rest)) < 1.0e-3,
               name + " settles to the new board" + at (rate));
    }
}

/** A pedal that slept must wake up without old sound and without a click. */
void sleeping (double rate)
{
    Rig rig ("pelo", rate, 2, 64, { { "sustain", 100.0f }, { "volume", 100.0f } });
    auto loud = noise (2, (int) rate / 2, 0.5f);
    rig.run (loud);
    rig.apply ({ { "on", 0.0f } });
    Buffer silent (2, (int) rate / 2);
    silent.clear();
    rig.run (silent);
    check (silent.getMagnitude ((int) (0.05 * rate), silent.getNumSamples() - (int) (0.05 * rate)) <= 0.0f, "a pedal that is off adds nothing" + at (rate));

    // Turn knobs while it sleeps. They must be in place at once.
    rig.apply ({ { "on", 1.0f }, { "volume", 10.0f } });
    silent.clear();
    rig.run (silent);
    const auto db = juce::Decibels::gainToDecibels (silent.getMagnitude (0, silent.getNumSamples()));
    check (db < -80.0f, "switching on after silence stays silent, " + juce::String (db, 1) + " dB" + at (rate));
}

/** The board does not play while the DAW bypasses it or the tuner is open. */
void unheard (double rate)
{
    constexpr int block = 128;
    const auto quarter = block * (int) (0.25 * rate / block);
    const Settings on { { "mono", 0.0f }, { "crista_on", 1.0f }, { "saudade_on", 1.0f } };
    const auto input = noise (2, 8 * quarter, 0.1f);

    for (const auto tuner : { false, true })
    {
        const auto what = juce::String (tuner ? " with the tuner" : " with the bypass") + at (rate);
        Rig rig ({}, rate, 2, block, on);
        const auto hear = [&] (bool heard) { tuner ? (void) (rig.plugin.tuner.open = ! heard) : rig.apply ({ { "bypass", heard ? 0.0f : 1.0f } }); };
        rig.plugin.setBoard ({ "crista", AmpRig::id, "saudade" });
        rig.plugin.prepareToPlay (rate, block);

        auto audio = input;
        rig.run (audio, 0, quarter);
        hear (false);
        rig.run (audio, quarter, 3 * quarter);

        // Another pedal, a second amp, and back. The delay changes with them, for the bypassed signal too.
        rig.plugin.setBoard ({ "crista", "dezena", AmpRig::id, "saudade" });
        rig.plugin.setAmp (1, "fenda_dupla");
        rig.run (audio, 3 * quarter, 5 * quarter);
        const auto late = rig.plugin.getLatencySamples();
        const auto expected = [&] (int i) { return tuner ? 0.0f : input.getSample (0, i - late); };
        auto worst = 0.0f;
        for (int i = 4 * quarter; i < 5 * quarter; ++i)
            worst = juce::jmax (worst, std::abs (audio.getSample (0, i) - expected (i)));
        check (worst <= 0.0f, "the untouched signal is as late as the changed board" + what);

        // It comes back as if it had just been switched on.
        hear (true);
        auto fresh = input;
        Rig other ({}, rate, 2, block, on);
        const auto state = rig.save();
        other.plugin.setStateInformation (state.getData(), (int) state.getSize());
        other.plugin.prepareToPlay (rate, block);
        rig.run (audio, 5 * quarter, 8 * quarter);
        other.run (fresh, 5 * quarter, 8 * quarter);
        worst = 0.0f;
        for (int i = 6 * quarter; i < 8 * quarter; ++i)
            worst = juce::jmax (worst, std::abs (audio.getSample (0, i) - fresh.getSample (0, i)));
        check (worst < 1.0e-3f * fresh.getMagnitude (6 * quarter, 2 * quarter) && fresh.getMagnitude (6 * quarter, 2 * quarter) > 0.01f, "and the board starts over" + what + ", " + juce::String (toDb (worst / fresh.getMagnitude (6 * quarter, 2 * quarter)), 1) + " dB");
        check (maxStep (audio, 5 * quarter, 6 * quarter) < 2.0 * maxStep (fresh, 6 * quarter, 8 * quarter) + 0.2, "without a click" + what);
    }
}

void checksAt (double rate)
{
    unheard (rate);
    order (rate);
    latency (rate);
    changesDoNotClick (rate);
    sleeping (rate);
    robustness ({}, rate, { { "mono", 0.0f }, { "input", 24.0f }, { "output", 24.0f }, { "doubler_on", 1.0f }, { "pelo_on", 1.0f }, { "pelo_volume", 100.0f },
                            { "aperto_boost_on", 1.0f }, { "aperto_boost", 24.0f }, { "aperto_bass", 12.0f } });
    blockSizeIndependence ({}, rate, { { "mono", 0.0f }, { "pelo_on", 1.0f }, { "gate_on", 1.0f }, { "doubler_on", 1.0f }, { "aperto_boost_on", 1.0f } }, 4.0e-6);     // the amp makes the rounding of the pedals before it louder
}

//==============================================================================
/** IDs are part of every saved project. If this fails, a rename would break them. New ones go to the end of the file. */
void parameterIDs()
{
    juce::StringArray stored, present;
    juce::File (TEST_FOLDER).getChildFile ("parameter_ids.txt").readLines (stored);
    stored.removeEmptyStrings();

    const barulheira::Plugin plugin (noPresets());
    for (const auto* p : plugin.getParameters())
        present.add (dynamic_cast<const juce::AudioProcessorParameterWithID&> (*p).paramID);

    for (const auto& id : stored)
        check (present.contains (id), "parameter \"" + id + "\" still exists");

    for (const auto& id : present)
        check (stored.contains (id), "parameter \"" + id + "\" is listed in tests/parameter_ids.txt");
}

/** Knobs that show times and frequencies understand them as well. */
void typedValues()
{
    const barulheira::Plugin plugin (noPresets());

    for (const auto& [id, text, shown] : { std::tuple { "saudade_delay", "290", "290" }, { "neblina_predelay", "75", "75" }, { "feitio_clock", "16", "16" }, { "feitio_clock", "2", "2.0" },
                                           { "espiral_rate", "3.5", "3.5" }, { "espiral_rate", "0.25", "0.25" }, { "espiral_rate", "off", "off" } })
    {
        const auto* p = plugin.params.getParameter (id);
        check (p->getText (p->getValueForText (text), 64) == shown, juce::String (id) + " understands " + text + ", shows " + p->getText (p->getValueForText (text), 64));
    }
}

void monoToStereo()
{
    barulheira::Plugin plugin (noPresets());
    juce::AudioProcessor::BusesLayout layout;
    layout.inputBuses.add (juce::AudioChannelSet::mono());
    layout.outputBuses.add (juce::AudioChannelSet::stereo());
    check (plugin.setBusesLayout (layout), "mono to stereo accepted");
    plugin.setRateAndBufferSizeDetails (48000.0, 512);
    plugin.prepareToPlay (48000.0, 512);
    auto audio = noise (2, 512, 0.5f);
    juce::MidiBuffer midi;
    plugin.processBlock (audio, midi);
    auto worst = 0.0f;
    for (int i = 0; i < 512; ++i)
        worst = juce::jmax (worst, std::abs (audio.getSample (0, i) - audio.getSample (1, i)));
    check (juce::exactlyEqual (worst, 0.0f) && audio.getMagnitude (0, 512) > 0.01f, "mono input fills both outputs");
}

/** Turns every knob and changes the board while playing, and counts memory allocations. */
void realtimeSafety()
{
    Rig rig ({}, 48000.0, 2, 256, {});
    const std::vector<juce::StringArray> boards { Board::withAmps (Board::everyPedal()), { "pelo" }, reversed, {}, { "aperto" }, { "bruto", "fado", "crista" }, { "feitio", "saudade" }, { "neblina", "turbina", "feitio" } };
    juce::MidiBuffer midi;
    AllocationCounter::count = 0;

    for (int i = 0; i < 400; ++i)
    {
        for (auto* p : rig.plugin.getParameters())
            p->setValueNotifyingHost ((float) ((i * 7 + p->getParameterIndex() * 3) % 11) / 10.0f);

        if (i % 8 == 0)
            rig.plugin.setBoard (boards[(size_t) (i / 8) % boards.size()]);

        rig.plugin.tuner.open = i % 40 > 30;
        auto audio = noise (2, 256, 0.5f);
        AllocationCounter::active = true;
        rig.plugin.processBlock (audio, midi);
        AllocationCounter::active = false;
    }

    check (AllocationCounter::count == 0, "no memory allocation while processing, found " + juce::String (AllocationCounter::count));
}

void savedState()
{
    // Every parameter away from its default.
    Rig first ({}, 48000.0, 2, 512, {});
    std::map<juce::String, float> values;

    for (const auto& id : [] { juce::StringArray ids; juce::File (TEST_FOLDER).getChildFile ("parameter_ids.txt").readLines (ids); ids.removeEmptyStrings(); return ids; }())
    {
        auto& p = first.parameter (id);
        p.setValueNotifyingHost (p.getDefaultValue() > 0.5f ? 0.0f : p.getNumSteps() <= 3 ? 1.0f : 0.83f);
        values[id] = *first.plugin.params.getRawParameterValue (id);
    }

    first.plugin.setBoard (reversed);
    first.plugin.setWindowSize ({ 1900, 1000 });
    first.plugin.setTunerReference (443.0);
    first.plugin.tuner.open = true;
    juce::MemoryBlock saved;
    first.plugin.getStateInformation (saved);

    barulheira::Plugin second (noPresets());
    second.setStateInformation (saved.getData(), (int) saved.getSize());
    second.setRateAndBufferSizeDetails (48000.0, 512);
    second.prepareToPlay (48000.0, 512);

    for (const auto& [id, value] : values)
        checkNear (*second.params.getRawParameterValue (id), value, 0.001 * juce::jmax (1.0f, std::abs (value)), "restored " + id);

    check (second.getBoard().getOrder() == reversed, "restored the board");
    check (second.getLatencySamples() == first.plugin.getLatencySamples(), "restored the delay");
    check (second.getWindowSize() == juce::Point<int> (1900, 1000), "restored window size");
    checkNear (second.getTunerReference(), 443.0, 0.001, "restored tuner reference");
    check (! second.tuner.open, "a project never opens with the tuner on, it would be silent");

    second.setStateInformation ("garbage", 7);
    check (second.getBoard().getOrder() == reversed, "invalid state is ignored");

    // A project from another version: a pedal we do not know, one twice, a parameter missing.
    const auto load = [] (const juce::String& xml)
    {
        juce::MemoryBlock block;
        juce::AudioProcessor::copyXmlToBinary (*juce::parseXML (xml), block);
        auto plugin = std::make_unique<barulheira::Plugin> (noPresets());
        plugin->setStateInformation (block.getData(), (int) block.getSize());
        return plugin;
    };

    const auto odd = load ("<Barulheira board='pelo,flanger,pelo,aperto'><PARAM id='pelo_tone' value='12.0'/><PARAM id='flanger_rate' value='3.0'/></Barulheira>");
    check (odd->getBoard().getOrder() == reversed, "unknown and repeated pedals are ignored");
    checkNear (*odd->params.getRawParameterValue ("pelo_tone"), 12.0, 0.001, "known values are kept beside unknown ones");
    checkNear (*odd->params.getRawParameterValue ("pelo_sustain"), 60.0, 0.001, "missing values get their default");
    // Pelo had another name once.
    const auto old = load ("<Barulheira board='hairy,aperto'><PARAM id='hairy_tone' value='12.0'/></Barulheira>");
    check (old->getBoard().getOrder() == reversed, "a project with Hairy gets Pelo");
    checkNear (*old->params.getRawParameterValue ("pelo_tone"), 12.0, 0.001, "and its knobs");
    check (load ("<Barulheira board=''/>")->getBoard().getOrder().isEmpty(), "an empty board stays empty");
    check (load ("<Barulheira uiScale='1.5' board=''/>")->getWindowSize() == juce::Point<int> (1770, 1197), "a project from before the window could have any shape keeps its size");
    check (! load ("<Barulheira/>")->getWindowSize().has_value(), "without one the editor decides");
    check (load ("<Barulheira/>")->getBoard().getOrder().isEmpty(), "a project without a board gets an empty one");
}

void newInstance()
{
    const barulheira::Plugin plugin (noPresets());
    check (plugin.getBoard().getOrder() == juce::StringArray { "amps" }, "a new instance has an amp and no pedals");
    check (plugin.getAmps().get() == barulheira::AmpRig::ofNewProject() && plugin.getAmps().get()[0].amp == "marechal_800_2203", "one amp, in the first slot");
    check (plugin.presets.getCurrentName() == "Default" && ! plugin.presets.isModified(), "a new instance is the Default preset");
}

/** A pedal that is added stands where it usually does, whatever is there already. */
void placeOfNewPedals()
{
    juce::StringArray board { "amps" };
    for (const auto& id : { "saudade", "pelo", "aperto", "neblina", "fado" })
        board = Board::withPedal (board, id);

    check (board.joinIntoString (",") == "aperto,fado,pelo,amps,saudade,neblina", "in the order of the signal: " + board.joinIntoString (","));
    check (Board::withPedal (board, "fado") == board, "a pedal that is there stays where it is");
    check (Board::withPedal ({ "saudade", "amps" }, "crista") == juce::StringArray { "crista", "saudade", "amps" }, "before all that usually come later");
    check (Board::withPedal ({ "neblina", "amps", "pelo" }, "saudade") == juce::StringArray { "neblina", "amps", "pelo", "saudade" }, "behind the last one that usually comes before it");
    check (Board::withPedal ({}, "pelo") == juce::StringArray { "pelo" }, "on an empty board");

    auto all = Board::withAmps ({});
    for (const auto& id : Board::everyPedal())
        all = Board::withPedal (all, id);
    check (all == Board::withAmps (Board::everyPedal()), "one after the other gives the usual order");
}

/** Some hosts save and load on a thread of their own. */
void stateOnAnotherThread()
{
    barulheira::Plugin plugin (noPresets()), other (noPresets());
    plugin.setBoard ({ "crista", "neblina" });
    juce::MemoryBlock saved;

    // Here the message thread waits for the other one, as when a DAW loads a project.
    std::thread host ([&] { plugin.getStateInformation (saved); other.setStateInformation (saved.getData(), (int) saved.getSize()); });
    host.join();
    check (other.getBoard().getOrder() == juce::StringArray { "crista", "neblina" }, "saves and loads while the message thread waits");
}

/** A DAW that is not told cuts off echoes at the end of a song. */
void tail()
{
    barulheira::Plugin plugin (noPresets());
    const auto set = [&plugin] (const juce::String& id, float value) { plugin.params.getParameter (id)->setValueNotifyingHost (value); };
    plugin.setBoard ({ "crista", "neblina", AmpRig::id });
    set ("neblina_on", 0.0f);
    check (plugin.getTailLengthSeconds() >= 3.0 && plugin.getTailLengthSeconds() < 10.0, "an amp rings out for some seconds");
    set ("neblina_on", 1.0f);
    check (plugin.getTailLengthSeconds() >= 15.0, "a reverb rings out for longer");
    plugin.setBoard ({ "crista", AmpRig::id });
    check (plugin.getTailLengthSeconds() < 10.0, "but not without its pedal");
}

void pluginChecks (double)
{
    tail();
    stateOnAnotherThread();
    parameterIDs();
    newInstance();
    placeOfNewPedals();
    typedValues();
    monoToStereo();
    realtimeSafety();
    savedState();
}

void cost (double)
{
    processingCost ({}, "whole board with one amp", with (bothOn, { { "crista_on", 1.0f }, { "fado_on", 1.0f }, { "bruto_on", 1.0f }, { "turbina_on", 1.0f }, { "espiral_on", 1.0f }, { "abismo_on", 1.0f }, { "ferrugem_on", 1.0f }, { "enxame_on", 1.0f }, { "quimera_on", 1.0f },
                                                     { "saudade_on", 1.0f }, { "neblina_on", 1.0f }, { "feitio_on", 1.0f }, { "gate_on", 1.0f }, { "doubler_on", 1.0f } }), 100.0);
    for (const auto* hidden : { "bypass", "tuner" })
    {
        Rig rig ({}, 48000.0, 2, 128, with (bothOn, { { "bypass", juce::String (hidden) == "bypass" ? 1.0f : 0.0f } }));
        rig.plugin.tuner.open = juce::String (hidden) == "tuner";
        auto audio = chords();
        const auto start = juce::Time::getMillisecondCounterHiRes();
        rig.run (audio);
        reportCost (start, "board that nobody hears because of the " + juce::String (hidden), 1.5);
    }

    // About a hundredth of a percent for each pedal, because every one looks whether it is still off.
    processingCost ({}, "pedals off", { { "mono", 0.0f }, { "aperto_on", 0.0f }, { "amp1_on", 0.0f } }, 0.012 * (double) barulheira::pedalTypes().size());
}
}

std::vector<TestGroup> boardTests()
{
    return { { "Board", { 44100.0, 48000.0, 96000.0, 192000.0 }, checksAt },
             { "Plugin", {}, pluginChecks },
             { "Board cost", {}, cost } };
}
