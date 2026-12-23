#pragma once

#include "Parameters.h"
#include "PedalLayout.h"
#include "dsp/SmoothedSwitch.h"

#include <juce_dsp/juce_dsp.h>

namespace barulheira
{
/** Where the DAW is in the song. */
struct Transport
{
    double beatsPerMinute = 0.0;            // 0: the DAW does not tell
    double beat = 0.0;                      // quarter notes since the start of the song
    bool playing = false;
};

/** One effect on the board: its sound and its panel.

    A pedal implements prepareEffect(), processEffect(), resetEffect() and createLayout().
    Switching it on and off, delay matching and recovery from broken input are done here.
*/
class Pedal
{
public:
    Pedal (ParameterState&, juce::String pedalID);
    virtual ~Pedal() = default;

    virtual PedalLayout createLayout() = 0;

    /** Allocates everything. Call while no audio is running. */
    void prepare (double sampleRate, int maximumBlock, int channels);

    /** Processes at most maximumBlock samples in place. While switched off this only delays.
        The transport tells the position of the first sample. */
    void process (juce::AudioBuffer<float>&, const Transport& = {});

    /** Forgets the past and jumps to the present knob positions. Safe while audio is running. */
    void reset();

    int getLatency() const                                      { return latency; }
    const juce::String& getID() const                           { return id; }

    /** Full parameter ID of one of this pedal's own controls. */
    juce::String parameterID (const juce::String& control) const { return id + "_" + control; }

protected:
    /** Sizes from the last prepare(). */
    double sampleRate = 48000.0;
    int maximumBlock = 0, channels = 0;

    /** Valid in processEffect(). */
    Transport transport;

    virtual void prepareEffect() = 0;
    virtual void processEffect (juce::AudioBuffer<float>&) = 0;
    virtual void resetEffect() = 0;

    /** Call from prepareEffect() if the effect delays the signal. The clean signal is delayed to match. */
    void setEffectLatency (int samples)                         { latency = samples; }

    /** Real-time safe read of a control in its own units. */
    const std::atomic<float>& raw (const char* control) const   { return *params.getRawParameterValue (parameterID (control)); }

private:
    ParameterState& params;
    const juce::String id;
    const std::atomic<float>& power;

    dsp::SmoothedSwitch wetness;
    juce::AudioBuffer<float> dry;
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::None> dryDelay { 1 };
    int latency = 0;
    bool asleep = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Pedal)
};

/** What the board needs to know about a kind of pedal before one exists. */
struct PedalType
{
    juce::String id, name;                  // the id is part of every saved project
    juce::Colour colour;                    // of its icon
    bool on;                                // in a new project
    void (*addParameters) (ParameterList&);
    std::unique_ptr<Pedal> (*create) (ParameterState&);
};
}
