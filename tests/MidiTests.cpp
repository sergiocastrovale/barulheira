// Foot switches and expression pedals of the app, played by hand-made messages.

#include "AppTesting.h"

namespace
{
using barulheira::MidiControl;
using barulheira::Presets;
using Kind = MidiControl::Source::Kind;
using juce::MidiMessage;

struct FootBoard : TemporaryFolder, private AsApp
{
    FootBoard() : plugin (folder.getChildFile ("Presets"))
    {
        juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);
        plugin.studio.getTakes().setFolder (folder, false);
        plugin.setRateAndBufferSizeDetails (48000.0, 512);
        plugin.prepareToPlay (48000.0, 512);
    }

    void send (const MidiMessage& message)
    {
        midi.receive (message);
        midi.refresh();
    }

    void cc (int number, int value, int channel = 1)            { send (MidiMessage::controllerEvent (channel, number, value)); }
    /** A switch that sends something when it is pressed and when it is let go. */
    void press (int number)                                     { cc (number, 127); cc (number, 0); }

    void assign (const juce::String& target, int number)
    {
        midi.learn (target);
        press (number);
        check (midi.getLearning().isEmpty() && midi.find (target) != nullptr, "assigns " + target);
    }

    float get (const juce::String& id) const                    { return *plugin.params.getRawParameterValue (id); }
    bool isOn (const juce::String& id) const                    { return get (id) > 0.5f; }

    void play (int blocks)
    {
        for (int i = 0; i < blocks; ++i)
        {
            Buffer audio (2, 512);
            audio.clear();
            juce::MidiBuffer none;
            plugin.processBlock (audio, none);
        }
    }

    barulheira::Plugin plugin;
    MidiControl& midi = plugin.midi;
};

/** Which kind of switch it is, and what it sends. */
void learning()
{
    FootBoard f;
    const juce::String target = "parameter:pelo_on";
    const auto learn = [&f, &target] (const std::vector<MidiMessage>& messages)
    {
        f.midi.learn (target);
        for (const auto& message : messages)
            f.send (message);
        f.midi.refresh (true);
        const auto* found = f.midi.find (target);
        return found != nullptr ? found->source.toText() + (found->everyMessage ? ", every message" : ", presses") : juce::String ("nothing");
    };

    const auto cc = [] (int number, int value) { return MidiMessage::controllerEvent (1, number, value); };
    const auto compare = [] (const juce::String& got, const juce::String& wanted) { check (got == wanted, "learns \"" + wanted + "\", got \"" + got + "\""); };
    compare (learn ({ cc (80, 127), cc (80, 0) }), "CC 80, channel 1, presses");
    compare (learn ({ cc (81, 127) }), "CC 81, channel 1, every message");
    compare (learn ({ cc (81, 0) }), "CC 81, channel 1, every message");
    compare (learn ({ cc (11, 3), cc (11, 9), cc (11, 20) }), "CC 11, channel 1, presses");
    compare (learn ({ MidiMessage::noteOn (3, 60, 0.8f), MidiMessage::noteOff (3, 60) }), "Note C4, channel 3, presses");
    compare (learn ({ MidiMessage::noteOff (1, 61), MidiMessage::noteOn (1, 62, 0.8f), MidiMessage::noteOff (1, 62) }), "Note D4, channel 1, presses");
    compare (learn ({ MidiMessage::programChange (16, 4) }), "Program 5, channel 16, every message");
    compare (learn ({ cc (0, 0), cc (32, 1), MidiMessage::programChange (1, 4) }), "Program 5, channel 1, every message");
    compare (learn ({ cc (32, 5) }), "CC 32, channel 1, every message");
    compare (learn ({ MidiMessage::midiClock(), MidiMessage::allNotesOff (1), MidiMessage::pitchWheel (1, 5), cc (7, 127), cc (7, 0) }), "CC 7, channel 1, presses");

    const auto before = f.midi.get().size();
    f.midi.learn ("tap");
    f.midi.stopLearning();
    f.press (90);
    check (f.midi.get().size() == before && f.midi.find ("tap") == nullptr, "nothing after a change of mind");
    f.midi.remove (target);
    check (f.midi.get().empty(), "removes it");
}

