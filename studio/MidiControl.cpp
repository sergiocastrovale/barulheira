#include "MidiControl.h"
#include "Plugin.h"

namespace barulheira
{
namespace
{
constexpr auto parameterPrefix = "parameter:", presetPrefix = "preset:";
constexpr std::array<const char*, 3> kinds { "control", "note", "program" };
}

juce::String MidiControl::Source::toText() const
{
    const auto what = kind == Kind::control ? "CC " + juce::String (number)
                    : kind == Kind::note    ? "Note " + juce::MidiMessage::getMidiNoteName (number, true, true, 4)
                                            : "Program " + juce::String (number + 1);
    return what + ", channel " + juce::String (channel);
}

const std::vector<MidiControl::Action>& MidiControl::actions()
{
    static const std::vector<Action> all {
        { "scene1", "Scene 1" }, { "scene2", "Scene 2" }, { "scene3", "Scene 3" }, { "scene4", "Scene 4" },
        { "next_preset", "Next preset" }, { "previous_preset", "Previous preset" },
        { "tap", "Tap the tempo" }, { "metronome", "Metronome" }, { "tuner", "Tuner" }, { "live", "Live view" },
        { "record", "Record" }, { "play", "Play or stop" }, { "drums", "Drums: start or stop" }, { "drum_way", "Drums: A or B" }, { "drum_fill", "Drums: fill" }, { "drum_next", "Drums: next part" } };
    return all;
}

MidiControl::MidiControl (Plugin& p, juce::File f) : plugin (p), file (std::move (f))
{
    if (plugin.isApp())
        read();
}

MidiControl::~MidiControl()
{
    cancelPendingUpdate();
    stopTimer();
}

//==============================================================================
juce::RangedAudioParameter* MidiControl::parameterOf (const juce::String& target) const
{
    return target.startsWith (parameterPrefix) ? plugin.params.getParameter (target.fromFirstOccurrenceOf (":", false, false)) : nullptr;
}

juce::String MidiControl::nameOf (const juce::String& target) const
{
    if (const auto* parameter = parameterOf (target))
        return parameter->getName (64);

    if (target.startsWith (presetPrefix))
        return "Preset " + target.fromFirstOccurrenceOf (":", false, false).replace ("/", " / ");

    for (const auto& action : actions())
        if (action.id == target)
            return action.name;

    return target;
}

bool MidiControl::isKnob (const juce::String& target) const
{
    const auto* parameter = parameterOf (target);
    return parameter != nullptr && ! parameter->isDiscrete();
}

const MidiControl::Assignment* MidiControl::find (const juce::String& target) const
{
    for (const auto& assignment : assignments)
        if (assignment.target == target)
            return &assignment;

    return nullptr;
}

void MidiControl::change (const juce::String& target, const std::function<void (Assignment&)>& action)
{
    for (auto& assignment : assignments)
        if (assignment.target == target)
            action (assignment);

    changed();
}

void MidiControl::remove (const juce::String& target)
{
    std::erase_if (assignments, [&target] (const Assignment& assignment) { return assignment.target == target; });
    changed();
}

void MidiControl::setDevices (const juce::StringArray& open, const juce::StringArray& busy)
{
    devices = open;
    busyDevices = busy;
    ++revision;
}

//==============================================================================
void MidiControl::changed()
{
    ++revision;
    juce::Array<juce::var> list;

    for (const auto& assignment : assignments)
    {
        auto* entry = new juce::DynamicObject();
        entry->setProperty ("target", assignment.target);
        entry->setProperty ("kind", kinds[(size_t) assignment.source.kind]);
        entry->setProperty ("channel", assignment.source.channel);
        entry->setProperty ("number", assignment.source.number);
        entry->setProperty ("everyMessage", assignment.everyMessage);
        entry->setProperty ("lowest", assignment.lowest);
        entry->setProperty ("highest", assignment.highest);
        list.add (entry);
    }

    auto* object = new juce::DynamicObject();
    object->setProperty ("assignments", list);
    error.clear();

    if (file.getParentDirectory().createDirectory().failed() || ! file.replaceWithText (juce::JSON::toString (juce::var (object))))
        error = "Cannot write \"" + file.getFullPathName() + "\".";
}

void MidiControl::read()
{
    const auto saved = juce::JSON::parse (file);
    const auto* list = saved["assignments"].getArray();

    // The next change would overwrite it. Maybe somebody can still get something out of it.
    if (list == nullptr && file.getSize() > 0)
    {
        const auto copy = file.getSiblingFile (file.getFileNameWithoutExtension() + " damaged" + file.getFileExtension());
        error = "Cannot read the foot switches in \"" + file.getFullPathName() + "\"." + (file.copyFileTo (copy) ? " There is a copy, \"" + copy.getFileName() + "\"." : juce::String());
    }

    for (int i = 0; list != nullptr && i < list->size(); ++i)
    {
        const auto& entry = list->getReference (i);
        Assignment assignment;
        assignment.target = entry["target"].toString();
        assignment.source = { (Source::Kind) juce::jlimit (0, 2, juce::StringArray (kinds.data(), (int) kinds.size()).indexOf (entry["kind"].toString())), juce::jlimit (1, 16, (int) entry["channel"]), juce::jlimit (0, 127, (int) entry["number"]) };
        assignment.everyMessage = entry["everyMessage"];
        assignment.lowest = juce::jlimit (0.0f, 1.0f, (float) entry.getProperty ("lowest", 0.0f));
        assignment.highest = juce::jlimit (0.0f, 1.0f, (float) entry.getProperty ("highest", 1.0f));

        if (assignment.target.isNotEmpty() && find (assignment.target) == nullptr)
            assignments.push_back (std::move (assignment));
    }
}

//==============================================================================
void MidiControl::learn (const juce::String& target)
{
    learning = target;
    heard.reset();
    ++revision;
}

void MidiControl::stopLearning()
{
    learn ({});
}

/** A switch is only known after a second message, or after none came. */
void MidiControl::learnFrom (const Event& event)
{
    using Kind = Source::Kind;

    // Many foot boards announce a program with these.
    const auto isBank = heard && heard->kind == Kind::control && (heard->number == 0 || heard->number == 32);

    if (! heard || (event.source.kind == Kind::program && isBank))
    {
        // Letting go of something that was held before
        if (event.source.kind == Kind::note && event.value <= 0.0f)
            return;

        heard = event.source;
        heardAt = juce::Time::getMillisecondCounter();
        startTimer (50);

        if (event.source.kind == Kind::program || (isKnob (learning) && event.source.number != 0 && event.source.number != 32))
            finishLearning (event.source.kind == Kind::program);
    }
    else if (event.source == *heard)
    {
        finishLearning (false);
    }
}

void MidiControl::finishLearning (bool everyMessage)
{
    const auto target = std::exchange (learning, {});

    if (! heard || target.isEmpty())
        return;

    Assignment assignment { target, *heard, everyMessage, 0.0f, 1.0f };

    if (const auto* old = find (target))
    {
        assignment.lowest = old->lowest;
        assignment.highest = old->highest;
    }

    std::erase_if (assignments, [&target] (const Assignment& a) { return a.target == target; });
    assignments.push_back (assignment);

    // It is still down.
    if (! everyMessage)
        std::erase (pressed, *heard);

    heard.reset();
    changed();
}

//==============================================================================
void MidiControl::receive (const juce::MidiMessage& message)
{
    Event event { { Source::Kind::control, juce::jmax (1, message.getChannel()), 0 }, 0.0f, 1000.0 * message.getTimeStamp() };

    if (message.isController() && message.getControllerNumber() < 120)          // the last ones are for "all notes off" and the like
    {
        event.source.number = message.getControllerNumber();
        event.value = (float) message.getControllerValue() / 127.0f;
    }
    else if (message.isNoteOnOrOff())
    {
        event.source.kind = Source::Kind::note;
        event.source.number = message.getNoteNumber();
        event.value = message.isNoteOn() ? message.getFloatVelocity() : 0.0f;
    }
    else if (message.isProgramChange())
    {
        event.source.kind = Source::Kind::program;
        event.source.number = message.getProgramChangeNumber();
        event.value = 1.0f;
    }
    else
    {
        return;
    }

    {
        const juce::ScopedLock sl (lock);
        arrived.push_back (event);
    }

    triggerAsyncUpdate();
}

void MidiControl::refresh (bool endWait)
{
    handleUpdateNowIfNeeded();

    if (endWait && heard)
        finishLearning (true);

    if (endWait)
        timerCallback();
}

void MidiControl::handleAsyncUpdate()
{
    std::vector<Event> events;

    {
        const juce::ScopedLock sl (lock);
        events.swap (arrived);
    }

    for (const auto& event : events)
        use (event);
}

void MidiControl::timerCallback()
{
    const auto now = juce::Time::getMillisecondCounter();

    if (heard && now - heardAt > (juce::uint32) secondMessageMs)
        finishLearning (true);

    if (drumsWantedUntil != 0 && plugin.studio.usesDrums() && plugin.studio.hasBacking())
    {
        drumsWantedUntil = 0;
        plugin.togglePlay();
    }
    else if (now > drumsWantedUntil)
    {
        drumsWantedUntil = 0;
    }

    if (! heard && drumsWantedUntil == 0)
        stopTimer();
}

void MidiControl::use (const Event& event)
{
    ++messages;
    lastMessage = event.source.toText() + (event.source.kind == Source::Kind::program ? juce::String() : ": " + juce::String (juce::roundToInt (127.0f * event.value)));

    if (learning.isNotEmpty())
        return learnFrom (event);

    const auto isDown = event.value >= 0.5f, wasDown = std::find (pressed.begin(), pressed.end(), event.source) != pressed.end();

    if (isDown && ! wasDown)
        pressed.push_back (event.source);
    else if (! isDown)
        std::erase (pressed, event.source);

    // What it does can change the list.
    const auto all = assignments;

    for (const auto& assignment : all)
    {
        if (! (assignment.source == event.source))
            continue;

        if (isKnob (assignment.target))
            parameterOf (assignment.target)->setValueNotifyingHost (assignment.lowest + event.value * (assignment.highest - assignment.lowest));
        else if (assignment.everyMessage || event.source.kind == Source::Kind::program || (isDown && ! wasDown))
            perform (assignment.target, event.milliseconds);
    }
}

/** Like a hand would do it, but it is no step to undo. */
void MidiControl::perform (const juce::String& target, double milliseconds)
{
    auto& studio = plugin.studio;
    error.clear();

    if (auto* parameter = parameterOf (target))
    {
        // On and off, or the next choice
        const auto last = juce::jmax (1, parameter->getNumSteps() - 1), now = juce::roundToInt (parameter->getValue() * (float) last);
        parameter->setValueNotifyingHost ((float) (now >= last ? 0 : now + 1) / (float) last);
    }
    else if (target.startsWith (presetPrefix))
    {
        const auto path = target.fromFirstOccurrenceOf (":", false, false);
        const auto entry = plugin.presets.find (path);
        const auto result = entry ? plugin.presets.load (*entry) : juce::Result::fail ("There is no preset called \"" + path + "\" any more.");
        error = result.getErrorMessage();
    }
    else if (target.startsWith ("scene"))
        plugin.scenes.go (target.getTrailingIntValue() - 1);
    else if (target == "next_preset" || target == "previous_preset")
        error = plugin.presets.step (target == "next_preset" ? 1 : -1).getErrorMessage();
    else if (target == "tap")
        plugin.tempo.tap (milliseconds);
    else if (target == "metronome")
        plugin.setMetronome (! plugin.tempo.metronome);
    else if (target == "record")
        plugin.toggleRecord();
    else if (target == "play")
        plugin.togglePlay();
    else if (target.startsWith ("drum"))
        performDrums (target);
    else if (onWindow != nullptr)
        onWindow (target);

    if (studio.getMessage().isError)
        ++revision;
}

void MidiControl::performDrums (const juce::String& action)
{
    auto& studio = plugin.studio;

    if (action == "drums")
    {
        // The drummer needs a moment to set up.
        if (! studio.usesDrums() && ! studio.isRecording())
        {
            studio.stop();
            auto settings = studio.getSettings();
            settings.backing = Studio::Backing::drums;
            studio.setSettings (settings);
        }

        if (studio.hasBacking())
            return plugin.togglePlay();

        drumsWantedUntil = juce::Time::getMillisecondCounter() + 10000;
        startTimer (50);
        return;
    }

    if (! studio.usesDrums())
        return;

    const auto& song = studio.getSettings().drums;
    auto& drums = studio.getDrums();

    if (action == "drum_fill")
    {
        drums.playFill();
    }
    else if (action == "drum_way" && ! song.usesParts)
    {
        auto settings = studio.getSettings();
        settings.drums.way = 1 - settings.drums.way;
        studio.setSettings (settings);
    }
    else if (action == "drum_next" && song.usesParts && ! song.parts.empty())
    {
        const auto from = drums.getWantedPart() >= 0 ? drums.getWantedPart() : drums.getPart();
        drums.jumpTo ((juce::jmax (0, from) + 1) % (int) song.parts.size());
    }
}
}
