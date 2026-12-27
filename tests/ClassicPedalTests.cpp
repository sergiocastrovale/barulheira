// Measures the pedals that are nothing but their circuit and look like a certain real one.

#include "CircuitTesting.h"

#include "AlicerceCircuit.h"
#include "BirraCircuit.h"
#include "BrasaCircuit.h"
#include "CampainhaCircuit.h"
#include "CaretaCircuit.h"
#include "CoroCircuit.h"
#include "FaiscaCircuit.h"
#include "GritoCircuit.h"
#include "MareCircuit.h"
#include "MiauCircuit.h"
#include "MicrobioCircuit.h"
#include "NoventaCircuit.h"
#include "RemoinhoCircuit.h"
#include "SerraCircuit.h"
#include "TortoCircuit.h"
#include "ValvulaCircuit.h"

namespace
{
using barulheira::AlicerceCircuit;
using barulheira::BirraCircuit;
using barulheira::BrasaCircuit;
using barulheira::CampainhaCircuit;
using barulheira::CaretaCircuit;
using barulheira::CoroCircuit;
using barulheira::FaiscaCircuit;
using barulheira::GritoCircuit;
using barulheira::MareCircuit;
using barulheira::MiauCircuit;
using barulheira::MicrobioCircuit;
using barulheira::NoventaCircuit;
using barulheira::RemoinhoCircuit;
using barulheira::SerraCircuit;
using barulheira::TortoCircuit;
using barulheira::ValvulaCircuit;

//==============================================================================
const Subject grito { "grito",
                      { { "drive", 60.0f }, { "tone", 50.0f }, { "level", 50.0f } },
                      { { "drive", 100.0f }, { "tone", 100.0f }, { "level", 100.0f } },
                      { { 440.0, -110.0 }, { 1318.5, -95.0 }, { 2637.0, -78.0 } }, 9.0 };

void gritoChecks (double rate)
{
    checksFor (grito, rate);
    const Listener ears { grito, rate };

    // 51k to 551k against 4.7k: at 2.5 kHz the capacitor in the leg hardly counts, but the small one in the feedback does.
    ears.between (ears.range ("drive", 1000.0), 16.5, 19.5, "Overdrive adds");
    // The known hump: lows leave below 720 Hz, highs above 723 Hz.
    const auto hump = [&] (double hz) { return ears.level ({ { "drive", 50.0f } }, hz); };
    ears.between (hump (720.0) - hump (82.0), 9.0, 14.0, "mids over lows");
    ears.between (hump (720.0) - hump (5000.0), 6.0, 14.0, "mids over highs");
    ears.between (ears.range ("tone", 5000.0) - ears.range ("tone", 100.0), 14.0, 30.0, "Tone brightens by");
}

void gritoCircuit (double)
{
    circuitAgainstSpice<GritoCircuit> ("grito", { { "guitar", { 0.5, 0.5, 0.5 }, -64.0 }, { "full",  { 1.0, 1.0, 0.8 }, -60.0 }, { "boost", { 0.0, 0.6, 1.0 }, -66.0 },
                                                  { "quiet",  { 0.8, 0.2, 0.5 }, -72.0 }, { "bass",  { 0.6, 0.0, 0.6 }, -66.0 } });
}

//==============================================================================
const Subject faisca { "faisca",
                       { { "drive", 40.0f }, { "tone", 50.0f }, { "level", 50.0f } },
                       { { "drive", 100.0f }, { "tone", 100.0f }, { "level", 100.0f } },
                       { { 440.0, -110.0 }, { 1318.5, -80.0 }, { 2637.0, -66.0 } }, 9.0 };       // no capacitor across the diodes, so more than in Grito

void faiscaChecks (double rate)
{
    checksFor (faisca, rate);
    const Listener ears { faisca, rate };

    // 33k to 1033k against 4.7k, less what the 47 nF in the leg hold back at 1 kHz.
    ears.between (ears.range ("drive", 1000.0), 24.0, 30.0, "Drive adds");
    // Lows leave twice: below 720 Hz in the leg, and below 88 Hz in front of it.
    const auto hump = [&] (double hz) { return ears.level ({ { "drive", 20.0f } }, hz); };
    ears.between (hump (720.0) - hump (82.0), 14.0, 19.0, "mids over lows");
    ears.between (hump (720.0) - hump (5000.0), 6.0, 20.0, "mids over highs");
    ears.between (ears.range ("tone", 3000.0) - ears.range ("tone", 100.0), 14.0, 34.0, "Tone brightens by");
}

void faiscaCircuit (double)
{
    circuitAgainstSpice<FaiscaCircuit> ("faisca", { { "guitar", { 0.5, 0.5, 0.5 }, -62.0 }, { "full",  { 1.0, 1.0, 0.8 }, -60.0 }, { "boost", { 0.0, 0.6, 1.0 }, -69.0 },
                                                    { "quiet",  { 0.8, 0.2, 0.5 }, -69.0 }, { "bass",  { 0.6, 0.0, 0.6 }, -64.0 } });

    // One diode one way and two the other way: even harmonics, which a pair of equal ones does not make.
    const auto second = [] (auto& circuit) { const auto levels = harmonicsOf (circuit, 100, 0.1, 4); return levels[1] - levels[0]; };
    FaiscaCircuit lopsided;
    lopsided.prepare (384000.0, { 0.5, 0.5, 0.5 });
    GritoCircuit even;
    even.prepare (384000.0, { 0.5, 0.5, 0.5 });
    const auto here = second (lopsided), there = second (even);
    std::cout << "faisca: second harmonic " << here << " dB, grito " << there << " dB" << std::endl;
    check (here > -35.0 && here > there + 15.0, "faisca: clips one side earlier than the other");
}

//==============================================================================
const Subject valvula { "valvula",
                        { { "drive", 50.0f }, { "high", 60.0f }, { "low", 60.0f }, { "level", 60.0f } },
                        { { "drive", 100.0f }, { "high", 100.0f }, { "low", 100.0f }, { "level", 100.0f } },
                        { { 440.0, -74.0 }, { 1318.5, -72.0 }, { 2637.0, -72.0 } }, 15.0, 1, -49.0 };

void valvulaChecks (double rate)
{
    checksFor (valvula, rate);
    const Listener ears { valvula, rate };

    ears.between (ears.range ("drive", 1000.0), 65.0, 78.0, "Tube Drive adds");
    ears.between (ears.range ("high", 5000.0), 10.0, 40.0, "Hi adds at 5 kHz");
    ears.between (ears.range ("low", 80.0), 10.0, 40.0, "Lo adds at 80 Hz");
}

void valvulaCircuit (double)
{
    circuitAgainstSpice<ValvulaCircuit> ("valvula", { { "guitar", { 0.5, 0.5, 0.5, 0.7 }, -62.0 }, { "full",  { 1.0, 1.0, 1.0, 1.0 }, -48.0 }, { "clean", { 0.05, 0.7, 0.3, 1.0 }, -64.0 },
                                                      { "quiet",  { 0.8, 0.3, 0.8, 0.7 }, -58.0 }, { "bass",  { 0.6, 0.0, 1.0, 0.8 }, -65.0 } });
}

//==============================================================================
const Subject brasa { "brasa",
                      { { "tone", 50.0f }, { "level", 50.0f }, { "dist", 60.0f } },
                      { { "tone", 100.0f }, { "level", 100.0f }, { "dist", 100.0f } },
                      { { 440.0, -76.0 }, { 1318.5, -76.0 }, { 2637.0, -74.0 } }, 18.0, 1, -55.0 };

void brasaChecks (double rate)
{
    checksFor (brasa, rate);
    const Listener ears { brasa, rate };

    // 4.7k to 104.7k over 4.7k is 27 dB, less what the chip takes from it.
    ears.between (ears.level ({ { "dist", 100.0f } }, 1000.0, -90.0) - ears.level ({ { "dist", 0.0f } }, 1000.0, -90.0), 22.0, 27.5, "Distortion adds");
    // The hole of the tone control in its middle, and what is left of it at the ends.
    const auto tone = [&] (float at, double hz) { return ears.level ({ { "tone", at }, { "dist", 0.0f } }, hz, -80.0); };
    ears.between (tone (50.0f, 2000.0) - tone (50.0f, 500.0), 3.0, 14.0, "highs over the hole");
    ears.between (tone (0.0f, 100.0) - tone (0.0f, 5000.0), 8.0, 30.0, "dark at the left end");
    ears.between (tone (100.0f, 5000.0) - tone (100.0f, 100.0), 15.0, 45.0, "thin at the right end");
}

void brasaCircuit (double)
{
    circuitAgainstSpice<BrasaCircuit> ("brasa", { { "guitar", { 0.5, 0.5, 0.6 }, -50.0 }, { "full",  { 1.0, 1.0, 1.0 }, -43.0 }, { "low",  { 0.6, 0.7, 0.0 }, -54.0 },
                                                  { "quiet",  { 0.3, 0.5, 0.8 }, -62.0 }, { "bass",  { 0.0, 0.6, 0.4 }, -50.0 } });
}

//==============================================================================
const Subject serra { "serra",
                      { { "level", 75.0f }, { "low", 60.0f }, { "high", 60.0f }, { "dist", 60.0f } },
                      { { "level", 100.0f }, { "low", 100.0f }, { "high", 100.0f }, { "dist", 100.0f } },
                      { { 440.0, -84.0 }, { 1318.5, -82.0 }, { 2637.0, -72.0 } }, 18.0, 1, -49.0 };

void serraChecks (double rate)
{
    checksFor (serra, rate);
    const Listener ears { serra, rate };

    // Known from others: +-20 dB at about 88 and 1000 Hz. All three gyrators have a Q of 3.7.
    const Settings gentle { { "low", 50.0f }, { "high", 50.0f }, { "dist", 0.0f } };
    const auto level = [&] (const Settings& changes, double hz) { return ears.level (with (gentle, changes), hz, -90.0); };
    const auto change = [&] (const char* knob, float at, double hz) { return level ({ { knob, at } }, hz) - level ({}, hz); };
    ears.between (change ("low", 100.0f, 87.0), 18.0, 21.5, "Low lifts 87 Hz by");
    ears.between (change ("low", 0.0f, 87.0), -21.5, -18.0, "Low takes from 87 Hz");
    ears.between (change ("low", 100.0f, 400.0), -1.5, 1.5, "Low leaves 400 Hz alone");
    ears.between (change ("high", 100.0f, 958.0), 18.5, 23.0, "High lifts 958 Hz by");
    ears.between (change ("high", 100.0f, 1278.0), 18.5, 23.0, "High lifts 1278 Hz by");
    ears.between (change ("high", 100.0f, 87.0), -1.5, 1.5, "High leaves 87 Hz alone");
    ears.between (level ({ { "dist", 100.0f } }, 1000.0) - level ({}, 1000.0), 30.0, 38.0, "Distortion adds");
}

void serraCircuit (double)
{
    circuitAgainstSpice<SerraCircuit> ("serra", { { "guitar", { 0.5, 0.5, 0.6, 0.5 }, -56.0 }, { "full",  { 1.0, 1.0, 1.0, 1.0 }, -44.0 }, { "low",  { 0.3, 0.7, 0.7, 0.0 }, -55.0 },
                                                  { "quiet",  { 0.7, 0.2, 0.5, 0.8 }, -59.0 }, { "bass",  { 0.8, 0.0, 0.6, 0.3 }, -55.0 } });
}

//==============================================================================
const Subject careta { "careta",
                       { { "volume", 90.0f }, { "fuzz", 80.0f } },
                       { { "volume", 100.0f }, { "fuzz", 100.0f } },
                       { { 440.0, -78.0 }, { 1318.5, -70.0 }, { 2637.0, -62.0 } }, 9.0, 1, -40.0 };
const Subject caretaGermanium { "careta",
                       { { "volume", 90.0f }, { "fuzz", 80.0f }, { "version", 1.0f } },
                       { { "volume", 100.0f }, { "fuzz", 100.0f }, { "version", 1.0f } },
                       { { 440.0, -90.0 }, { 1318.5, -95.0 }, { 2637.0, -90.0 } }, 11.0, 1, -60.0 };

void caretaChecks (double rate)
{
    checksFor (careta, rate);
    checksFor (caretaGermanium, rate);
    const Listener ears { careta, rate };

    enum Source { guitar, volume8, volume6, pedal };
    const auto level = [&] (int version, int source, float fuzz, double hz)
    {
        return ears.level ({ { "version", (float) version }, { "source", (float) source }, { "fuzz", fuzz } }, hz, -110.0);
    };
    // Known: the pedal loads the guitar so much that something else in front of it makes it bright and loud.
    ears.between (level (1, pedal, 100.0f, 3000.0) - level (1, guitar, 100.0f, 3000.0), 18.0, 27.0, "a pedal in front brightens it by");
    ears.between (level (1, pedal, 100.0f, 200.0) - level (1, guitar, 100.0f, 200.0), 6.0, 11.0, "and lifts the lows by");
    // Germanium is dark, silicon is not.
    ears.between (level (0, guitar, 100.0f, 3000.0) - level (1, guitar, 100.0f, 3000.0), 18.0, 27.0, "silicon has more highs");
    ears.between (level (1, guitar, 100.0f, 400.0) - level (1, volume6, 100.0f, 400.0), 20.0, 30.0, "the volume of the guitar cleans it up");
    ears.between (level (0, guitar, 100.0f, 1000.0) - level (0, guitar, 0.0f, 1000.0), 35.0, 43.0, "Fuzz adds");
}

void caretaCircuit (double)
{
    using C = CaretaCircuit;
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<C> ("careta", { { "silicon", { 1.0, 1.0, C::silicon, G::guitar }, -41.0 }, { "pedal", { 0.7, 0.3, C::silicon, G::pedal }, -58.0 }, { "germanium", { 1.0, 1.0, C::germanium, G::guitar }, -55.0 },
                                        { "half", { 0.6, 0.5, C::germanium, G::guitar }, -68.0 }, { "clean", { 1.0, 1.0, C::germanium, G::volume6 }, -53.0 }, { "quiet", { 0.8, 0.9, C::germanium, G::guitar }, -64.0 } });
}

//==============================================================================
const Subject torto { "torto",
                      { { "level", 80.0f }, { "attack", 80.0f } },
                      { { "level", 100.0f }, { "attack", 100.0f } },
                      { { 440.0, -80.0 }, { 1318.5, -75.0 }, { 2637.0, -70.0 } }, 18.0, 1, -40.0 };

void tortoChecks (double rate)
{
    checksFor (torto, rate);
    const Listener ears { torto, rate };

    enum Source { guitar, volume8, volume6, pedal };
    const auto level = [&] (int source, float attack, double hz)
    {
        return ears.level ({ { "source", (float) source }, { "attack", attack } }, hz, -110.0);
    };
    ears.between (level (guitar, 100.0f, 1000.0) - level (guitar, 0.0f, 1000.0), 18.0, 23.0, "Attack adds");
    // Known, as with a Fuzz Face: it loads the guitar, and the capacitor behind the input takes highs from its pickup.
    ears.between (level (pedal, 100.0f, 3000.0) - level (guitar, 100.0f, 3000.0), 18.0, 24.0, "a pedal in front brightens it by");
    ears.between (level (guitar, 100.0f, 400.0) - level (volume6, 100.0f, 400.0), 21.0, 28.0, "the volume of the guitar cleans it up");
}

void tortoCircuit (double)
{
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<TortoCircuit> ("torto", { { "full", { 1.0, 1.0, G::guitar }, -42.0 }, { "half", { 0.6, 0.5, G::guitar }, -47.0 }, { "clean", { 1.0, 0.0, G::volume6 }, -58.0 },
                                                  { "quiet", { 0.8, 0.9, G::guitar }, -56.0 }, { "pedal", { 0.7, 0.8, G::pedal }, -45.0 } });
}

//==============================================================================
const Subject birra { "birra",
                      { { "pedal", 60.0f } },
                      { { "pedal", 100.0f } },
                      { { 440.0, -90.0 }, { 1318.5, -90.0 }, { 2637.0, -90.0 } }, 6.0, 1 };
const Subject birraBuffered { "birra",
                      { { "pedal", 60.0f }, { "version", 1.0f } },
                      { { "pedal", 100.0f }, { "version", 1.0f } },
                      { { 440.0, -90.0 }, { 1318.5, -90.0 }, { 2637.0, -90.0 } }, 9.0, 1 };

void birraChecks (double rate)
{
    checksFor (birra, rate);
    checksFor (birraBuffered, rate);
    const Listener ears { birra, rate };

    enum Source { guitar, volume8, volume6, pedal };
    const auto level = [&] (int version, float at, double hz, int source = pedal)
    {
        return ears.level ({ { "version", (float) version }, { "source", (float) source }, { "pedal", at } }, hz, -70.0) + 70.0;
    };
    const auto peaksAt = [&] (int version, float at, double hz, double low, double high, const juce::String& what)
    {
        const auto peak = level (version, at, hz);
        check (peak > level (version, at, hz / 1.06) + 0.3 && peak > level (version, at, hz * 1.06) + 0.3, what + " peaks at " + juce::String (hz) + " Hz");
        ears.between (peak, low, high, what + ", peak");
    };
    // Measured on a V846 of 1968: 433 Hz and 2.22 kHz, see the doc.
    peaksAt (0, 0.0f, 433.0, 16.5, 19.5, "heel down");
    peaksAt (0, 100.0f, 2220.0, 16.0, 19.0, "toe down");
    // From ElectroSmash's analysis of the Cry Baby.
    peaksAt (1, 0.0f, 408.0, 19.0, 23.5, "heel down, with buffer");
    peaksAt (1, 50.0f, 670.0, 18.5, 21.5, "in the middle, with buffer");
    // Without a buffer it takes highs from the guitar.
    ears.between (level (0, 100.0f, 3000.0) - level (0, 100.0f, 3000.0, guitar), 3.0, 12.0, "the guitar loses highs");
    ears.between (level (1, 100.0f, 3000.0) - level (1, 100.0f, 3000.0, guitar), -6.0, 1.0, "less so with a buffer");
}

void birraCircuit (double)
{
    using C = BirraCircuit;
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<C> ("birra", { { "heel", { 0.0, C::early, G::guitar }, -62.0 }, { "middle", { 0.5, C::early, G::guitar }, -53.0 }, { "toe", { 1.0, C::early, G::volume6 }, -70.0 }, { "quiet", { 0.3, C::early, G::guitar }, -62.0 },
                                       { "loud", { 0.35, C::early, G::pedal }, -61.0 }, { "buffered", { 0.4, C::buffered, G::guitar }, -52.0 }, { "buffered_loud", { 0.7, C::buffered, G::pedal }, -60.0 } });
}

//==============================================================================
const Subject miau { "miau",
                     { { "gain", 50.0f }, { "peak", 80.0f } },
                     { { "gain", 100.0f }, { "peak", 100.0f }, { "mode", 2.0f }, { "range", 1.0f } },
                     { { 440.0, -90.0 }, { 1318.5, -90.0 }, { 2637.0, -90.0 } }, 11.0, 1 };

/** Hz of the filter for a steady tone of this many volts, played for so many seconds, and then silence. */
double miauAt (const MiauCircuit::Controls& controls, double volts, double seconds, double silence = 0.0)
{
    constexpr auto rate = 384.0e3;
    MiauCircuit circuit;
    circuit.prepare (rate, controls);
    for (int i = 0; i < (int) (rate * (seconds + silence)); ++i)
        circuit.process (barulheira::dsp::circuit::Pair (i < (int) (rate * seconds) ? volts * std::sin (juce::MathConstants<double>::twoPi * 200.0 * i / rate) : 0.0));
    // The cells and R10, with the capacitors of the range.
    return (circuit.getLight() + 1.0 / 220.0e3) / (juce::MathConstants<double>::twoPi * (controls.high ? 1.8e-9 : 4.0e-9));
}

void miauChecks (double rate)
{
    checksFor (miau, rate);
    const Listener ears { miau, rate };

    // The maker's figures: a gain of 0.1 to 40, that is -20 to 32 dB.
    const auto gain = [&] (float knob) { return ears.level ({ { "mode", 0.0f }, { "range", 1.0f }, { "peak", 0.0f }, { "source", 3.0f }, { "gain", knob } }, 60.0, -70.0) + 70.0; };
    ears.between (gain (100.0f), 31.0, 33.0, "Gain at 10");
    ears.between (gain (0.0f), -21.0, -14.0, "Gain at 0");

    // At rest the filter stands at the frequency that the resistors beside the cells give it, 402 and 181 Hz.
    const auto resting = [&] (float range, double hz) { return ears.level ({ { "range", range }, { "peak", 100.0f }, { "gain", 0.0f }, { "source", 3.0f } }, hz, -70.0) + 70.0; };
    for (const auto& [range, hz] : { std::pair { 0.0f, 183.0 }, { 1.0f, 408.0 } })
        check (resting (range, hz) > resting (range, hz * 0.9) + 2.0 && resting (range, hz) > resting (range, hz * 1.1) + 2.0, "at rest it peaks at " + juce::String (hz) + " Hz");
}

void miauCircuit (double)
{
    using C = MiauCircuit;
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<C> ("miau", { { "funk", { 0.40, 0.90, C::bandPass, false, true, 3.9e3, G::guitar }, -42.0 }, { "lead", { 0.50, 0.55, C::highPass, true, false, 3.9e3, G::guitar }, -37.0 },
                                      { "bass", { 0.45, 0.80, C::lowPass, false, true, 3.9e3, G::guitar }, -53.0 }, { "dirt", { 1.00, 1.00, C::highPass, true, false, 3.9e3, G::guitar }, -44.0 },
                                      { "soft", { 0.70, 1.00, C::bandPass, true, true, 3.9e3, G::guitar }, -35.0 }, { "short", { 0.45, 1.00, C::lowPass, true, true, 3.9e3, G::guitar }, -39.0 } });

    const auto between = [] (double value, double low, double high, const juce::String& what) { check (value >= low && value <= high, what + ": " + juce::String (value) + " Hz"); };
    const auto up = [] (double knob, bool high = true, double sense = 3.9e3) { return C::Controls { knob, 0.5, C::bandPass, high, true, sense, G::pedal }; };
    auto down = up (0.5);
    down.up = false;
    // The maker's figure: 1.5 mV, or 2.1 mV of peak, are enough for the effect.
    between (miauAt (up (1.0), 0.0021, 1.5), 2000.0, 7200.0, "Gain at 10 with the least signal");
    between (miauAt (up (1.0), 0.1, 1.0), 7000.0, 7300.0, "the top of the high range");
    between (miauAt (up (1.0, false), 0.1, 1.0), 3100.0, 3300.0, "the top of the low range");
    between (miauAt (down, 0.001, 1.0), 7000.0, 7300.0, "Down starts at the top");
    between (miauAt (down, 0.3, 1.5), 402.0, 620.0, "Down ends at the bottom");
    between (miauAt (up (0.6), 0.2, 0.5, 0.1), 2500.0, 3700.0, "a tenth of a second after the note, about an octave lower");
    between (miauAt (up (0.6), 0.2, 0.5, 0.45), 700.0, 1000.0, "half a second after the note");
}

//==============================================================================
// The speed stays the same, because two sweeps that began at different times never meet again.
const Subject noventa { "noventa", { { "speed", 40.0f } }, { { "speed", 40.0f }, { "version", 1.0f } }, {}, 9.0 };

void noventaChecks (double rate)
{
    checksFor (noventa, rate);
    const Listener ears { noventa, rate };

    // Far above the notches the four stages turn the signal once around, so both halves add up. Known: the pedal is louder than its bypass.
    ears.between (ears.level ({}, 12000.0) + 50.0, 4.5, 6.2, "the sum of clean and turned");
}

using ::harmonicsOf;

/** The same for a Noventa whose gates stand still. */
std::vector<double> harmonicsOf (NoventaCircuit::Version version, double gates, int bin, double volts, int count)
{
    NoventaCircuit circuit;
    circuit.holdGates (gates);
    circuit.prepare (192000.0, { 0.5, version });
    return harmonicsOf (circuit, bin, volts, count);
}

/** Hz of its deepest notch above that, with feedback. */
double notchAbove (double hz, double gates)
{
    auto quietest = 0.0, found = 0.0;

    for (int bin = (int) (hz / 192000.0 * 32768.0); bin < 800; bin = juce::jmax (bin + 1, (int) (1.02 * bin)))
        if (const auto level = harmonicsOf (NoventaCircuit::block, gates, bin, 0.001, 1)[0]; level < quietest)
        {
            quietest = level;
            found = bin * 192000.0 / 32768.0;
        }

    return found;
}

void noventaCircuit (double)
{
    using C = NoventaCircuit;
    circuitAgainstSpice<C> ("noventa", { { "slow", { 0.2, C::script }, -57.0 }, { "middle", { 0.6, C::script }, -56.0 }, { "fast", { 1.0, C::script }, -48.0 }, { "quiet", { 0.8, C::script }, -48.0 },
                                         { "loud", { 0.8, C::script }, -49.0 }, { "block", { 0.7, C::block }, -46.0 }, { "block_loud", { 0.9, C::block }, -50.0 } }, 1);

    // How far and how fast the oscillator moves the gates.
    const auto sweep = [] (double knob, double seconds)
    {
        C circuit;
        circuit.prepare (192000.0, { knob, C::script });
        auto low = 0.0, high = -10.0, before = 0.0, first = 0.0, last = 0.0;
        auto turns = 0;
        const auto middle = circuit.getGates();

        for (int i = 0; i < (int) (seconds * 192000.0); ++i)
        {
            circuit.process (barulheira::dsp::circuit::Pair (0.0));
            const auto now = circuit.getGates();
            low = juce::jmin (low, now);
            high = juce::jmax (high, now);

            if (before < middle && now >= middle && i > 9600)
            {
                (turns++ == 0 ? first : last) = i / 192000.0;
            }
            before = now;
        }

        return std::tuple { low, high, turns > 1 ? (last - first) / (turns - 1) : 0.0 };
    };

    // Eichas, Fink, Holters and Zoelzer measured one with feedback at its slowest speed: its upper notch goes up to 3.4 kHz, and is down at 650 Hz three seconds later.
    const auto [low, high, slowest] = sweep (0.0, 17.0);
    std::cout << "noventa: upper notch " << notchAbove (250.0, low) << " to " << notchAbove (1000.0, high) << " Hz, " << slowest << " s" << std::endl;
    checkNear (notchAbove (1000.0, high), 3400.0, 350.0, "noventa: highest place of its upper notch in Hz");
    check (notchAbove (250.0, low) < 650.0, "noventa: its upper notch comes down below 650 Hz");
    checkNear (slowest, 7.8, 0.6, "noventa: seconds of its slowest sweep");
    checkNear (1.0 / std::get<2> (sweep (1.0, 1.5)), 9.9, 0.6, "noventa: sweeps per second at its fastest");

    // They also measured what it makes of 1 V at 1 kHz with the gates held, here compared to the mean of all.
    const std::vector<double> measured { -18.0, -18.0, -21.0, -30.5, -41.0, -48.0, -54.0 };
    const auto ours = harmonicsOf (C::block, -2.58, 171, 1.0, (int) measured.size());
    auto offset = 0.0;
    for (size_t k = 0; k < measured.size(); ++k)
        offset += (ours[k] - measured[k]) / (double) measured.size();
    for (size_t k = 0; k < measured.size(); ++k)
        std::cout << "noventa: harmonic " << k + 1 << ": " << ours[k] - offset - measured[k] << " dB from the real one" << std::endl;
    for (size_t k = 0; k < measured.size(); ++k)
        checkNear (ours[k] - offset, measured[k], 4.0, "noventa: harmonic " + juce::String (k + 1) + " in dB, against a real one");

    // The gates stand still, so everything between the harmonics is folded back.
    const auto folded = harmonicsOf (C::block, -2.5, 451, 0.25, 1).back() - harmonicsOf (C::block, -2.5, 451, 0.25, 1).front();
    std::cout << "aliasing of noventa: " << folded << " dB" << std::endl;
    check (folded < -90.0, "noventa: aliasing " + juce::String (folded, 1) + " dB");
}

//==============================================================================
// Speed and Intensity stay the same: both shift the oscillator for good, as in the real one. Turning Intensity is checked on the cells.
const Subject remoinho { "remoinho", { { "speed", 50.0f }, { "intensity", 85.0f }, { "volume", 70.0f } }, { { "speed", 50.0f }, { "intensity", 85.0f }, { "volume", 100.0f } }, {}, 9.0 };

void remoinhoChecks (double rate)
{
    checksFor (remoinho, rate);
    const Listener ears { remoinho, rate };

    // Known: the pot is linear, so half a turn is half the voltage. What comes next hardly loads it.
    ears.between (ears.level ({ { "volume", 100.0f } }, 12000.0) - ears.level ({ { "volume", 50.0f } }, 12000.0), 5.8, 6.3, "Volume in the middle");
    // With the heel down the lamp is dark and nothing moves.
    ears.between (ears.level ({ { "speed", 0.0f } }, 1000.0) - ears.level ({ { "speed", 0.0f }, { "intensity", 0.0f } }, 1000.0), -0.05, 0.05, "Intensity does nothing with the heel down");
}

/** What the four photocells do in that time: lowest and highest ohms, and how often per second the first one gets dark. */
struct Sweep
{
    std::array<double, 4> low, high;
    double speed;
};

Sweep sweepOf (double speed, double intensity, double seconds, double intensityBefore = -1.0)
{
    RemoinhoCircuit circuit;
    const auto at = [speed] (double turn) { return RemoinhoCircuit::Controls { speed, turn, 1.0, RemoinhoCircuit::chorus, RemoinhoCircuit::Source::pedal }; };
    circuit.prepare (192000.0, at (intensityBefore < 0.0 ? intensity : intensityBefore));

    if (intensityBefore >= 0.0)
    {
        for (int i = 0; i < 96000; ++i)
            circuit.process (barulheira::dsp::circuit::Pair (0.0));
        circuit.setControls (at (intensity));
        for (int i = 0; i < 2 * 192000; ++i)
            circuit.process (barulheira::dsp::circuit::Pair (0.0));
    }

    Sweep s { { 1.0e12, 1.0e12, 1.0e12, 1.0e12 }, {}, 0.0 };
    std::vector<double> first;

    for (int i = 0; i < (int) (seconds * 3000.0); ++i)
    {
        for (int k = 0; k < 64; ++k)
            circuit.process (barulheira::dsp::circuit::Pair (0.0));
        for (int c = 0; c < 4; ++c)
        {
            s.low[(size_t) c]  = juce::jmin (s.low[(size_t) c],  circuit.getCell (c));
            s.high[(size_t) c] = juce::jmax (s.high[(size_t) c], circuit.getCell (c));
        }
        first.push_back (circuit.getCell (0));
    }

    const auto middle = std::sqrt (s.low[0] * s.high[0]);
    auto begin = 0, end = 0, turns = 0;
    for (int i = 1; i < (int) first.size(); ++i)
        if (first[(size_t) i - 1] < middle && first[(size_t) i] >= middle)
            (turns++ == 0 ? begin : end) = i;

    s.speed = turns > 1 ? 3000.0 * (turns - 1) / (end - begin) : 0.0;
    return s;
}

void remoinhoCircuit (double)
{
    using C = RemoinhoCircuit;
    using G = C::Source;
    using Pair = barulheira::dsp::circuit::Pair;

    // The cells stand still.
    const std::map<juce::String, std::array<double, 4>> cells { { "bright", { 15.0e3, 8.0e3, 9.0e3, 7.0e3 } }, { "middle", { 200.0e3, 90.0e3, 110.0e3, 80.0e3 } }, { "dark", { 2.0e6, 1.5e6, 2.0e6, 2.5e6 } },
                                                                { "vibrato", { 60.0e3, 25.0e3, 30.0e3, 20.0e3 } }, { "quiet", { 60.0e3, 25.0e3, 30.0e3, 20.0e3 } },
                                                                { "loud", { 40.0e3, 20.0e3, 20.0e3, 15.0e3 } }, { "guitar", { 40.0e3, 20.0e3, 20.0e3, 15.0e3 } } };
    circuitAgainstSpice<C> ("remoinho", { { "bright", { 0.7, 0.8, 1.0, C::chorus, G::pedal }, -69.0 }, { "middle", { 0.7, 0.8, 1.0, C::chorus, G::pedal }, -73.0 }, { "dark", { 0.7, 0.8, 1.0, C::chorus, G::pedal }, -56.0 },
                                          { "vibrato", { 0.7, 0.8, 0.6, C::vibrato, G::pedal }, -63.0 }, { "quiet", { 0.7, 0.8, 1.0, C::chorus, G::pedal }, -66.0 }, { "loud", { 0.7, 0.8, 1.0, C::chorus, G::pedal }, -69.0 },
                                          { "guitar", { 0.7, 0.8, 1.0, C::chorus, G::guitar }, -59.0 } }, 1,
                                        [&] (C& c, const juce::String& name) { c.holdCells (cells.at (name)); });

    // Oscillator, lamp and first cell, from the moment when it rises through 100 kilohms.
    {
        C moving;
        moving.prepare (192000.0, { 0.7, 0.8, 1.0, C::chorus, G::pedal });
        const auto next = [&] { for (int k = 0; k < 64; ++k) moving.process (Pair (0.0)); return std::log10 (moving.getCell (0)) - 5.0; };
        auto last = next(), now = next();
        while (! (last < 0.0 && now >= 0.0))
            last = std::exchange (now, next());

        auto at = last / (last - now);
        againstSpice ("remoinho_cell", 1, -30.0, [&] (double* volts)
        {
            *volts = last + at * (now - last);
            if ((at += 1.0 / 64.0) >= 1.0)
            {
                at -= 1.0;
                last = std::exchange (now, next());
            }
        });
    }

    // What Darabundit, Wedelich and Bischoff measured on a real one, in kilohms: the first cell at 4 Hz with the least Intensity but one, in the
    // middle and at the most, and the range of all four over all settings.
    const auto least = sweepOf (1.0, 0.028, 1.0), middle = sweepOf (1.0, 0.537, 1.0), most = sweepOf (1.0, 1.0, 1.0), slow = sweepOf (0.0067, 1.0, 5.0), widest = sweepOf (0.55, 1.0, 2.5);
    const auto near = [] (double ohms, double kilohms, double share, const juce::String& what)
    {
        std::cout << "remoinho: " << what << " " << ohms * 1.0e-3 << " kilohms, the real one " << kilohms << std::endl;
        check (std::abs (std::log (ohms * 1.0e-3 / kilohms)) < std::log (1.0 + share), "remoinho: " + what + " " + juce::String (ohms * 1.0e-3, 1) + " kilohms, the real one " + juce::String (kilohms));
    };
    near (least.low[0], 204.0, 0.25, "brightest with hardly any Intensity");
    near (least.high[0], 340.0, 0.25, "darkest with hardly any Intensity");
    near (middle.low[0], 24.0, 0.35, "brightest with Intensity in the middle");      // their figure can be read to 4 kilohms
    near (middle.high[0], 904.0, 0.25, "darkest with Intensity in the middle");
    near (most.high[0], 1193.0, 0.25, "darkest with all of it");
    const std::array<double, 4> lowest { 12.7, 6.86, 7.69, 6.22 }, highest { 2790.0, 2590.0, 3320.0, 4160.0 };
    for (size_t c = 0; c < 4; ++c)
    {
        near (most.low[c], lowest[c], 0.40, "brightest cell " + juce::String (c + 1));
        near (widest.high[c], highest[c], 0.25, "darkest cell " + juce::String (c + 1));
    }

    std::cout << "remoinho: " << slow.speed << " to " << most.speed << " sweeps per second" << std::endl;
    checkNear (slow.speed, 0.86, 0.03, "remoinho: sweeps per second at its slowest");
    checkNear (most.speed, 4.25, 0.08, "remoinho: sweeps per second at its fastest");

    const auto turned = sweepOf (0.5, 1.0, 2.0, 0.3), fixed = sweepOf (0.5, 1.0, 2.0);
    checkNear (turned.low[0] / fixed.low[0], 1.0, 0.01, "remoinho: Intensity arrives when it is turned, brightest");
    checkNear (turned.high[0] / fixed.high[0], 1.0, 0.01, "remoinho: Intensity arrives when it is turned, darkest");

    // The cells stand still, so everything between the harmonics is folded back, as soon as the bias has settled.
    C still;
    still.holdCells ({ 40.0e3, 20.0e3, 20.0e3, 15.0e3 });
    still.prepare (192000.0, { 0.7, 0.8, 1.0, C::chorus, G::pedal });
    for (int i = 0; i < 4; ++i)
        harmonicsOf (still, 451, 0.5, 1);
    const auto levels = harmonicsOf (still, 451, 0.5, 1);
    std::cout << "aliasing of remoinho: " << levels.back() - levels.front() << " dB" << std::endl;
    check (levels.back() - levels.front() < -90.0, "remoinho: aliasing " + juce::String (levels.back() - levels.front(), 1) + " dB");
}

//==============================================================================
// The rate stays the same, because two sweeps that began at different times never meet again.
const Subject coro { "coro", { { "rate", 30.0f }, { "depth", 50.0f } }, { { "rate", 30.0f }, { "depth", 100.0f } }, {}, 6.0 };

void coroChecks (double rate)
{
    checksFor (coro, rate);
    const Listener ears { coro, rate };

    // Far above the filters around the chip only the clean half is left, and it comes out as it went in.
    ears.between (ears.level ({}, 16000.0) + 50.0, -1.5, 1.5, "highs pass unchanged");
}

/** Per cent of distortion that the delay chip of this pedal makes of a sine with this level at its input. dbm: effective volts compared to 0.775 V. */
template <typename Circuit = CoroCircuit>
double chipDistortion (double dbm)
{
    struct Chip
    {
        barulheira::dsp::circuit::Pair process (barulheira::dsp::circuit::Pair volts) { return Circuit::bend (volts); }
    } chip;

    const auto levels = harmonicsOf (chip, 100, 0.775 * std::sqrt (2.0) * std::pow (10.0, dbm / 20.0), 20);
    auto sum = 0.0;
    for (size_t k = 1; k < 20; ++k)
        sum += std::pow (10.0, (levels[k] - levels[0]) / 10.0);
    return 100.0 * std::sqrt (sum);
}

void coroCircuit (double)
{
    using Pair = barulheira::dsp::circuit::Pair;

    // The clock stands still, which ngspice can follow.
    const std::map<juce::String, double> delays { { "middle", 0.00465 }, { "short", 0.0035 }, { "long", 0.0057 }, { "quiet", 0.0040 }, { "loud", 0.0050 } };
    circuitAgainstSpice<CoroCircuit> ("coro", { { "middle", {}, -58.0 }, { "short", {}, -65.0 }, { "long", {}, -45.0 }, { "quiet", {}, -53.0 }, { "loud", {}, -55.0 } }, 1,
                                      [&] (CoroCircuit& c, const juce::String& name) { c.holdDelay (delays.at (name)); });

    // The voltage that moves the clock.
    CoroCircuit moving;
    moving.prepare (192000.0, { 0.9, 1.0 });
    againstSpice ("coro_sweep", 1, -40.0, [&] (double* volts)
    {
        moving.process (Pair (0.0));
        *volts = moving.getControl();
    });

    // Somebody measured the clock of a real one: 110 kHz with Depth at zero, 100 to 128 kHz in the middle. And its oscillator: 0.3 to 3.5 Hz.
    const auto sweep = [] (double rateKnob, double depth, double seconds)
    {
        CoroCircuit circuit;
        circuit.prepare (192000.0, { rateKnob, depth });
        auto low = 1.0, high = 0.0, first = 0.0, last = 0.0, before = 1.0;
        auto turns = 0;

        for (int i = 0; i < (int) (seconds * 192000.0); ++i)
        {
            circuit.process (Pair (0.0));
            const auto now = circuit.getDelay();
            low = juce::jmin (low, now);
            high = juce::jmax (high, now);
            if (before < 0.0046 && now >= 0.0046)
                (turns++ == 0 ? first : last) = i / 192000.0;
            before = now;
        }

        return std::array { 0.512 / high, 0.512 / low, turns > 1 ? (turns - 1) / (last - first) : 0.0 };
    };

    checkNear (sweep (0.0, 0.0, 1.0)[0], 110.0, 1.0, "coro: kHz of its clock without Depth");
    const auto slow = sweep (0.0, 0.5, 11.0), fast = sweep (1.0, 0.5, 3.0);
    std::cout << "coro: clock " << slow[0] << " to " << slow[1] << " kHz, " << slow[2] << " to " << fast[2] << " Hz" << std::endl;
    checkNear (slow[0], 100.0, 4.0, "coro: slowest clock in kHz with Depth in the middle");
    checkNear (slow[1], 128.0, 6.0, "coro: fastest clock in kHz with Depth in the middle");
    checkNear (slow[2], 0.31, 0.03, "coro: sweeps per second at its slowest");
    checkNear (fast[2], 3.5, 0.15, "coro: sweeps per second at its fastest");

    // The data sheet of the chip, for a supply of 9 V: 2.5 % at 1.4 dBm, and 1 % at 6 dB less.
    checkNear (chipDistortion (1.4), 2.5, 0.2, "coro: per cent of distortion of the chip at its limit");
    checkNear (chipDistortion (-4.6), 0.97, 0.1, "coro: per cent of distortion of the chip 6 dB below");
    // Boss allows 0 dBm at 100 Hz and -10 dBm at 1 kHz at the input of the pedal, and makes the chip clip with +3 dBm at 200 Hz to adjust it.
    // The treble boost in front of the chip adds 0.2, 7.7 and 0.9 dB.
    const auto lows = chipDistortion (0.2), mids = chipDistortion (-2.3), clipped = chipDistortion (3.9);
    std::cout << "coro: distortion of the chip " << lows << " %, " << mids << " %, clipped " << clipped << " %" << std::endl;
    check (lows < 2.5 && mids < 2.5, "coro: the chip is clean enough at the highest input that Boss allows");
    check (clipped > 5.0, "coro: the chip clips where Boss makes it clip to adjust it");

    // Everything between the harmonics is folded back, by the chip itself or by us.
    CoroCircuit held;
    held.holdDelay (0.00465);
    held.prepare (192000.0, { 0.5, 0.5 });
    const auto levels = harmonicsOf (held, 451, 0.25, 1);
    std::cout << "aliasing of coro: " << levels.back() - levels.front() << " dB" << std::endl;
    check (levels.back() - levels.front() < -80.0, "coro: aliasing " + juce::String (levels.back() - levels.front(), 1) + " dB");
}

//==============================================================================
const Subject mare { "mare", { { "level", 70.0f }, { "eq", 50.0f }, { "rate", 30.0f }, { "depth", 50.0f } }, { { "level", 100.0f }, { "eq", 100.0f }, { "rate", 30.0f }, { "depth", 100.0f } }, {}, 6.0 };
const Subject mareApart { "mare", { { "level", 70.0f }, { "eq", 50.0f }, { "rate", 30.0f }, { "depth", 50.0f }, { "stereo", 1.0f } }, { { "level", 100.0f }, { "eq", 100.0f }, { "depth", 100.0f }, { "stereo", 1.0f } }, {}, 6.0 };

void mareChecks (double rate)
{
    checksFor (mare, rate);
    const Listener ears { mare, rate };

    // At its lowest Effect Level the delayed half is 16 dB weaker, and with EQ down nothing above 500 Hz is left of it.
    ears.between (ears.level ({ { "level", 0.0f }, { "eq", 0.0f } }, 5000.0) + 50.0, -1.0, 1.0, "highs of the plain half");
}

void mareCircuit (double)
{
    using Pair = barulheira::dsp::circuit::Pair;

    // The clock stands still, which ngspice can follow.
    const std::map<juce::String, double> delays { { "middle", 0.00455 }, { "bright", 0.0032 }, { "quiet", 0.0040 }, { "loud", 0.0050 } };
    circuitAgainstSpice<MareCircuit> ("mare", { { "middle", { 0.5, 0.5, 0.0, 0.0, false }, -62.0 }, { "bright", { 1.0, 1.0, 0.0, 0.0, false }, -65.0 },
                                                { "quiet", { 0.0, 0.5, 0.0, 0.0, false }, -69.0 }, { "loud", { 0.8, 0.7, 0.0, 0.0, false }, -57.0 } }, 1,
                                      [&] (MareCircuit& c, const juce::String& name) { c.holdDelay (delays.at (name)); });

    // With a plug in the second output, only the first one is compared.
    MareCircuit alone;
    alone.holdDelay (0.0057);
    alone.prepare (192000.0, { 0.7, 0.0, 0.0, 0.0, true });
    againstSpice ("mare_alone", 1, -45.0, [&] (double* volts)
    {
        std::array<double, 2> out;
        alone.process (Pair (*volts)).store (out.data());
        *volts = out[0];
    });

    // The voltage that moves the clock.
    MareCircuit moving;
    moving.prepare (192000.0, { 0.5, 0.5, 0.9, 1.0, false });
    againstSpice ("mare_sweep", 1, -40.0, [&] (double* volts)
    {
        moving.process (Pair (0.0));
        *volts = moving.getControl();
    });

    // How far and how fast it sweeps.
    const auto sweep = [] (double rateKnob, double depth, double seconds)
    {
        MareCircuit circuit;
        circuit.prepare (192000.0, { 0.5, 0.5, rateKnob, depth, false });
        auto low = 1.0, high = 0.0, first = 0.0, last = 0.0, before = 1.0;
        auto turns = 0;

        for (int i = 0; i < (int) (seconds * 192000.0); ++i)
        {
            circuit.process (Pair (0.0));
            const auto now = circuit.getDelay();
            low = juce::jmin (low, now);
            high = juce::jmax (high, now);
            if (before < 0.0045 && now >= 0.0045)
                (turns++ == 0 ? first : last) = i / 192000.0;
            before = now;
        }

        return std::array { 1000.0 * low, 1000.0 * high, turns > 1 ? (turns - 1) / (last - first) : 0.0 };
    };

    const auto still = sweep (0.0, 0.0, 0.5), slow = sweep (0.0, 1.0, 11.5), fast = sweep (1.0, 1.0, 2.0);
    std::cout << "mare: " << still[0] << " ms without Depth, " << slow[0] << " to " << slow[1] << " ms with all of it, " << slow[2] << " to " << fast[2] << " Hz" << std::endl;
    checkNear (still[0], 4.55, 0.05, "mare: milliseconds without Depth");
    checkNear (slow[0], 3.1, 0.2, "mare: shortest delay in ms");
    checkNear (slow[1], 5.6, 0.2, "mare: longest delay in ms");
    checkNear (slow[2], 0.27, 0.02, "mare: sweeps per second at its slowest");
    checkNear (fast[2], 4.7, 0.2, "mare: sweeps per second at its fastest");

    // The data sheet of the chip, for a supply of 8 V: 2.5 % at -0.2 dBm, and 1 % at 6 dB less.
    checkNear (chipDistortion<MareCircuit> (-0.2), 2.5, 0.2, "mare: per cent of distortion of the chip at its limit");
    checkNear (chipDistortion<MareCircuit> (-6.2), 1.0, 0.1, "mare: per cent of distortion of the chip 6 dB below");
    // Boss names -3 dBm at 100 Hz and -10 dBm at 1 kHz as the highest levels. The treble boost adds 0.1 and 7.7 dB, and R13 takes 0.4 dB.
    const auto lows = chipDistortion<MareCircuit> (-3.3), mids = chipDistortion<MareCircuit> (-2.7);
    std::cout << "mare: distortion of the chip " << lows << " %, " << mids << " % at the highest levels that Boss names" << std::endl;
    check (lows < 2.5 && mids < 2.5, "mare: the chip is clean enough at the highest levels that Boss names");

    // With a cable in the second output the plain signal is only there, and only the effect in the first one.
    MareCircuit apart;
    apart.holdDelay (0.0040);
    apart.prepare (192000.0, { 1.0, 1.0, 0.5, 0.5, true });
    auto early = 0.0, late = 0.0, difference = 0.0, plain = 0.0;
    for (int i = 0; i < 1920; ++i)
    {
        const auto in = 0.1 * std::sin (juce::MathConstants<double>::twoPi * 1000.0 * i / 192000.0);
        std::array<double, 2> out;
        apart.process (Pair (in)).store (out.data());
        (i < 760 ? early : late) = juce::jmax (i < 760 ? early : late, std::abs (out[0]));
        difference = juce::jmax (difference, std::abs (out[1] - in));
        plain = juce::jmax (plain, std::abs (out[1]));
    }
    std::cout << "mare: first output " << early << " V before the delay and " << late << " V after it, second " << plain << " V, off by " << difference << " V" << std::endl;
    check (early < 1.0e-5 && late > 0.08, "mare: with two cables the first output only has the effect");
    check (plain > 0.09 && difference < 0.003, "mare: with two cables the second output has the plain signal");

    // Everything between the harmonics is folded back, by the chip itself or by us.
    MareCircuit held;
    held.holdDelay (0.00455);
    held.prepare (192000.0, { 0.5, 0.5, 0.5, 0.5, false });
    const auto levels = harmonicsOf (held, 451, 0.25, 1);
    std::cout << "aliasing of mare: " << levels.back() - levels.front() << " dB" << std::endl;
    check (levels.back() - levels.front() < -80.0, "mare: aliasing " + juce::String (levels.back() - levels.front(), 1) + " dB");
}

//==============================================================================
const Subject alicerce { "alicerce",
                         { { "presence", 50.0f }, { "drive", 50.0f }, { "level", 50.0f } },
                         { { "presence", 100.0f }, { "drive", 100.0f }, { "bass", 80.0f }, { "treble", 80.0f }, { "level", 100.0f } },
                         { { 440.0, -95.0 }, { 1318.5, -90.0 }, { 2637.0, -80.0 } }, 16.0 };

void alicerceChecks (double rate)
{
    checksFor (alicerce, rate);
    const Listener ears { alicerce, rate };
    const auto level = [&] (std::map<juce::String, float> knobs, double hz)
    {
        auto all = std::map<juce::String, float> { { "presence", 0.0f }, { "drive", 0.0f }, { "blend", 100.0f }, { "level", 100.0f } };
        for (const auto& [id, value] : knobs)
            all[id] = value;
        return ears.level (all, hz);
    };

    // The curve that kanengomibako calculated for the same drawing: +1 dB at 100 Hz, +1.7 dB at 3 kHz, -35 dB in the notch at 790 Hz, each before 6.8 dB
    // of gain less 2 dB in Level and Blend.
    ears.between (level ({}, 3000.0) - level ({}, 100.0), -0.7, 1.7, "the highs stand as high as the lows");
    ears.between (level ({}, 100.0) - level ({}, 790.0), 30.0, 45.0, "the notch in the mids");
    ears.between (level ({}, 3000.0) - level ({}, 10000.0), 29.0, 35.0, "nothing above");
    // 3.3k to 103.3k against 330k and 100 pF in the leg of an amplifier with 0.71 MHz: 36.9 less 11.1 dB at 3 kHz.
    ears.between (level ({ { "drive", 100.0f } }, 3000.0) - level ({}, 3000.0), 25.3, 26.3, "Drive adds");
    // The same tone controls in his drawing: +12 and -12 dB at 100 Hz, +8.6 and -18 dB at 10 kHz.
    const auto tone = [&] (const juce::String& id, float turn, double hz) { return level ({ { "blend", 0.0f }, { id, turn } }, hz) - level ({ { "blend", 0.0f } }, hz); };
    ears.between (tone ("bass", 100.0f, 100.0), 10.5, 13.0, "Bass lifts");
    ears.between (tone ("bass", 0.0f, 100.0), -13.0, -10.5, "Bass cuts");
    ears.between (tone ("treble", 100.0f, 10000.0), 7.6, 9.6, "Treble lifts");
    ears.between (tone ("treble", 0.0f, 10000.0), -19.5, -16.5, "Treble cuts");
    // Clean, both gain knobs do next to nothing. C1 keeps 72 ohms between the knob and the clean bass, so a little of the other side comes through.
    ears.between (level ({ { "blend", 0.0f }, { "presence", 100.0f }, { "drive", 100.0f } }, 1000.0) - level ({ { "blend", 0.0f } }, 1000.0), -0.3, 0.3, "Presence and Drive do next to nothing to the clean bass");
}

void alicerceCircuit (double)
{
    circuitAgainstSpice<AlicerceCircuit> ("alicerce", { { "bass",  { 0.5, 0.5, 0.5, 0.5, 1.0, 0.5, false }, -76.0 }, { "full",    { 1.0, 1.0, 0.8, 0.8, 1.0, 0.9, false }, -58.0 },
                                                        { "clean", { 0.2, 0.1, 0.6, 0.4, 0.5, 0.7, false }, -70.0 }, { "quiet",   { 0.7, 0.8, 0.3, 0.7, 1.0, 0.6, false }, -73.0 },
                                                        { "guitar", { 0.6, 0.7, 0.5, 0.3, 0.9, 0.6, false }, -68.0 }, { "phantom", { 0.4, 0.9, 0.7, 0.6, 1.0, 0.8, true }, -62.0 } });
}

//==============================================================================
const Settings oneVoice { { "trigger", 100.0f }, { "sub", 0.0f }, { "guitar", 0.0f }, { "octave", 0.0f }, { "square", 0.0f }, { "delay", 0.0f }, { "resonance", 0.0f }, { "start", 100.0f }, { "stop", 100.0f }, { "rate", 0.0f } };
const Subject microbio { "microbio",
                         { { "sub", 70.0f }, { "guitar", 50.0f }, { "octave", 40.0f }, { "square", 50.0f }, { "resonance", 60.0f }, { "stop", 60.0f } },
                         { { "sub", 100.0f }, { "guitar", 100.0f }, { "octave", 100.0f }, { "square", 100.0f }, { "resonance", 100.0f }, { "start", 100.0f }, { "stop", 100.0f }, { "trimmer", 2.0f } },
                         { { 440.0, -50.0 }, { 1318.5, -75.0 } }, 13.0, 2, -100.0 };

/** Seconds until a note is half as loud as it gets. */
double secondsToSwell (const Settings& settings)
{
    constexpr auto rate = 48000.0;
    Rig rig ("microbio", rate, 1, 64, settings);
    auto audio = sine (rate, 1, 3.0, 220.0, -14.0);
    audio.clear (0, 0, 4800);
    rig.run (audio);
    const auto end = audio.getNumSamples(), window = 480;
    const auto loud = audio.getRMSLevel (0, end - 4800, 4800);
    for (int at = 0; at < end - window; at += window)
        if (audio.getRMSLevel (0, at, window) > 0.5f * loud)
            return at / rate - 0.1;
    return 0.0;
}

void microbioChecks (double rate)
{
    checksFor (microbio, rate);

    // Harmonics of half the note: the octave below, the note, one and a half times the note, the octave above.
    const auto voice = [&] (const Settings& more, double hz = 220.0, double db = -20.0) { return spectrum ("microbio", rate, hz, db, with (oneVoice, more), 2).harmonicDb; };
    const auto below = voice ({ { "sub", 100.0f } }), note = voice ({ { "guitar", 100.0f } }), above = voice ({ { "octave", 100.0f } }), square = voice ({ { "square", 100.0f } });
    const Listener ears { microbio, rate };
    ears.between (note[1], -21.0, -18.5, "the guitar comes out as loud as it goes in");
    ears.between (above[3] - above[1], 60.0, 120.0, "the octave above without the note");
    ears.between (square[1] - square[3], 60.0, 120.0, "the square wave has no even harmonics");
    ears.between (square[1] - square[5], 8.0, 14.0, "and its third is a third as loud, or less behind the filter");
    ears.between (below[0] - below[1], 2.0, 7.0, "the octave below over the note, of which every second cycle is left");

    // 150 Hz at one end of the sliders, with 18 dB per octave, and far above at the other.
    const auto open = voice ({ { "guitar", 100.0f } }, 1000.0), closed = voice ({ { "guitar", 100.0f }, { "start", 0.0f }, { "stop", 0.0f } }, 1000.0);
    ears.between (open[1] - closed[1], 45.0, 55.0, "the filter closes");

    // Below 2 mV the pedal takes the end of a note for noise, and shuts.
    ears.between (voice ({ { "guitar", 100.0f } }, 220.0, -45.0)[1], -46.0, -43.0, "a soft note");
    ears.between (voice ({ { "guitar", 100.0f } }, 220.0, -60.0)[1], -400.0, -110.0, "hum");

    if (juce::exactlyEqual (rate, 48000.0))
        for (const auto& [knob, least, most] : std::vector<std::tuple<float, double, double>> { { 0.0f, 0.0, 0.02 }, { 50.0f, 0.3, 0.45 }, { 100.0f, 0.6, 0.85 } })
        {
            const auto seconds = secondsToSwell (with (oneVoice, { { "guitar", 100.0f }, { "delay", knob } }));
            check (seconds >= least && seconds <= most, "Attack Delay at " + juce::String (knob) + " takes " + juce::String (seconds) + " s");
        }
}

void microbioCircuit (double)
{
    const auto set = [] (std::array<double, 10> s, bool bass = false) { return MicrobioCircuit::Controls { s[0], s[1], s[2], s[3], s[4], s[5], s[6], s[7], s[8], s[9], 5.0, bass, MicrobioCircuit::Source::guitar }; };
    circuitAgainstSpice<MicrobioCircuit> ("microbio", { { "guitar", set ({ 1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.6, 0.6, 0.3 }), -56.0 }, { "octave", set ({ 1.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.7, 0.7, 0.3 }), -47.0 },
                                                        { "square", set ({ 1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.8, 0.8, 0.3 }), -52.0 }, { "sub",    set ({ 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.8, 0.8, 0.3 }), -60.0 },
                                                        { "sweep",  set ({ 1.0, 0.8, 0.4, 0.0, 0.5, 0.0, 0.8, 0.9, 0.2, 0.3 }), -45.0 }, { "bowed",  set ({ 1.0, 0.0, 0.8, 0.6, 0.3, 0.5, 0.4, 0.1, 0.8, 0.5 }), -35.0 },
                                                        { "bass",   set ({ 1.0, 1.0, 0.0, 0.0, 0.6, 0.0, 0.3, 0.8, 0.1, 0.05 }, true), -49.0 }, { "loud",  set ({ 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 1.0, 1.0, 0.3, 0.2 }), -27.0 } }, 1);
}

//==============================================================================
// Pitch stays the same, because two oscillators that were apart once never meet again.
const Subject campainha { "campainha",
                          { { "volume", 40.0f }, { "modulation", 100.0f } },
                          { { "volume", 100.0f }, { "modulation", 60.0f } }, {}, 13.0 };
/** The guitar alone. What is left between its harmonics are the bells that get past the end of the slider, 83 dB down. */
const Subject campainhaDry { "campainha", {}, { { "volume", 100.0f }, { "modulation", 0.0f } }, { { 440.0, -80.0 }, { 1318.5, -80.0 }, { 2637.0, -78.0 } }, 13.0 };

/** Levels in dB at these frequencies, of what the circuit makes of a tone. */
std::vector<double> partialsOf (const CampainhaCircuit::Controls& controls, double hz, double volts, const std::vector<double>& wanted)
{
    constexpr auto rate = 384.0e3;
    constexpr int n = 1 << 18;
    CampainhaCircuit circuit;
    circuit.prepare (rate, controls);
    std::vector<std::complex<double>> sums (wanted.size());

    for (int i = 0; i < 2 * n; ++i)
    {
        std::array<double, 4> out {};
        circuit.process (barulheira::dsp::circuit::Pair (volts * std::sin (juce::MathConstants<double>::twoPi * hz * i / rate))).store (out.data());

        if (i >= n)
        {
            // A window that hides what lies more than four steps of 1.5 Hz away.
            const auto turn = juce::MathConstants<double>::twoPi * (i - n) / n;
            const auto share = out[0] * (0.35875 - 0.48829 * std::cos (turn) + 0.14128 * std::cos (2.0 * turn) - 0.01168 * std::cos (3.0 * turn)) / 0.35875;
            for (size_t k = 0; k < wanted.size(); ++k)
                sums[k] += share * std::polar (2.0 / n, -juce::MathConstants<double>::twoPi * wanted[k] * i / rate);
        }
    }

    std::vector<double> levels;
    for (const auto& s : sums)
        levels.push_back (toDb (std::abs (s)));
    return levels;
}

/** Pitch of the oscillator in Hz, and its volts from top to bottom at test point A. */
std::pair<double, double> carrierOf (double pitch, bool high)
{
    constexpr auto rate = 1536.0e3;
    CampainhaCircuit circuit;
    circuit.prepare (rate, { 0.0, pitch, 1.0, high, 0.3, 0.0, CampainhaCircuit::Source::pedal });
    auto first = 0.0, last = 0.0, before = 0.0, top = 0.0, bottom = 0.0;
    auto turns = -1;

    for (int i = 0; i < (int) (0.4 * rate); ++i)
    {
        circuit.process (barulheira::dsp::circuit::Pair (0.0));
        const auto now = circuit.getCarrier();

        if (i > (int) (0.15 * rate))
        {
            top = juce::jmax (top, now);
            bottom = juce::jmin (bottom, now);

            if (before < 0.0 && now >= 0.0)
                (++turns == 0 ? first : last) = i - now / (now - before);
        }

        before = now;
    }

    return { turns * rate / (last - first), top - bottom };
}

void campainhaChecks (double rate)
{
    checksFor (campainha, rate);
    aliasing (campainhaDry, rate);
    const Listener ears { campainha, rate };

    // The slider divides both signals by 8. With the oscillator away, what is left are the preamp and half of the slider.
    ears.between (ears.level ({ { "modulation", 0.0f }, { "volume", 100.0f }, { "source", 3.0f } }, 1000.0, -60.0) + 60.0, 14.5, 17.0, "the guitar alone, Volume at 10");
    // The transistor between the chip and the last op amp closes when the guitar gets quiet.
    const auto sung = [&] (float squelch, double db) { return ears.level ({ { "squelch", squelch }, { "source", 3.0f } }, 440.0, db); };
    ears.between (sung (0.0f, -20.0) - sung (0.0f, -40.0), 38.0, 70.0, "tight: 20 dB softer is much softer");
    ears.between (sung (2.0f, -40.0) - sung (0.0f, -40.0), 9.0, 40.0, "loose: soft notes stay longer");
}

void campainhaCircuit (double)
{
    using C = CampainhaCircuit;
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<C> ("campainha", { { "bell", { 0.50, 0.35, 1.0, true, 0.24, 0.0, G::guitar }, -36.0 }, { "half", { 0.45, 0.70, 0.5, false, 0.24, 0.0, G::guitar }, -46.0 },
                                           { "shake", { 0.50, 0.00, 1.0, false, 0.24, 0.0, G::guitar }, -50.0 }, { "loud", { 1.00, 0.20, 0.8, true, 0.24, 0.0, G::guitar }, -38.0 },
                                           { "short", { 0.45, 0.10, 1.0, true, 0.20, 0.0, G::guitar }, -44.0 }, { "leak", { 0.60, 0.60, 1.0, false, 0.30, -0.03, G::guitar }, -46.0 } }, 8);

    // What the simulator finds with the same parts, and what the maker asks for at test point A: 5.5 V from top to bottom.
    const auto [highest, volts] = carrierOf (1.0, true);
    checkNear (highest, 3701.0, 2.0, "campainha: Hz at the top of the high range");
    checkNear (volts, 5.5, 0.05, "campainha: volts at test point A with Pitch at 10");
    checkNear (carrierOf (0.0, true).first, 339.2, 0.3, "campainha: Hz at the bottom of the high range");
    checkNear (carrierOf (1.0, false).first, 341.0, 3.0, "campainha: Hz at the top of the low range");
    checkNear (carrierOf (0.0, false).first, 30.9, 0.2, "campainha: Hz at the bottom of the low range");

    // Only sums and differences come out of the chip: neither the tone that goes in nor the oscillator.
    const auto carrier = carrierOf (0.35, true).first;
    const auto ring = partialsOf ({ 0.5, 0.35, 1.0, true, 0.3, 0.0, G::pedal }, 300.0, 0.2, { carrier - 300.0, carrier + 300.0, 300.0, carrier });
    std::cout << "campainha: difference " << ring[0] << ", sum " << ring[1] << ", tone " << ring[2] << ", oscillator " << ring[3] << " dB" << std::endl;
    checkNear (ring[0], ring[1], 0.5, "campainha: sum and difference are equally loud");
    check (ring[2] < ring[0] - 55.0 && ring[3] < ring[0] - 55.0, "campainha: neither the tone nor the oscillator gets through");
    const auto off = partialsOf ({ 0.5, 0.35, 1.0, true, 0.3, 0.03, G::pedal }, 300.0, 0.2, { carrier - 300.0, carrier });
    check (off[1] > off[0] - 45.0 && off[1] < off[0] - 20.0, "campainha: with the trimmer a little off the oscillator can be heard");

    // The oscillator is no perfect sine, so there are more pairs of tones. Whatever lies between them would be folded back.
    std::vector<double> between;
    for (int k = 1; k <= 30; ++k)
        between.push_back (k * 613.0 + 71.0);
    const auto rest = partialsOf ({ 0.5, 0.35, 1.0, true, 0.3, 0.0, G::pedal }, 300.0, 0.2, between);
    const auto folded = *std::max_element (rest.begin(), rest.end()) - ring[0];
    std::cout << "aliasing of campainha: " << folded << " dB" << std::endl;
    check (folded < -75.0, "campainha: aliasing " + juce::String (folded, 1) + " dB");
}
}

