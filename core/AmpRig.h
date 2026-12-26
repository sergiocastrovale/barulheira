#pragma once

#include "Amp.h"
#include "Cabinet.h"

namespace barulheira
{
/** One or two amps, each with a cabinet.

    One amp plays on both sides and keeps them apart. Two are connected as the plugin listens: in mono one after the
    other, so the first with its cabinet drives the second, and in stereo side by side, the first hears the left side and
    the second the right one. Where they play is up to their Pan. An amp that is switched off counts as not there. Without any, the signal passes.

    An amp is built on the message thread and handed to the audio thread, which changes amps and cables in silence and
    hands the old amp back.
*/
class AmpRig final : private juce::Timer
{
public:
    static constexpr int slots = 2;
    static constexpr auto id = "amps";                      // its place in the order of the board

    /** What a slot holds. Empty text means nothing. */
    struct Choice
    {
        juce::String amp, cab;
        std::shared_ptr<const CabFile> file;

        bool operator== (const Choice& o) const             { return amp == o.amp && cab == o.cab && getPath() == o.getPath(); }
        juce::String getPath() const                        { return file != nullptr ? file->path : juce::String(); }
    };

    using Choices = std::array<Choice, slots>;

    /** Which amps the signal goes through, and how. */
    enum class Wiring { none, first, second, series, sides };

    explicit AmpRig (ParameterState&);
    ~AmpRig() override;

    /** "amp1" and "amp2", and the same for people. */
    static juce::String slotID (int slot);
    static juce::String slotName (int slot);
    static void addParameters (std::vector<ParameterList>&);

    /** The amp of a new project. */
    static Choices ofNewProject();

    /** For the message thread. Unknown amps and cabinets count as nothing. */
    void set (const Choices&);
    const Choices& get() const                              { return choices; }
    static int count (const Choices&);
    bool isEmpty() const                                    { return count (choices) == 0; }
    Wiring getWiring() const;
    /** False for two amps in mono, which play into each other, and on a mono track. Then Pan does nothing. */
    bool canPan() const                                     { return channels != 1 && (mono < 0.5f || count (choices) < slots); }
    /** Where a slot plays: -1 left, 1 right, 0 both sides alike. */
    int getSide (int slot) const;

    void prepare (double sampleRate, int maximumBlock, int channels);
    void process (juce::AudioBuffer<float>&, const Transport&);
    /** Instead of process(), while nobody hears it. Changes of the amps still arrive. Needs a reset() afterwards. */
    void skip();
    void reset();

    /** The same for every kind of amp, for mono and stereo, and for amps that are off. Only a second amp adds to it. */
    int getLatency() const                                  { return latencyWith (count (choices)); }
    /** The same for what the audio thread plays right now. */
    int getSoundingLatency() const                          { return latencyWith ((states[0]->amp != nullptr ? 1 : 0) + (states[1]->amp != nullptr ? 1 : 0)); }
    int getMaximumLatency() const                           { return latencyWith (slots); }

    /** Follows the knobs of the microphones and frees amps that are no longer in use. Runs by itself while the message
        thread is alive. Not for the audio thread, unless it has all the time it wants. */
    void refresh();

private:
    static constexpr double fadeSeconds = 0.010;

    struct SlotState
    {
        SlotState (ParameterState&, const juce::String& slot);
        bool isPlaying() const                              { return amp != nullptr && on > 0.5f; }

        const std::atomic<float> &on, &level, &pan;
        std::unique_ptr<Amp> amp;                           // belongs to the audio thread
        std::unique_ptr<Amp> incoming;                      // guarded by handOver. After the swap this is the old one
        std::atomic<bool> waiting { false };
        juce::SmoothedValue<float> gain, place;             // place: -1 left, 1 right
        Cabinet cabinet;
        juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> padding { 64 };   // up to the latency of the slowest amp
    };

    void timerCallback() override                           { refresh(); }
    int latencyWith (int amps) const                        { return juce::jmax (1, amps) * ampLatency; }
    Wiring wiringOf (bool firstPlays, bool secondPlays) const;
    std::unique_ptr<Amp> build (int slot, const Choice&) const;
    void take (SlotState&);
    void rewire();
    void play (SlotState&, juce::AudioBuffer<float>&, const Transport&);
    float placeOf (const SlotState&) const;

    ParameterState& params;
    const std::atomic<float>& mono;
    juce::CriticalSection building;                         // some hosts prepare on another thread than the message thread
    Choices choices;
    std::array<std::unique_ptr<SlotState>, slots> states;
    juce::SpinLock handOver;                                // one for all slots, so that never only half of a change is taken. The audio thread only ever tries it

    double sampleRate = 0.0;
    int maximumBlock = 0, channels = 0;
    int ampLatency = 0;                                     // of the slowest amp. The others wait for as long
    Wiring wiring = Wiring::none;                           // now, for the audio thread
    juce::SmoothedValue<float> fade;                        // around a change of it, or of an amp
    juce::AudioBuffer<float> right;                         // the way through the second amp in stereo
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> skipped { slots * 64 };   // the delay of amps that the signal does not go through

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AmpRig)
};
}