void switches()
{
    FootBoard f;

    // Pressed and let go
    f.assign ("parameter:pelo_on", 80);
    check (! f.isOn ("pelo_on"), "learning changes nothing");
    f.cc (80, 127);
    check (f.isOn ("pelo_on"), "on when it is pressed");
    f.cc (80, 0);
    check (f.isOn ("pelo_on"), "letting go changes nothing");
    f.press (80);
    check (! f.isOn ("pelo_on"), "off with the next press");
    f.cc (80, 127, 2);
    f.cc (79, 127);
    check (! f.isOn ("pelo_on"), "other channels and numbers do nothing");

    // One that sends 127 and 0 in turn, or always the same
    f.midi.learn ("parameter:crista_on");
    f.cc (81, 127);
    f.midi.refresh (true);
    for (const auto& [value, wanted] : { std::pair (0, true), { 127, false }, { 0, true }, { 0, false }, { 0, true } })
    {
        f.cc (81, value);
        check (f.isOn ("crista_on") == wanted, "each message is a press");
    }

    // One switch for two
    f.assign ("parameter:fado_on", 80);
    const auto pelo = f.isOn ("pelo_on"), fado = f.isOn ("fado_on");
    f.press (80);
    check (f.isOn ("pelo_on") != pelo && f.isOn ("fado_on") != fado, "one switch for two pedals");

    // Three positions
    f.assign ("parameter:neblina_mod", 82);
    f.plugin.params.getParameter ("neblina_mod")->setValueNotifyingHost (0.0f);
    juce::StringArray seen;
    for (int i = 0; i < 3; ++i)
    {
        f.press (82);
        seen.add (juce::String (f.get ("neblina_mod"), 0));
    }
    check (seen.joinIntoString (" ") == "1 2 0", "goes through all choices: " + seen.joinIntoString (" "));

    // An expression pedal as a switch, with a note as another
    f.midi.learn ("parameter:bruto_on");
    f.cc (4, 10);
    f.cc (4, 12);
    for (int value = 0; value < 128; value += 5)
        f.cc (4, value);
    check (f.isOn ("bruto_on"), "a pedal switches once on its way down");
    for (int value = 127; value >= 0; value -= 5)
        f.cc (4, value);
    check (f.isOn ("bruto_on"), "and not on its way up");

    // Undo knows nothing of feet.
    f.plugin.history.update();
    check (! f.plugin.history.canUndo(), "feet leave nothing to undo");
}

void knobs()
{
    FootBoard f;
    f.midi.learn ("parameter:pelo_tone");
    f.cc (11, 0);
    check (f.midi.getLearning().isEmpty(), "a knob is learned at once");
    f.cc (11, 127);
    checkNear (f.get ("pelo_tone"), 100.0, 0.01, "all the way down");
    f.cc (11, 0);
    checkNear (f.get ("pelo_tone"), 0.0, 0.01, "all the way up");
    f.midi.change ("parameter:pelo_tone", [] (auto& a) { a.lowest = 0.8f; a.highest = 0.3f; });
    f.cc (11, 0);
    checkNear (f.get ("pelo_tone"), 80.0, 0.01, "its own range");
    f.cc (11, 127);
    checkNear (f.get ("pelo_tone"), 30.0, 0.01, "the other way round");

    // Learned again, it keeps its range.
    f.midi.learn ("parameter:pelo_tone");
    f.cc (12, 64);
    f.cc (12, 127);
    checkNear (f.get ("pelo_tone"), 30.0, 0.01, "another pedal, the same range");
    check (f.midi.get().size() == 1, "only one pedal for a knob");
}

void actions()
{
    FootBoard f;
    auto& plugin = f.plugin;
    auto& studio = plugin.studio;

    // Scenes
    for (int scene = 0; scene < 4; ++scene)
        f.assign (MidiControl::sceneTarget (scene), 20 + scene);
    f.press (22);
    check (plugin.scenes.getCurrent() == 2, "goes to scene 3");
    f.press (20);
    check (plugin.scenes.getCurrent() == 0, "and back");

    // Presets
    f.assign ("next_preset", 30);
    f.assign ("previous_preset", 31);
    const auto first = plugin.presets.getCurrentPath();
    f.press (30);
    const auto second = plugin.presets.getCurrentPath();
    f.press (31);
    check (second != first && plugin.presets.getCurrentPath() == first, "next and previous preset");
    f.midi.learn (MidiControl::presetTarget ("Heavy/Djent Machine"));
    f.send (MidiMessage::programChange (1, 7));
    f.send (MidiMessage::programChange (1, 8));
    check (plugin.presets.getCurrentPath() == first, "another program does nothing");
    f.send (MidiMessage::programChange (1, 7));
    check (plugin.presets.getCurrentPath() == "Heavy/Djent Machine", "a program for a preset");
    f.assign (MidiControl::presetTarget ("Heavy/Gone"), 32);
    f.press (32);
    check (f.midi.getError().contains ("Heavy/Gone"), "tells if a preset is gone: " + f.midi.getError());

    // The time of the message counts, not when it is used.
    f.assign ("tap", 33);
    for (int i = 0; i < 5; ++i)
        f.midi.receive (MidiMessage::controllerEvent (1, 33, 127).withTimeStamp (100.0 + 0.4 * i)), f.midi.receive (MidiMessage::controllerEvent (1, 33, 0).withTimeStamp (100.1 + 0.4 * i));
    f.midi.refresh();
    checkNear (plugin.tempo.get(), 150.0, 0.01, "taps the tempo");
    f.assign ("metronome", 34);
    f.press (34);
    check (plugin.tempo.metronome, "switches the metronome");
    f.press (34);

    juce::StringArray window;
    f.midi.onWindow = [&window] (const juce::String& action) { window.add (action); };
    f.assign ("tuner", 35);
    f.assign ("live", 36);
    f.press (35);
    f.press (36);
    check (window.joinIntoString (" ") == "tuner live", "the window does the rest");
    f.midi.onWindow = nullptr;
    f.press (35);

    // Studio
    f.assign ("record", 40);
    f.press (40);
    f.play (20);
    check (studio.isRecording(), "records");
    f.press (40);
    studio.wait();
    check (! studio.isRecording() && studio.getTakes().find().size() == 1, "and stops");

    f.assign ("drums", 41);
    f.assign ("drum_fill", 42);
    f.assign ("drum_way", 43);
    f.assign ("drum_next", 44);
    f.assign ("play", 45);
    f.press (41);
    studio.wait();
    f.midi.refresh (true);
    f.play (3);
    check (studio.usesDrums() && studio.isPlaying(), "the drummer starts as soon as the kit is there");
    f.press (42);
    check (studio.getDrums().isFillComing(), "plays a fill");
    f.press (43);
    check (studio.getSettings().drums.way == 1, "goes to B");
    f.press (41);
    f.play (3);
    check (! studio.isPlaying(), "stops");

    auto settings = studio.getSettings();
    settings.drums.usesParts = true;
    settings.drums.parts = { { "A", "Rock/Straight", 0, 4, false }, { "B", "Rock/Straight", 1, 4, false }, { "C", "Rock/Straight", 0, 4, false } };
    studio.setSettings (settings);
    f.press (45);
    f.play (3);
    check (studio.isPlaying(), "plays a song");
    f.press (44);
    check (studio.getDrums().getWantedPart() == 1, "the next part");
    f.press (44);
    check (studio.getDrums().getWantedPart() == 2, "or the one after");
    f.press (44);
    check (studio.getDrums().getWantedPart() == 0, "round and round");
    f.press (45);
}

