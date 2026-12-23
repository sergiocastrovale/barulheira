// Measures the pedals that are nothing but their circuit: Crista, Fado and Bruto.

#include "Testing.h"

#include "BrutoCircuit.h"
#include "CristaCircuit.h"
#include "FadoCircuit.h"

namespace
{
using barulheira::BrutoCircuit;
using barulheira::CristaCircuit;
using barulheira::FadoCircuit;

template <typename Circuit>
struct SpiceCase { const char* name; typename Circuit::Controls controls; double limitDb; };

template <typename Circuit>
void circuitAgainstSpice (const juce::String& pedal, const std::vector<SpiceCase<Circuit>>& cases)
{
    using barulheira::dsp::circuit::Pair;
    constexpr int steps = 2;        // the plugin runs its circuits at 384 kHz too

    for (const auto& c : cases)
    {
        Circuit circuit;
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
};

const Subject crista { "crista",
                       { { "level", 50.0f }, { "tone", 50.0f }, { "gain", 60.0f }, { "clipping", 0.0f } },
                       { { "level", 100.0f }, { "tone", 100.0f }, { "gain", 100.0f }, { "clipping", 1.0f } },
                       { { 440.0, -80.0 }, { 1318.5, -66.0 }, { 2637.0, -60.0 } }, 8.0 };

const Subject fado { "fado",
                     { { "level", 50.0f }, { "tone", 50.0f }, { "gain", 60.0f } },
                     { { "level", 100.0f }, { "tone", 100.0f }, { "gain", 100.0f } },
                     { { 440.0, -68.0 }, { 1318.5, -54.0 }, { 2637.0, -48.0 } }, 25.0 };

const Subject bruto { "bruto",
                      { { "volume", 50.0f }, { "bass", 50.0f }, { "treble", 50.0f }, { "presence", 50.0f }, { "tight", 40.0f }, { "gain", 60.0f }, { "trim", 50.0f } },
                      { { "volume", 100.0f }, { "bass", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "tight", 0.0f }, { "gain", 100.0f }, { "trim", 100.0f } },
                      { { 440.0, -64.0 }, { 1318.5, -46.0 }, { 2637.0, -50.0 } }, 16.0 };

void aliasing (const Subject& s, double rate)
{
    for (const auto& [hz, limit] : s.aliasing)
    {
        const auto measured = spectrum (s.id, rate, hz, -12.0, s.loudest).restDb;
        const auto where = "aliasing of " + s.id + " at " + juce::String (rate) + ", " + juce::String (hz) + " Hz: " + juce::String (measured, 1) + " dB";
        std::cout << where << std::endl;
        check (measured < limit, where);
    }
}

/** Left and right are solved together. One side may not be heard in the other. */
void separateSides (const Subject& s, double rate)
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
        check (db < -70.0, s.id + " in stereo equals mono, channel " + juce::String (ch) + ": " + juce::String (db, 1) + " dB at " + juce::String (rate));
    }

    Buffer oneSide (2, 24000);
    oneSide.clear();
    oneSide.copyFrom (0, 0, input, 0, 0, 24000);
    Rig (s.id, rate, 2, 256, s.loudest).run (oneSide);
    const auto leak = toDb (oneSide.getMagnitude (1, 0, 24000));
    check (leak < -150.0, "nothing of the left side in the right one of " + s.id + ": " + juce::String (leak, 1) + " dB at " + juce::String (rate));
}

void delay (const Subject& s, double rate)
{
    Rig rig (s.id, rate, 2, 512, s.typical);
    const auto samples = rig.plugin.getLatencySamples();
    check (samples > 0 && samples < 0.0005 * rate, "delay of " + s.id + " stays below half a millisecond: " + juce::String (samples) + " at " + juce::String (rate));
}

/** Switches in silence, where only the switch itself could be heard. */
void quietSwitches (const Subject& s, double rate)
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
void turningKnobs (const Subject& s, double rate)
{
    auto turned = sine (rate, 1, 1.5, 220.0, -20.0), fixed = turned;
    Rig rig (s.id, rate, 1, 128, s.typical);
    const auto third = (int) (0.5 * rate) / 128 * 128;
    rig.run (turned, 0, third);
    rig.apply (s.loudest);
    rig.run (turned, third);
    Rig (s.id, rate, 1, 128, s.loudest).run (fixed);

    const auto from = (int) (1.4 * rate), count = turned.getNumSamples() - from;
    const auto db = toDb (maxDifference (Buffer (turned.getArrayOfWritePointers(), 1, from, count), Buffer (fixed.getArrayOfWritePointers(), 1, from, count))
                          / fixed.getMagnitude (from, count));
    check (db < -40.0, "turned knobs of " + s.id + " arrive: " + juce::String (db, 1) + " dB at " + juce::String (rate));
}

void checksFor (const Subject& s, double rate)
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

