#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

namespace barulheira
{
class Plugin;

/** Four sounds of one preset, one for each part of a song. They share the pedals, the amps and the cabinets, but each has
    its own knobs and switches. Input level, limiter, bypass and mono/stereo are the same in all of them.

    The one that plays is in the parameters, and the others are kept here. One that was never changed counts as not used,
    and is a copy of the one you come from. The first one is always used.

    The parameter "scene" tells which one plays, so a DAW can choose it. It takes effect on the message thread, a few
    milliseconds later.
*/
class Scenes final : private juce::AudioProcessorValueTreeState::Listener,
                     private juce::AsyncUpdater
{
public:
    static constexpr int count = 4;
    static constexpr auto parameterID = "scene";

    /** Of all parameters, 0 to 1. Nothing: not used. */
    using Values = std::shared_ptr<const std::vector<float>>;

    struct State
    {
        int current = 0;
        std::array<juce::String, count> names;
        std::array<Values, count> others;       // without the current one
        Values origin;                          // of the current one, if it was not used when it was entered

        bool operator== (const State&) const = default;
    };

    explicit Scenes (Plugin&);
    ~Scenes() override;

    int getCurrent() const;
    juce::String getName (int scene) const;
    bool isUsed (int scene) const;
    /** Whether there is more than the first one. */
    bool areUsed() const;
    /** Nothing if it is not used. */
    Values get (int scene) const;

    /** Does not count as a step to undo, because that would soon fill the list. Undo goes back to the scene by itself. */
    void go (int scene);
    void setName (int scene, const juce::String&);
    void copy (int from, int to);
    /** Without values, a scene is not used any more. */
    void set (int scene, const Values&);
    /** After a pedal or an amp was added: gives all scenes those parameters of the current one. */
    void spread (const std::function<bool (const juce::String& parameterID)>& wanted);

    State getState() const;
    /** For a preset, whose first scene is in the parameters already. */
    void setState (const State&);
    /** Does again what made the second state out of the first one. */
    void change (const State& from, const State& to);
    /** The same as go(), for a sound that nobody hears. */
    void go (State&, std::vector<float>& playing, int scene) const;

    /** Of a project. It only holds what is different from the scene that plays. */
    juce::var toVar() const;
    /** The parameters come first. Can be called on any thread. */
    void fromVar (const juce::var&);
    /** While the parameters of a project are being read, they do not change the scene. */
    void setLoading (bool isLoading)                            { loading = isLoading; }

    /** False for what is the same in all scenes. */
    bool belongs (int index) const                              { return belonging[(size_t) index]; }

    /** Follows the parameter at once, for tests. */
    void refresh()                                              { handleUpdateNowIfNeeded(); }

private:
    void parameterChanged (const juce::String&, float) override { triggerAsyncUpdate(); }
    void handleAsyncUpdate() override                           { if (! loading) go (wanted()); }
    int wanted() const;
    bool isUsed (const State&, int scene) const;
    std::vector<float> look() const;
    void apply (const std::vector<float>&);

    Plugin& plugin;
    juce::RangedAudioParameter& parameter;
    std::vector<bool> belonging;
    mutable juce::CriticalSection lock;                         // some hosts load and save projects on another thread
    State state;
    std::atomic<bool> loading { false };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Scenes)
};
}