void list()
{
    const TemporaryFolder place;
    const auto file = place.folder.getChildFile ("Presets/MIDI.json");
    const auto open = [&place]
    {
        const AsApp app;
        auto plugin = std::make_unique<barulheira::Plugin> (place.folder.getChildFile ("Presets"));
        juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);
        return plugin;
    };

    {
        const auto plugin = open();
        auto& midi = plugin->midi;
        midi.learn ("parameter:pelo_tone");
        midi.receive (MidiMessage::controllerEvent (3, 11, 5));
        midi.refresh();
        midi.change ("parameter:pelo_tone", [] (auto& a) { a.lowest = 0.25f; a.highest = 0.75f; });
        midi.learn ("scene2");
        midi.receive (MidiMessage::noteOn (4, 40, 1.0f));
        midi.refresh (true);
        check (midi.getError().isEmpty() && file.existsAsFile(), "keeps a file");
    }

    const auto again = open();
    const auto& all = again->midi.get();
    check (all.size() == 2 && all[0].target == "parameter:pelo_tone" && all[0].source == MidiControl::Source { Kind::control, 3, 11 } && juce::approximatelyEqual (all[0].lowest, 0.25f) && juce::approximatelyEqual (all[0].highest, 0.75f), "the knob is there after a new start");
    check (all[1].target == "scene2" && all[1].source == MidiControl::Source { Kind::note, 4, 40 } && all[1].everyMessage, "and so is the switch");
    check (again->midi.nameOf ("parameter:pelo_tone") == "Pelo Tone" && again->midi.nameOf ("preset:Heavy/X") == "Preset Heavy / X" && again->midi.nameOf ("scene2") == "Scene 2", "names for people");

    // A control of a version to come, and nonsense
    file.replaceWithText (R"({"assignments":[{"target":"parameter:future_knob","kind":"control","channel":99,"number":-4},{"target":"","kind":1},7,{"target":"fly","kind":"dance","channel":1,"number":5}]})");
    const auto odd = open();
    check (odd->midi.get().size() == 2, "keeps what it does not know");
    odd->midi.receive (MidiMessage::controllerEvent (16, 0, 127));
    odd->midi.receive (MidiMessage::controllerEvent (1, 5, 127));
    odd->midi.refresh();
    file.replaceWithText ("{{{");
    check (open()->midi.get().empty(), "a damaged file is an empty list");

    const barulheira::Plugin inDaw (place.folder.getChildFile ("Presets"));
    check (inDaw.midi.get().empty() && ! inDaw.acceptsMidi(), "a DAW does this by itself");

    // Whatever damaged the file, the next change may not be the end of what was in it.
    const auto text = file.loadFileAsString();
    const auto half = text.substring (0, text.length() / 2);
    file.replaceWithText (half);
    const auto damaged = open();
    check (damaged->midi.get().empty() && damaged->midi.getError().isNotEmpty(), "says that the file is damaged");
    damaged->midi.learn ("scene1");
    damaged->midi.receive (MidiMessage::noteOn (4, 41, 1.0f));
    damaged->midi.refresh (true);
    check (damaged->midi.get().size() == 1 && file.getSiblingFile ("MIDI damaged.json").loadFileAsString() == half, "and keeps a copy of it");
}

void midi (double)
{
    learning();
    switches();
    knobs();
    actions();
    list();
}
}

std::vector<TestGroup> midiTests()
{
    return { { "MIDI", {}, midi } };
}