void cristaChecks (double rate)
{
    checksFor (crista, rate);
    const Listener ears { crista, rate };

    // Gain resistor from 47k to 1.047M in the feedback loop.
    ears.between (ears.range ("gain", 700.0), 20.0, 27.5, "Gain adds");
    ears.between (ears.range ("tone", 5000.0) - ears.range ("tone", 100.0), 12.0, 40.0, "Tone brightens by");

    // Without diodes only the supply limits it, so that is the loudest, and one pair of silicon diodes the quietest.
    const auto loudness = [&] (float clipping) { return spectrum ("crista", rate, 220.0, -10.0, with (crista.typical, { { "clipping", clipping }, { "gain", 100.0f } })).harmonicsDb; };
    const auto led = loudness (0.0f), open = loudness (1.0f), silicon = loudness (2.0f);
    ears.between (open - led, 3.0, 20.0, "no diodes against LEDs");
    ears.between (led - silicon, 1.0, 12.0, "LEDs against silicon");
}

void fadoChecks (double rate)
{
    checksFor (fado, rate);
    const Listener ears { fado, rate };
    ears.between (ears.range ("gain", 700.0), 25.0, 70.0, "Gain adds");
    ears.between (ears.range ("tone", 5000.0) - ears.range ("tone", 100.0), 8.0, 40.0, "Tone brightens by");

    // The fixed bass lift after the clipping stages.
    ears.between (ears.level ({ { "tone", 0.0f } }, 110.0) - ears.level ({ { "tone", 0.0f } }, 700.0), -6.0, 14.0, "110 Hz against 700 Hz");
}

void brutoChecks (double rate)
{
    checksFor (bruto, rate);
    const Listener ears { bruto, rate };
    ears.between (ears.range ("gain", 700.0, { { "trim", 0.0f } }), 10.0, 60.0, "Gain adds");
    ears.between (ears.range ("trim", 700.0, { { "gain", 0.0f } }), 3.0, 60.0, "Trim adds");
    ears.between (ears.range ("tight", 82.0, { { "gain", 0.0f } }) - ears.range ("tight", 1000.0, { { "gain", 0.0f } }), -40.0, -4.0, "Tight thins the lows by");
    ears.between (ears.range ("bass", 82.0), 4.0, 40.0, "Bass adds");
    ears.between (ears.range ("treble", 5000.0) - ears.range ("treble", 100.0), 4.0, 40.0, "Treble brightens by");
    ears.between (ears.range ("presence", 5000.0) - ears.range ("presence", 100.0), 2.0, 40.0, "Presence brightens by");
}

//==============================================================================
void cristaCircuit (double)
{
    circuitAgainstSpice<CristaCircuit> ("crista", { { "led",     { 0.7, 0.5, 0.5, CristaCircuit::leds },     -57.0 },
                                                    { "opamp",   { 1.0, 0.8, 1.0, CristaCircuit::openLoop }, -34.0 },
                                                    { "silicon", { 0.5, 0.2, 0.7, CristaCircuit::silicon },  -59.0 },
                                                    { "quiet",   { 0.0, 1.0, 0.5, CristaCircuit::silicon },  -80.0 },
                                                    { "bass",    { 0.9, 0.0, 0.6, CristaCircuit::leds },     -60.0 } });
}

void fadoCircuit (double)
{
    circuitAgainstSpice<FadoCircuit> ("fado", { { "guitar", { 0.5, 0.5, 0.5 }, -75.0 }, { "full", { 1.0, 1.0, 0.7 }, -49.0 }, { "clean", { 0.0, 0.7, 0.5 }, -75.0 },
                                                { "quiet", { 0.8, 0.3, 0.5 }, -72.0 }, { "bass", { 0.6, 0.0, 1.0 }, -38.0 } });
}

void brutoCircuit (double)
{
    circuitAgainstSpice<BrutoCircuit> ("bruto", { { "guitar", { 0.6, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5 }, -46.0 },
                                                  { "full",   { 1.0, 0.0, 1.0, 1.0, 1.0, 1.0, 1.0 }, -38.0 },
                                                  { "tight",  { 0.8, 1.0, 0.2, 0.7, 0.8, 0.7, 0.3 }, -44.0 },
                                                  { "quiet",  { 0.0, 0.3, 0.0, 0.0, 0.0, 0.5, 0.2 }, -75.0 },
                                                  { "bass",   { 0.3, 0.0, 0.7, 0.3, 0.3, 0.6, 0.5 }, -48.0 } });
}

void cost (const Subject& s)
{
    processingCost (s.id, s.id, s.typical, s.costLimit);
    processingCost (s.id, s.id + " at its loudest", s.loudest, s.costLimit);
}
}

std::vector<TestGroup> circuitPedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Crista", rates, cristaChecks }, { "Crista circuit", {}, cristaCircuit }, { "Crista cost", {}, [] (double) { cost (crista); } },
             { "Fado", rates, fadoChecks },     { "Fado circuit", {}, fadoCircuit },     { "Fado cost", {}, [] (double) { cost (fado); } },
             { "Bruto", rates, brutoChecks },   { "Bruto circuit", {}, brutoCircuit },   { "Bruto cost", {}, [] (double) { cost (bruto); } } };
}
