#pragma once

#include "Amp.h"
#include "Cabinet.h"

namespace barulheira
{
/** Up to three amps side by side, each with a cabinet: left, centre and right.

    The left amp hears the left channel and is only heard on the left, the right one likewise. The centre amp plays
    on both sides and keeps them apart. A switched-off amp is silent. Without any amp that is on, the signal passes.

    An amp is built on the message thread and handed to the audio thread, which fades it in and hands the old one back.
*/
class AmpRig final : private juce::Timer
{
public:
    enum Slot { left, centre, right };
    static constexpr int slots = 3;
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

    explicit AmpRig (ParameterState&);
    ~AmpRig() override;

    /** "left", "centre" and "right", and the same for people. */
    static juce::String slotID (int slot);
    static juce::String slotName (int slot);
    static void addParameters (std::vector<ParameterList>&);

    /** The amp of a new project. */
    static Choices ofNewProject();

    /** For the message thread. Unknown amps and cabinets count as nothing. */
    void set (const Choices&);
    const Choices& get() const                              { return choices; }
    bool isEmpty() const;

    void prepare (double sampleRate, int maximumBlock, int channels);
    void process (juce::AudioBuffer<float>&, const Transport&);
    void reset();

    /** The same for every choice of amps, so changing them never disturbs the other tracks of the DAW. */
    int getLatency() const                                  { return latency; }

    /** Follows the knobs of the microphones and frees amps that are no longer in use. Runs by itself while the message
        thread is alive. */
    void refresh();

private:
    static constexpr double fadeSeconds = 0.010;

    struct SlotState
    {
        SlotState (ParameterState&, const juce::String& slot);

        const std::atomic<float> &on, &level;
        std::unique_ptr<Amp> amp;                           // belongs to the audio thread
        std::unique_ptr<Amp> incoming;                      // guarded by handOver. After the swap this is the old one
        juce::SpinLock handOver;                            // the audio thread only ever tries it
        std::atomic<bool> waiting { false };
        juce::SmoothedValue<float> fade;                    // around a swap
        juce::SmoothedValue<float> gain;
        int idle = 0;                                       // samples since the amp was switched off
        Cabinet cabinet;
        juce::AudioBuffer<float> audio;
        juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> padding { 64 };   // up to the latency of the slowest amp
    };

    void timerCallback() override                           { refresh(); }
    int channelsOf (int slot) const                         { return slot == centre ? channels : 1; }
    std::unique_ptr<Amp> build (int slot, const Choice&) const;
    void take (SlotState&);
    void process (int slot, const juce::AudioBuffer<float>& in, const Transport&);

    ParameterState& params;
    juce::CriticalSection building;                         // some hosts prepare on another thread than the message thread
    Choices choices;
    std::array<std::unique_ptr<SlotState>, slots> states;

    double sampleRate = 0.0;
    int maximumBlock = 0, channels = 0, latency = 0;
    juce::AudioBuffer<float> mix;
    dsp::SmoothedSwitch passing;                            // the signal, while no amp is on
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> passingDelay { 64 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AmpRig)
};
}
