// Measures more pedals that are nothing but their circuit, like ClassicPedalTests.cpp.

#include "CircuitTesting.h"

#include "CataventoCircuit.h"
#include "ConjuntoCircuit.h"
#include "ImpulsoCircuit.h"
#include "EstopaCircuit.h"
#include "JoiaCircuit.h"
#include "LabaredaCircuit.h"

namespace
{
using barulheira::CataventoCircuit;
using barulheira::ConjuntoCircuit;
using barulheira::ImpulsoCircuit;
using barulheira::EstopaCircuit;
using barulheira::JoiaCircuit;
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

//==============================================================================
const Subject catavento { "catavento",
                          { { "fuzz_level", 60.0f }, { "wah_level", 60.0f }, { "blend", 80.0f }, { "pedal", 60.0f } },
                          { { "fuzz_level", 100.0f }, { "wah_level", 100.0f }, { "blend", 100.0f }, { "pedal", 100.0f } },
                          { { 440.0, -80.0 }, { 1318.5, -70.0 }, { 2637.0, -60.0 } }, 14.0, 1, -80.0 };

void cataventoChecks (double rate)
{
    checksFor (catavento, rate);
    const Listener ears { catavento, rate };
    const auto level = [&] (double hz, bool fuzz, bool wah, float pedal, float blend = 100.0f)
    {
        return ears.level ({ { "fuzz", fuzz ? 1.0f : 0.0f }, { "wah", wah ? 1.0f : 0.0f }, { "pedal", pedal }, { "blend", blend }, { "fuzz_level", 100.0f }, { "wah_level", 100.0f }, { "source", 3.0f } }, hz, -70.0) + 70.0;
    };

    // The peak of the wah goes from 400 Hz to 2 kHz.
    ears.between (level (400.0, false, true, 0.0f), 16.0, 22.0, "with the heel down 400 Hz gets");
    ears.between (level (2000.0, false, true, 0.0f), -18.0, -11.0, "with the heel down 2 kHz gets");
    ears.between (level (2000.0, false, true, 100.0f), 14.0, 18.0, "with the toe down 2 kHz gets");
    ears.between (level (400.0, false, true, 100.0f), -6.0, -1.0, "with the toe down 400 Hz gets");

    ears.between (level (1000.0, false, false, 100.0f), -1.5, 0.0, "without fuzz and wah the volume pedal gives");
    ears.between (level (1000.0, false, false, 50.0f), -10.0, -6.0, "half way down it gives");
    ears.between (level (1000.0, false, false, 0.0f), -200.0, -80.0, "with the heel down it gives");

    ears.between (level (300.0, true, false, 100.0f), 34.0, 40.0, "the fuzz gives a quiet note");
    ears.between (level (300.0, true, false, 100.0f, 0.0f), -3.0, 1.0, "with the blend at 0 it gives");
}

void cataventoCircuit (double)
{
    using C = CataventoCircuit;
    circuitAgainstSpice<C> ("catavento", { { "fuzz", { 0.5, 0.0, 1.0, 1.0, true, false, C::Source::guitar }, -50.0 }, { "blend", { 0.7, 0.0, 0.4, 0.6, true, false, C::Source::volume8 }, -50.0 },
                                           { "heel", { 0.0, 1.0, 0.0, 0.05, false, true, C::Source::guitar }, -50.0 }, { "toe", { 0.0, 0.8, 0.0, 0.95, false, true, C::Source::pedal }, -50.0 },
                                           { "both", { 1.0, 1.0, 1.0, 0.5, true, true, C::Source::guitar }, -45.0 } });
}

//==============================================================================
const Subject conjunto { "conjunto",
                         { { "level", 80.0f }, { "intensity", 40.0f } },
                         { { "level", 100.0f }, { "intensity", 40.0f } }, {}, 10.0 };

void conjuntoChecks (double rate)
{
    checksFor (conjunto, rate);
    const Listener ears { conjunto, rate };

    // In "normal" there is only the preamp, which has nearly the same level at all frequencies.
    ears.between (ears.level ({ { "effect", 0.0f } }, 5000.0) - ears.level ({ { "effect", 0.0f } }, 400.0), -1.5, 1.5, "without the effect it is flat");
    ears.between (ears.level ({ { "effect", 0.0f }, { "high", 1.0f } }, 400.0, -70.0) - ears.level ({ { "effect", 0.0f } }, 400.0, -70.0), 10.0, 30.0, "the high input is louder by");
}

/** What the clock does in that time: shortest and longest delay in ms, and how often per second it swings. */
std::array<double, 3> conjuntoSweep (const ConjuntoCircuit::Controls& controls, double seconds)
{
    ConjuntoCircuit circuit;
    circuit.prepare (192000.0, controls);
    auto low = 1.0, high = 0.0, first = 0.0, last = 0.0, before = 1.0;
    auto turns = 0;

    for (int i = 0; i < (int) ((seconds + 1.0) * 192000.0); ++i)
    {
        circuit.process (barulheira::dsp::circuit::Pair (0.0));
        const auto now = circuit.getDelay(), swing = circuit.getSwing();

        if (i > 192000)         // the vibrato needs a moment to begin
        {
            low = juce::jmin (low, now);
            high = juce::jmax (high, now);
            if (before < 0.0 && swing >= 0.0)
                (turns++ == 0 ? first : last) = i / 192000.0;
        }

        before = swing;
    }

    return { 1000.0 * low, 1000.0 * high, turns > 1 ? (turns - 1) / (last - first) : 0.0 };
}

void conjuntoCircuit (double)
{
    using C = ConjuntoCircuit;
    using Pair = barulheira::dsp::circuit::Pair;
    const auto guitar = C::Source::guitar, pedal = C::Source::pedal;

    // The clock stands still, which ngspice can follow.
    const std::map<juce::String, double> delays { { "middle", 0.0030 }, { "mic", 0.0020 }, { "loud", 0.0040 }, { "normal", 0.0030 } };
    circuitAgainstSpice<C> ("conjunto", { { "middle", { 0.5, 0.0, 0.0, 0.0, false, true, false, false, guitar }, -50.0 }, { "mic", { 0.6, 0.0, 0.0, 0.0, true, true, false, false, guitar }, -50.0 },
                                          { "loud", { 1.0, 0.0, 0.0, 0.0, false, true, false, false, pedal }, -40.0 }, { "normal", { 0.7, 0.0, 0.0, 0.0, false, false, false, false, guitar }, -50.0 } }, 1,
                            [&] (C& c, const juce::String& name) { c.holdDelay (delays.at (name)); });

    // With a plug in the second output, that one only has the effect.
    C apart;
    apart.holdDelay (0.0025);
    apart.prepare (192000.0, { 0.5, 0.0, 0.0, 0.0, false, true, false, true, guitar });
    againstSpice ("conjunto_stereo", 1, -45.0, [&] (double* volts)
    {
        std::array<double, 2> out;
        apart.process (Pair (*volts)).store (out.data());
        *volts = out[1];
    });

    // The voltage that moves the clock, with either oscillator.
    for (const auto wobbles : { false, true })
    {
        C moving;
        moving.prepare (192000.0, { 0.5, 0.6, 0.8, 0.7, false, true, wobbles, false, guitar });
        againstSpice (wobbles ? "conjunto_vibrato" : "conjunto_chorus", 1, -25.0, [&] (double* volts)
        {
            moving.process (Pair (0.0));
            *volts = moving.getControl();
        });
    }

    // Everything between the harmonics is folded back, by the chip itself or by us.
    C held;
    held.holdDelay (0.0030);
    held.prepare (192000.0, { 0.8, 0.0, 0.0, 0.0, false, true, false, false, pedal });
    const auto levels = harmonicsOf (held, 451, 0.25, 1);
    std::cout << "aliasing of conjunto: " << levels.back() - levels.front() << " dB" << std::endl;
    check (levels.back() - levels.front() < -70.0, "conjunto: aliasing " + juce::String (levels.back() - levels.front(), 1) + " dB");

    const auto show = [] (const juce::String& what, const std::array<double, 3>& s) { std::cout << "conjunto: " << what << " " << s[0] << " to " << s[1] << " ms, " << s[2] << " Hz" << std::endl; };
    const auto slow = conjuntoSweep ({ 0.5, 0.0, 0.0, 0.0, false, true, false, false, guitar }, 6.0), fast = conjuntoSweep ({ 0.5, 1.0, 0.0, 0.0, false, true, false, false, guitar }, 2.0);
    const auto lazy = conjuntoSweep ({ 0.5, 0.0, 1.0, 0.0, false, true, true, false, guitar }, 2.0), quick = conjuntoSweep ({ 0.5, 0.0, 1.0, 1.0, false, true, true, false, guitar }, 2.0);
    show ("chorus at its slowest", slow);
    show ("chorus at its fastest", fast);
    show ("vibrato at its slowest", lazy);
    show ("vibrato at its fastest", quick);

    // The service notes: 3 ms with the oscillator in the middle, and 16 to 5 us for a step of the clock.
    checkNear (0.5 * (slow[0] + slow[1]), 3.0, 0.3, "conjunto: ms in the middle of the chorus");
    checkNear (slow[2], 0.49, 0.05, "conjunto: sweeps per second of the chorus at its slowest");
    checkNear (fast[2], 3.5, 0.2, "conjunto: sweeps per second of the chorus at its fastest");
    checkNear (lazy[2], 3.7, 0.3, "conjunto: sweeps per second of the vibrato at its slowest");
    checkNear (quick[2], 13.4, 0.7, "conjunto: sweeps per second of the vibrato at its fastest");
}

//==============================================================================
const Subject joia { "joia", { { "pedal", 60.0f } }, { { "pedal", 100.0f } }, { { 440.0, -80.0 }, { 1318.5, -70.0 }, { 2637.0, -60.0 } }, 10.0 };

void joiaChecks (double rate)
{
    checksFor (joia, rate);
    const Listener ears { joia, rate };
    const auto level = [&] (double hz, float pedal) { return ears.level ({ { "pedal", pedal }, { "source", 3.0f } }, hz, -70.0) + 70.0; };

    // The peak goes from 570 Hz to 3 kHz, further up than that of Birra.
    ears.between (level (570.0, 0.0f), 15.5, 17.5, "with the heel down 570 Hz gets");
    ears.between (level (570.0, 0.0f) - level (3000.0, 0.0f), 20.0, 40.0, "with the heel down 3 kHz gets less by");
    ears.between (level (3000.0, 100.0f), 16.5, 19.0, "with the toe down 3 kHz gets");
    ears.between (level (3000.0, 100.0f) - level (570.0, 100.0f), 12.0, 40.0, "with the toe down 570 Hz gets less by");
}

void joiaCircuit (double)
{
    using C = JoiaCircuit;
    using G = C::Source;
    circuitAgainstSpice<C> ("joia", { { "heel", { 0.0, G::guitar }, -55.0 }, { "middle", { 0.5, G::guitar }, -50.0 }, { "toe", { 1.0, G::volume6 }, -60.0 },
                                      { "quiet", { 0.3, G::guitar }, -55.0 }, { "loud", { 0.35, G::pedal }, -50.0 } });
}

//==============================================================================
// Without the loudspeaker of a cabinet, which takes the upper harmonics away, more of them fold back than from the amp.
const Subject estopa { "estopa", {}, { { "level", 100.0f }, { "gain", 100.0f }, { "middle", 100.0f }, { "presence", 100.0f }, { "bass", 100.0f }, { "treble", 100.0f }, { "input", 0.0f } },
                       { { 440.0, -52.0 }, { 1318.5, -33.0 }, { 2637.0, -24.0 } }, 15.0, 1, -60.0, 4.0 };

void estopaChecks (double rate)
{
    checksFor (estopa, rate);
    const Listener ears { estopa, rate };
    const auto level = [&] (Settings settings, double hz) { return ears.level (settings, hz, -60.0) + 60.0; };

    ears.between (level ({ { "input", 0.0f } }, 5000.0) - level ({ { "input", 0.0f } }, 300.0) - level ({}, 5000.0) + level ({}, 300.0), 2.0, 12.0, "Bright In is brighter by");
    ears.between (level ({ { "level", 100.0f } }, 1000.0) - level ({}, 1000.0), 16.0, 17.0, "Level adds in its upper half");
    ears.between (level ({ { "gain", 80.0f } }, 1000.0) - level ({}, 1000.0), 5.0, 20.0, "Gain adds");
}

/** The amp has its own references for ngspice. This is about the pedal being that amp. */
void estopaCircuit (double)
{
    using Pair = barulheira::dsp::circuit::Pair;

    for (const auto input : { EstopaCircuit::bright, EstopaCircuit::normal })
    {
        const EstopaCircuit::Controls controls { 0.6, 0.7, 0.3, 0.4, 0.5, 0.8, input };
        EstopaCircuit pedal;
        barulheira::dsp::FendaBaixistaCircuit amp;
        pedal.prepare (EstopaCircuit::wantedRate, controls);
        amp.prepare (EstopaCircuit::wantedRate, EstopaCircuit::forAmp (controls));
        auto worst = 0.0, loudest = 0.0;

        for (int i = 0; i < 40000; ++i)
        {
            const Pair volts (0.2 * std::sin (juce::MathConstants<double>::twoPi * 196.0 * i / EstopaCircuit::wantedRate));
            const auto expected = amp.process (volts).largest() * EstopaCircuit::shareAt (0.6);
            worst = juce::jmax (worst, std::abs (pedal.process (volts).largest() - expected));
            loudest = juce::jmax (loudest, std::abs (expected));
        }

        std::cout << "estopa: up to " << loudest << " V, off by " << worst << " V" << std::endl;
        check (loudest > 0.05 && worst < 1.0e-9, "estopa is the Bassman with a level knob");
    }
}

}

std::vector<TestGroup> morePedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Impulso", rates, impulsoChecks }, { "Impulso circuit", {}, impulsoCircuit }, { "Impulso cost", {}, [] (double) { cost (impulso); } },
             { "Labareda", rates, labaredaChecks }, { "Labareda circuit", {}, labaredaCircuit }, { "Labareda cost", {}, [] (double) { cost (labareda); } },
             { "Catavento", rates, cataventoChecks }, { "Catavento circuit", {}, cataventoCircuit }, { "Catavento cost", {}, [] (double) { cost (catavento); } },
             { "Conjunto", rates, conjuntoChecks }, { "Conjunto circuit", {}, conjuntoCircuit }, { "Conjunto cost", {}, [] (double) { cost (conjunto); } },
             { "Joia", rates, joiaChecks }, { "Joia circuit", {}, joiaCircuit }, { "Joia cost", {}, [] (double) { cost (joia); } },
             { "Estopa", rates, estopaChecks }, { "Estopa circuit", {}, estopaCircuit }, { "Estopa cost", {}, [] (double) { cost (estopa); } } };
}
