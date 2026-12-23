// Checks for the pedals that are models of a circuit.
#pragma once

#include "Testing.h"

#include "dsp/Section.h"

template <typename Circuit>
struct SpiceCase { const char* name; typename Circuit::Controls controls; double limitDb; };

/** steps: how many the circuit takes for every sample of the reference. The plugin runs overdrives at 384 kHz
    and the others at 192 kHz. setUp gets every circuit before it starts. */
template <typename Circuit>
void circuitAgainstSpice (const juce::String& pedal, const std::vector<SpiceCase<Circuit>>& cases, int steps = 2,
                          const std::function<void (Circuit&, const juce::String&)>& setUp = {})
{
    using barulheira::dsp::circuit::Pair;

    for (const auto& c : cases)
    {
        Circuit circuit;
        if (setUp)
            setUp (circuit, c.name);
        circuit.prepare (spiceRate * steps, c.controls);
        auto sidesAgree = true;

        againstSpice (pedal + "_" + c.name, steps, c.limitDb, [&] (double* volts)
        {
            for (int k = 0; k < steps; ++k)
            {
                std::array<double, Pair::size> sides;
                circuit.process (Pair (volts[k])).store (sides.data());
                volts[k] = sides[0];
                sidesAgree = sidesAgree && juce::exactlyEqual (sides[0], sides[1]);
            }
        });

        check (sidesAgree, "left and right are the same circuit in " + pedal + " " + c.name);
        circuit.forAll ([&] (auto& section) { check (section.worstIterations < section.maxIterations, "equations solved for every sample of " + pedal + " " + c.name); });
    }
}

//==============================================================================
/** What the general checks need to know about a pedal. */
struct Subject
{
    juce::String id;
    Settings typical, loudest;
    std::vector<std::pair<double, double>> aliasing;    // tone in Hz, limit in dB
    double costLimit;
    int parts = 1;          // see spectrum()
    double sidesDb = -70.0; // how exactly stereo and mono agree. They are solved together, so not to the last bit
    double seconds = 1.5;   // until turned knobs have settled. The supply of an amp takes longer
};

/** Left and right are solved together. One side may not be heard in the other. */
inline void separateSides (const Subject& s, double rate)
{
    auto stereo = noise (2, 24000, 0.2f);
    const auto input = stereo;
    Rig (s.id, rate, 2, 256, s.typical).run (stereo);

    for (int ch = 0; ch < 2; ++ch)
    {
        Buffer mono (1, input.getNumSamples());
        mono.copyFrom (0, 0, input, ch, 0, input.getNumSamples());
        Rig (s.id, rate, 1, 256, s.typical).run (mono);
        const auto db = toDb (maxDifference (Buffer (stereo.getArrayOfWritePointers() + ch, 1, input.getNumSamples()), mono) / mono.getMagnitude (0, input.getNumSamples()));
        check (db < s.sidesDb, s.id + " in stereo equals mono, channel " + juce::String (ch) + ": " + juce::String (db, 1) + " dB at " + juce::String (rate));
    }

    Buffer oneSide (2, 24000);
    oneSide.clear();
    oneSide.copyFrom (0, 0, input, 0, 0, 24000);
    Rig (s.id, rate, 2, 256, s.loudest).run (oneSide);
    const auto leak = toDb (oneSide.getMagnitude (1, 0, 24000));
    check (leak < -115.0, "nothing of the left side in the right one of " + s.id + ": " + juce::String (leak, 1) + " dB at " + juce::String (rate));
}

inline void delay (const Subject& s, double rate)
{
    Rig rig (s.id, rate, 2, 512, s.typical);
    const auto samples = rig.plugin.getLatencySamples();
    check (samples >= 0 && samples < 0.0005 * rate, "delay of " + s.id + " stays below half a millisecond: " + juce::String (samples) + " at " + juce::String (rate));
}

/** Switches in silence, where only the switch itself could be heard. */
inline void quietSwitches (const Subject& s, double rate)
{
    std::vector<juce::String> switches { "on", "bypass" };
    if (s.typical.contains ("clipping"))
        switches.push_back ("clipping");

    for (const auto& id : switches)
    {
        Rig rig (s.id, rate, 1, 64, s.loudest);
        Buffer audio (1, (int) rate);
        audio.clear();
        const auto half = (int) rate / 2 / 64 * 64;
        rig.run (audio, 0, half);
        rig.apply ({ { id, rig.parameter (id).getValue() > 0.5f ? 0.0f : 1.0f } });
        rig.run (audio, half);
        const auto db = toDb (audio.getMagnitude (0, audio.getNumSamples()));
        check (db < -80.0, "no click from " + s.id + " " + id + ": " + juce::String (db, 1) + " dB at " + juce::String (rate));
    }
}

/** A knob that is turned must arrive at the same sound as one that was there from the start. */
inline void turningKnobs (const Subject& s, double rate)
{
    auto turned = sine (rate, 1, s.seconds, 220.0, -20.0), fixed = turned;
    Rig rig (s.id, rate, 1, 128, s.typical);
    const auto third = (int) (0.5 * rate) / 128 * 128;
    rig.run (turned, 0, third);
    rig.apply (s.loudest);
    rig.run (turned, third);
    Rig (s.id, rate, 1, 128, s.loudest).run (fixed);

    const auto from = (int) ((s.seconds - 0.1) * rate), count = turned.getNumSamples() - from;

    // Not the largest difference: on the steep edges of a distorted tone a microsecond is a lot, and nobody hears it.
    const auto loud = fixed.getRMSLevel (0, from, count);
    fixed.addFrom (0, from, turned, 0, from, count, -1.0f);
    const auto db = toDb (fixed.getRMSLevel (0, from, count) / loud);
    check (db < -40.0, "turned knobs of " + s.id + " arrive: " + juce::String (db, 1) + " dB at " + juce::String (rate));
}