std::vector<TestGroup> classicPedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Grito", rates, gritoChecks }, { "Grito circuit", {}, gritoCircuit }, { "Grito cost", {}, [] (double) { cost (grito); } },
             { "Faisca", rates, faiscaChecks }, { "Faisca circuit", {}, faiscaCircuit }, { "Faisca cost", {}, [] (double) { cost (faisca); } },
             { "Valvula", rates, valvulaChecks }, { "Valvula circuit", {}, valvulaCircuit }, { "Valvula cost", {}, [] (double) { cost (valvula); } },
             { "Brasa", rates, brasaChecks }, { "Brasa circuit", {}, brasaCircuit }, { "Brasa cost", {}, [] (double) { cost (brasa); } },
             { "Serra", rates, serraChecks }, { "Serra circuit", {}, serraCircuit }, { "Serra cost", {}, [] (double) { cost (serra); } },
             { "Careta", rates, caretaChecks }, { "Careta circuit", {}, caretaCircuit }, { "Careta cost", {}, [] (double) { cost (careta); cost (caretaGermanium); } },
             { "Torto", rates, tortoChecks }, { "Torto circuit", {}, tortoCircuit }, { "Torto cost", {}, [] (double) { cost (torto); } },
             { "Birra", rates, birraChecks }, { "Birra circuit", {}, birraCircuit }, { "Birra cost", {}, [] (double) { cost (birra); cost (birraBuffered); } },
             { "Miau", rates, miauChecks }, { "Miau circuit", {}, miauCircuit }, { "Miau cost", {}, [] (double) { cost (miau); } },
             { "Noventa", rates, noventaChecks }, { "Noventa circuit", {}, noventaCircuit }, { "Noventa cost", {}, [] (double) { cost (noventa); } },
             { "Remoinho", rates, remoinhoChecks }, { "Remoinho circuit", {}, remoinhoCircuit }, { "Remoinho cost", {}, [] (double) { cost (remoinho); } },
             { "Coro", rates, coroChecks }, { "Coro circuit", {}, coroCircuit }, { "Coro cost", {}, [] (double) { cost (coro); } },
             { "Mare", rates, mareChecks }, { "Mare circuit", {}, mareCircuit }, { "Mare cost", {}, [] (double) { cost (mare); cost (mareApart); } },
             { "Alicerce", rates, alicerceChecks }, { "Alicerce circuit", {}, alicerceCircuit }, { "Alicerce cost", {}, [] (double) { cost (alicerce); } },
             { "Microbio", rates, microbioChecks }, { "Microbio circuit", {}, microbioCircuit }, { "Microbio cost", {}, [] (double) { cost (microbio); } },
             { "Campainha", rates, campainhaChecks }, { "Campainha circuit", {}, campainhaCircuit }, { "Campainha cost", {}, [] (double) { cost (campainha); } } };
}
