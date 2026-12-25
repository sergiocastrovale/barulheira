// Measures the pedals that are nothing but their circuit and look like a certain real one.

#include "CircuitTesting.h"

#include "GritoCircuit.h"

namespace
{
using barulheira::GritoCircuit;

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
}

std::vector<TestGroup> classicPedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Grito", rates, gritoChecks }, { "Grito circuit", {}, gritoCircuit }, { "Grito cost", {}, [] (double) { cost (grito); } } };
}
