// Measures the pedals that are nothing but their circuit and look like a certain real one.

#include "CircuitTesting.h"

#include "BirraCircuit.h"
#include "BrasaCircuit.h"
#include "CaretaCircuit.h"
#include "GritoCircuit.h"
#include "SerraCircuit.h"
#include "TortoCircuit.h"

namespace
{
using barulheira::BirraCircuit;
using barulheira::BrasaCircuit;
using barulheira::CaretaCircuit;
using barulheira::GritoCircuit;
using barulheira::SerraCircuit;
using barulheira::TortoCircuit;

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
}

std::vector<TestGroup> classicPedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Grito", rates, gritoChecks }, { "Grito circuit", {}, gritoCircuit }, { "Grito cost", {}, [] (double) { cost (grito); } },
             { "Brasa", rates, brasaChecks }, { "Brasa circuit", {}, brasaCircuit }, { "Brasa cost", {}, [] (double) { cost (brasa); } },
             { "Serra", rates, serraChecks }, { "Serra circuit", {}, serraCircuit }, { "Serra cost", {}, [] (double) { cost (serra); } },
             { "Careta", rates, caretaChecks }, { "Careta circuit", {}, caretaCircuit }, { "Careta cost", {}, [] (double) { cost (careta); cost (caretaGermanium); } },
             { "Torto", rates, tortoChecks }, { "Torto circuit", {}, tortoCircuit }, { "Torto cost", {}, [] (double) { cost (torto); } },
             { "Birra", rates, birraChecks }, { "Birra circuit", {}, birraCircuit }, { "Birra cost", {}, [] (double) { cost (birra); cost (birraBuffered); } } };
}
