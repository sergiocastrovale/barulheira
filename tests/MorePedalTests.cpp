// Measures more pedals that are nothing but their circuit, like ClassicPedalTests.cpp.

#include "CircuitTesting.h"

#include "ImpulsoCircuit.h"
#include "LabaredaCircuit.h"

namespace
{
using barulheira::ImpulsoCircuit;
using barulheira::LabaredaCircuit;

//==============================================================================
const Subject impulso { "impulso",
                        { { "gain", 40.0f } },
                        { { "gain", 100.0f } },
                        { { 440.0, -90.0 }, { 1318.5, -90.0 }, { 2637.0, -80.0 } }, 12.0 };

void impulsoChecks (double rate)
{
    checksFor (impulso, rate);
    const Listener ears { impulso, rate };
    enum Resonance { one, off, two };
    const auto gain = [&] (float knob, double hz, Resonance resonance = off, float source = 3.0f)
    {
        return ears.level ({ { "gain", knob }, { "resonance", (float) resonance }, { "source", source } }, hz, -70.0) + 70.0;
    };

    // What is printed beside the knob.
    ears.between (gain (0.0f, 1000.0), -0.5, 0.1, "Gain at 0 dB");
    ears.between (gain (100.0f, 1000.0), 24.5, 26.0, "Gain at 25 dB");
    ears.between (gain (100.0f, 60.0) - gain (100.0f, 1000.0), -3.0, 0.1, "keeps the bass");
    ears.between (gain (100.0f, 15000.0) - gain (100.0f, 1000.0), -1.5, 0.5, "keeps the highs");

    // With the coil of the pickup, 2.2 H, the capacitors make a peak at 3 and at 1.7 kHz.
    const auto lift = [&] (Resonance resonance, double hz, float source = 0.0f) { return gain (50.0f, hz, resonance, source) - gain (50.0f, hz, off, source); };
    ears.between (lift (one, 2700.0), 3.0, 12.0, "1 lifts the highs of a humbucker");
    ears.between (lift (one, 9000.0), -14.0, -6.0, "1 takes what is above them");
    ears.between (lift (two, 1600.0), 4.0, 14.0, "2 lifts the mids");
    ears.between (lift (two, 5000.0), -30.0, -10.0, "2 takes the highs");
    ears.between (lift (two, 5000.0, 3.0f), -0.2, 0.1, "behind another pedal the switch does nothing");
}

void impulsoCircuit (double)
{
    using C = ImpulsoCircuit;
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<C> ("impulso", { { "one", { 0.5, C::one, G::guitar }, -60.0 }, { "two", { 0.3, C::two, G::guitar }, -60.0 }, { "buffer", { 0.0, C::off, G::volume6 }, -60.0 },
                                         { "quiet", { 1.0, C::off, G::guitar }, -60.0 }, { "loud", { 1.0, C::one, G::pedal }, -50.0 } }, 1);
}

//==============================================================================
const Subject labareda { "labareda",
                         { { "level", 50.0f }, { "tone", 50.0f }, { "dist", 50.0f } },
                         { { "level", 100.0f }, { "tone", 100.0f }, { "dist", 100.0f }, { "turbo", 1.0f } },
                         { { 440.0, -54.0 }, { 1318.5, -43.0 }, { 2637.0, -38.0 } }, 18.0, 1, -80.0 };

void labaredaChecks (double rate)
{
    checksFor (labareda, rate);
    const Listener ears { labareda, rate };
    const auto level = [&] (float turbo, double hz, float dist = 0.0f, float tone = 50.0f)
    {
        return ears.level ({ { "turbo", turbo }, { "dist", dist }, { "tone", tone } }, hz, -90.0) + 90.0;
    };

    // I is flat, because its notch at 1 kHz only makes up for the rest. II has a hump there.
    ears.between (0.5 * (level (0.0f, 240.0) + level (0.0f, 5000.0)) - level (0.0f, 1300.0), 1.0, 5.0, "I takes the mids by");
    ears.between (level (1.0f, 930.0) - 0.5 * (level (1.0f, 150.0) + level (1.0f, 5000.0)), 11.0, 17.0, "II lifts the mids by");
    ears.between (level (0.0f, 400.0, 100.0f) - level (0.0f, 400.0, 0.0f), 25.0, 50.0, "Distortion adds");
    ears.between (level (0.0f, 5000.0, 0.0f, 100.0f) - level (0.0f, 5000.0, 0.0f, 0.0f), 12.0, 40.0, "Tone brightens by");
}

void labaredaCircuit (double)
{
    using C = LabaredaCircuit;
    circuitAgainstSpice<C> ("labareda", { { "one", { 0.5, 0.5, 0.5, C::one }, -45.0 }, { "two", { 0.5, 0.5, 0.5, C::two }, -45.0 }, { "full", { 1.0, 0.8, 1.0, C::two }, -40.0 },
                                          { "clean", { 0.8, 1.0, 0.0, C::one }, -40.0 }, { "loud", { 1.0, 0.0, 1.0, C::one }, -40.0 } });
}
}

std::vector<TestGroup> morePedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Impulso", rates, impulsoChecks }, { "Impulso circuit", {}, impulsoCircuit }, { "Impulso cost", {}, [] (double) { cost (impulso); } },
             { "Labareda", rates, labaredaChecks }, { "Labareda circuit", {}, labaredaCircuit }, { "Labareda cost", {}, [] (double) { cost (labareda); } } };
}
