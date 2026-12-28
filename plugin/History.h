#pragma once

#include "AmpRig.h"
#include "Scenes.h"

#include <juce_audio_processors/juce_audio_processors.h>

#include <optional>
#include <set>

namespace barulheira
{
class Plugin;

/** Undo, redo, and two sounds to compare, A and B. Each of them has all its scenes.

    Only what somebody does in the window counts, not what the DAW automates. A step remembers the controls that it
    moved and leaves all others alone, so undoing it does not touch the automated ones.

    Lives as long as the plugin and is not saved with the project. For the message thread, apart from clear().
*/
class History final : private juce::AudioProcessorListener
{
public:
    static constexpr int maximumSteps = 200;

    explicit History (Plugin&);
    ~History() override;

    /** Turns what was done since the last call into a step. Call it regularly while the window is open. */
    void update();
    /** After another scene was chosen, which is not a step. Undoing a step goes back to the scene in which it was done. */
    void follow();
    /** Forgets everything, at the next update. For a project that was just loaded. */
    void clear()                                { forget = true; }
    /** Lets go of controls that were held when the window closed. */
    void letGo()                                { held.clear(); }

    bool canUndo() const                        { return position > 0; }
    bool canRedo() const                        { return position < steps.size(); }
    /** What the step did, for people. */
    juce::String getUndoText() const            { return canUndo() ? steps[position - 1].what : juce::String(); }
    juce::String getRedoText() const            { return canRedo() ? steps[position].what : juce::String(); }
    void undo();
    void redo();

    /** 0 is A, 1 is B. */
    int getSide() const                         { return side; }
    static juce::String sideName (int s)        { return s == 0 ? "A" : "B"; }
    /** Goes to the other sound. The first time that is a copy of this one. Input level and bypass stay as they are, and
        so does mono/stereo unless one of the sounds has several amps. */
    void switchSide();
    void copyToOtherSide();

    /** Remembers the sound of now, to go back to it later. Another preset, project or side takes its place. */
    void mark();
    void unmark()                               { marked.reset(); }
    /** Whether backToMark() would do anything. */
    bool hasChangedSinceMark() const;
    /** Back to the pedals, amps and cabinets of the mark, with all that belongs to the amps, and what was switched on. The
        knobs of pedals stay. This is one step. */
    void backToMark();

private:
    /** Everything besides the parameters. */
    struct Setup
    {
        juce::StringArray board;
        AmpRig::Choices amps;
        juce::String preset;
        Scenes::State scenes;
        int side = 0;

        bool hasSameParts (const Setup& o) const    { return board == o.board && amps == o.amps; }
        bool isLike (const Setup& o) const          { return hasSameParts (o) && scenes == o.scenes && side == o.side; }
    };

    struct Sound
    {
        std::vector<float> values;              // of all parameters, 0 to 1
        Setup setup;
    };

    struct Move
    {
        int parameter;
        float before, after;
    };

    struct Step
    {
        std::vector<Move> moves;
        Setup before, after;
        juce::String what;
    };

    void audioProcessorParameterChanged (juce::AudioProcessor*, int, float) override                {}
    void audioProcessorChanged (juce::AudioProcessor*, const ChangeDetails&) override               {}
    void audioProcessorParameterChangeGestureBegin (juce::AudioProcessor*, int parameter) override  { held.insert (parameter); touched.insert (parameter); }
    void audioProcessorParameterChangeGestureEnd (juce::AudioProcessor*, int parameter) override    { held.erase (parameter); }

    Sound look() const;
    bool isMarked (int parameter) const;        // whether backToMark() moves it
    juce::RangedAudioParameter& parameter (int index) const;
    juce::String describe (const Step&) const;
    void add (Step);
    void apply (const Step&, bool forwards);
    void enter (const Setup& from, const Setup& to);

    Plugin& plugin;
    std::atomic<bool> forget { true };
    std::set<int> held, touched;                // parameters
    Sound known;                                // at the last look
    std::vector<Step> steps;
    size_t position = 0;                        // so many of them are done, the rest are undone
    juce::uint32 lastTurn = 0;                  // when the last step moved its only control. 0: do not add to it
    int side = 0;
    std::optional<Sound> marked;
    std::optional<Sound> other;                 // the sound of the side that is not heard. Without it both are the same

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (History)
};
}
