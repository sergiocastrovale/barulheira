#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

#include <optional>

namespace barulheira
{
class Plugin;

/** Foot switches and expression pedals for the app. In a DAW, the DAW does this.

    A target is a control or something to do. "parameter:pelo_on" is a control, "preset:Heavy/Djent Machine" a preset, and
    the others are in actions(). Each has at most one source, but one source can have many targets. The list is in a file
    beside the presets, and is the same for all of them.

    Messages arrive on a thread of their own and are used on the message thread. All else is for the message thread.
*/
class MidiControl final : private juce::AsyncUpdater,
                          private juce::Timer
{
public:
    /** What a switch or pedal sends. */
    struct Source
    {
        enum class Kind { control, note, program };
        Kind kind = Kind::control;
        int channel = 1, number = 0;                            // 1 to 16, 0 to 127

        bool operator== (const Source&) const = default;
        juce::String toText() const;
    };

    struct Assignment
    {
        juce::String target;
        Source source;
        /** For a switch. False: it sends something when it is pressed and when it is released, or it is a pedal that goes
            through all values. True: each message is a press. */
        bool everyMessage = false;
        float lowest = 0.0f, highest = 1.0f;                    // for a knob: where it is at both ends of the pedal
    };

    struct Action { juce::String id, name; };
    static const std::vector<Action>& actions();

    /** file: where the list is. */
    MidiControl (Plugin&, juce::File file);
    ~MidiControl() override;

    static juce::String parameterTarget (const juce::String& id)    { return "parameter:" + id; }
    static juce::String presetTarget (const juce::String& path)     { return "preset:" + path; }
    static juce::String sceneTarget (int scene)                     { return "scene" + juce::String (scene + 1); }

    /** For people. */
    juce::String nameOf (const juce::String& target) const;
    /** Whether it follows a pedal. Everything else happens when a switch is pressed. */
    bool isKnob (const juce::String& target) const;

    const std::vector<Assignment>& get() const                  { return assignments; }
    const Assignment* find (const juce::String& target) const;
    void change (const juce::String& target, const std::function<void (Assignment&)>&);
    void remove (const juce::String& target);

    /** The next message belongs to this target. */
    void learn (const juce::String& target);
    void stopLearning();
    /** Empty if it does not wait for a message. */
    const juce::String& getLearning() const                     { return learning; }

    /** Goes up when the list, the devices or what is learned change. */
    int getRevision() const                                     { return revision; }
    /** The last message for people, and how many there were. */
    const juce::String& getLastMessage() const                  { return lastMessage; }
    int getMessages() const                                     { return messages; }
    /** Why the last thing did not work. */
    const juce::String& getError() const                        { return error; }

    /** What the app found. busy: those that another program holds. */
    void setDevices (const juce::StringArray& open, const juce::StringArray& busy);
    const juce::StringArray& getDevices() const                 { return devices; }
    const juce::StringArray& getBusyDevices() const             { return busyDevices; }

    /** What only the window can do: "tuner" and "live". */
    std::function<void (const juce::String& action)> onWindow;

    /** Another try to open those that are busy. */
    std::function<void()> onLookAgain;

    /** A message from any device, on any thread. */
    void receive (const juce::MidiMessage&);

    /** For tests: uses all messages that arrived, and ends the wait for a second one. */
    void refresh (bool endWait = false);

private:
    struct Event
    {
        Source source;
        float value;                                            // 0 to 1
        double milliseconds;
    };

    static constexpr int secondMessageMs = 1200;

    void handleAsyncUpdate() override;
    void timerCallback() override;
    void use (const Event&);
    void learnFrom (const Event&);
    void finishLearning (bool everyMessage);
    void perform (const juce::String& target, double milliseconds);
    void performDrums (const juce::String& action);
    juce::RangedAudioParameter* parameterOf (const juce::String& target) const;
    void read();
    void changed();

    Plugin& plugin;
    const juce::File file;
    std::vector<Assignment> assignments;
    std::vector<Source> pressed;                                // those that are down now

    juce::CriticalSection lock;
    std::vector<Event> arrived;

    juce::String learning, lastMessage, error;
    std::optional<Source> heard;                                // while learning
    juce::uint32 heardAt = 0, drumsWantedUntil = 0;
    juce::StringArray devices, busyDevices;
    int revision = 0, messages = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiControl)
};
}
