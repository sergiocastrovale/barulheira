// Measures the pedals of the classic rigs that are nothing but their circuit, like ClassicPedalTests.cpp.

#include "CircuitTesting.h"

#include "DemaisCircuit.h"

namespace
{
using barulheira::DemaisCircuit;

//==============================================================================
const Subject demais { "demais",
                       { { "output", 80.0f }, { "distortion", 50.0f } },
                       { { "output", 100.0f }, { "distortion", 100.0f } },
                       { { 440.0, -88.0 }, { 1318.5, -72.0 }, { 2637.0, -61.0 } }, 9.0 };

void demaisChecks (double rate)
{
    checksFor (demais, rate);
    const Listener ears { demais, rate };
    const auto gain = [&] (float knob, double hz) { return ears.level ({ { "distortion", knob }, { "output", 100.0f } }, hz, -90.0) + 90.0; };

    // 1 MOhm against 4.7k and up to 500k: 9.5 to 46.6 dB, less what the 10 k and the pot behind them take.
    ears.between (gain (0.0f, 1000.0), 6.5, 8.5, "gain with Distortion at 0");
    ears.between (gain (100.0f, 3000.0), 38.0, 45.0, "gain with Distortion at 10");
    // Fully up, the 47 nF in the leg let the full gain begin at 720 Hz.
    ears.between (gain (100.0f, 720.0) - gain (100.0f, 82.0), 15.0, 20.0, "mids over lows at 10");
    ears.between (gain (0.0f, 720.0) - gain (0.0f, 82.0), 0.0, 2.0, "mids over lows at 0");
    ears.between (ears.range ("output", 1000.0), 60.0, 300.0, "Output closes, range");
}

void demaisCircuit (double)
{
    circuitAgainstSpice<DemaisCircuit> ("demais", { { "guitar", { 0.8, 0.5 }, -62.0 }, { "full", { 1.0, 1.0 }, -59.0 }, { "boost", { 1.0, 0.0 }, -64.0 },
                                                    { "quiet", { 0.6, 0.8 }, -70.0 }, { "bass", { 0.7, 0.4 }, -62.0 } });
}
}

std::vector<TestGroup> rigPedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { // Each one also goes into rig_pedals in CMakeLists.txt.
             { "Demais", rates, demaisChecks }, { "Demais circuit", {}, demaisCircuit }, { "Demais cost", {}, [] (double) { cost (demais); } },
             // next
    };
}
