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

    auto delay = 0.0;
    Circuit().forAll ([&] (const auto& section) { if constexpr (requires { section.delay; }) delay += section.delay; });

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
        }, delay);

        check (sidesAgree, "left and right are the same circuit in " + pedal + " " + c.name);
        circuit.forAll ([&] (auto& section) { check (section.worstIterations < section.maxIterations, "equations solved for every sample of " + pedal + " " + c.name); });
    }
}

/** Level of the harmonics that a circuit makes of a tone, in dB, and at last of everything between them. */
template <typename Circuit>
std::vector<double> harmonicsOf (Circuit& circuit, int bin, double volts, int count)
{
    using Pair = barulheira::dsp::circuit::Pair;
    constexpr int order = 15, n = 1 << order;
    std::vector<float> data (2 * n, 0.0f);

    for (int i = 0; i < 3 * n; ++i)
    {
        std::array<double, Pair::size> out;
        circuit.process (Pair (volts * std::sin (juce::MathConstants<double>::twoPi * bin * i / n))).store (out.data());
        data[(size_t) (i % n)] = (float) out[0];
    }

    juce::dsp::FFT (order).performFrequencyOnlyForwardTransform (data.data(), true);
    std::vector<double> levels;
    auto rest = 0.0;

    for (int k = 1; k <= count; ++k)
        levels.push_back (toDb (data[(size_t) (k * bin)] * 2.0f / n));

    for (int k = 1; k < (int) (20000.0 / 192000.0 * n); ++k)
        if (k % bin != 0)
            rest += juce::square ((double) data[(size_t) k] * 2.0 / n);

    levels.push_back (10.0 * std::log10 (rest + 1.0e-30));
    return levels;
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
    double sidesDb = -100.0; // how exactly stereo and mono agree. They are solved together, so not to the last bit
    double seconds = 1.5;   // until turned knobs have settled. The supply of an amp takes longer
    double leakDb = -115.0; // the most that a loud side may leave in a silent one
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
        // Not the largest difference, for the reason given in turningKnobs().
        const auto loud = mono.getRMSLevel (0, 0, input.getNumSamples());
        mono.addFrom (0, 0, stereo, ch, 0, input.getNumSamples(), -1.0f);
        const auto db = toDb (mono.getRMSLevel (0, 0, input.getNumSamples()) / loud);
        std::cout << s.id << " stereo against mono: " << juce::String (db, 1) << " dB" << std::endl;
        check (db < s.sidesDb, s.id + " in stereo equals mono, channel " + juce::String (ch) + ": " + juce::String (db, 1) + " dB at " + juce::String (rate));
    }

    Buffer oneSide (2, 24000);
    oneSide.clear();
    oneSide.copyFrom (0, 0, input, 0, 0, 24000);
    Rig (s.id, rate, 2, 256, s.loudest).run (oneSide);
    const auto leak = toDb (oneSide.getMagnitude (1, 0, 24000));
    check (leak < s.leakDb, "nothing of the left side in the right one of " + s.id + ": " + juce::String (leak, 1) + " dB at " + juce::String (rate));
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

inline void aliasing (const Subject& s, double rate)
{
    for (const auto& [hz, limit] : s.aliasing)
    {
        const auto measured = spectrum (s.id, rate, hz, -12.0, s.loudest, s.parts).restDb;
        const auto where = "aliasing of " + s.id + " at " + juce::String (rate) + ", " + juce::String (hz) + " Hz: " + juce::String (measured, 1) + " dB";
        std::cout << where << std::endl;
        check (measured < limit, where);
    }
}

/** Everything that holds for every pedal. */
inline void checksFor (const Subject& s, double rate)
{
    aliasing (s, rate);
    separateSides (s, rate);
    delay (s, rate);
    quietSwitches (s, rate);
    turningKnobs (s, rate);
    silence (s.id, rate, s.loudest);
    robustness (s.id, rate, s.loudest);
    blockSizeIndependence (s.id, rate, s.typical, 1.0e-6);
}

//==============================================================================
/** Level of the fundamental, or of a harmonic, of a quiet tone. */
struct Listener
{
    const Subject& subject;
    double rate;

    double level (const Settings& changes, double hz, double peakDb = -50.0, size_t harmonic = 0) const
    {
        return spectrum (subject.id, rate, hz, peakDb, with (subject.typical, changes)).harmonicDb[harmonic];
    }

    /** How much more of a tone is left when a control goes from fully left to fully right. */
    double range (const juce::String& control, double hz, const Settings& others = {}) const
    {
        return level (with (others, { { control, 100.0f } }), hz) - level (with (others, { { control, 0.0f } }), hz);
    }

    void between (double value, double low, double high, const juce::String& what) const
    {
        check (value >= low && value <= high, subject.id + ": " + what + " " + juce::String (value, 1) + " dB, expected " + juce::String (low) + " to " + juce::String (high) + ", at " + juce::String (rate));
    }
};

/** How much of a processor it takes. */
inline void cost (const Subject& s)
{
    processingCost (s.id, s.id, s.typical, s.costLimit);
    processingCost (s.id, s.id + " at its loudest", s.loudest, s.costLimit);
}
