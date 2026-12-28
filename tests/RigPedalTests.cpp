// Measures the pedals of the classic rigs that are nothing but their circuit, like ClassicPedalTests.cpp.

#include "CircuitTesting.h"

#include "CouteiroCircuit.h"
#include "DemaisCircuit.h"
#include "EmpurraoCircuit.h"
#include "PeluciaCircuit.h"

namespace
{
using barulheira::CouteiroCircuit;
using barulheira::DemaisCircuit;
using barulheira::EmpurraoCircuit;
using barulheira::PeluciaCircuit;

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

//==============================================================================
const Subject pelucia { "pelucia",
                        { { "volume", 60.0f }, { "tone", 50.0f }, { "sustain", 60.0f } },
                        { { "volume", 100.0f }, { "tone", 100.0f }, { "sustain", 100.0f } },
                        { { 440.0, -78.0 }, { 1318.5, -77.0 }, { 2637.0, -82.0 } }, 14.0 };

void peluciaChecks (double rate)
{
    checksFor (pelucia, rate);
    const Listener ears { pelucia, rate };
    const auto gain = [&] (Settings knobs, double hz) { return ears.level (knobs, hz, -100.0) + 100.0; };
    const Settings lows { { "volume", 100.0f }, { "tone", 0.0f }, { "sustain", 50.0f } }, highs { { "volume", 100.0f }, { "tone", 100.0f }, { "sustain", 50.0f } };

    // The tone control: a low-pass from 240 Hz on one side, a high-pass from 1.3 kHz on the other.
    ears.between (gain (lows, 100.0) - gain (highs, 100.0), 14.0, 26.0, "lows with Tone down over Tone up");
    ears.between (gain (highs, 1000.0) - gain (lows, 1000.0), 4.0, 14.0, "1 kHz with Tone up over Tone down");
    // The filter before the clipping: its hump sits at 1 kHz, beyond it falls by 12 dB per octave, and the 330 pF take another 6.
    ears.between (gain (highs, 1000.0) - gain (highs, 4000.0), 24.0, 31.0, "1 kHz over 4 kHz with Tone up");
    ears.between (ears.range ("sustain", 1000.0), 20.0, 60.0, "Sustain, range");
    ears.between (ears.range ("volume", 1000.0), 60.0, 300.0, "Volume closes, range");
}

void peluciaCircuit (double)
{
    circuitAgainstSpice<PeluciaCircuit> ("pelucia", { { "guitar", { 0.6, 0.5, 0.6 }, -57.0 }, { "full", { 1.0, 1.0, 1.0 }, -46.0 }, { "clean", { 0.8, 0.0, 0.1 }, -60.0 },
                                                      { "quiet", { 0.7, 0.7, 0.8 }, -57.0 }, { "bass", { 0.7, 0.3, 0.5 }, -61.0 } });
}

//==============================================================================
const Subject couteiro { "couteiro",
                         { { "boost", 60.0f } },
                         { { "boost", 100.0f } },
                         { { 440.0, -120.0 }, { 1318.5, -105.0 }, { 2637.0, -95.0 } }, 8.0, 1, -70.0 };

void couteiroChecks (double rate)
{
    checksFor (couteiro, rate);
    const Listener ears { couteiro, rate };
    const auto gain = [&] (float source, double hz) { return ears.level ({ { "boost", 100.0f }, { "source", source } }, hz, -90.0) + 90.0; };

    // The small capacitor in front: 6 dB less for every octave down. Then the load of the guitar takes from the top.
    ears.between (gain (3.0f, 2500.0) - gain (3.0f, 160.0), 18.0, 25.0, "highs over lows behind another pedal");
    ears.between (gain (3.0f, 8000.0), 33.0, 40.0, "gain at 8 kHz behind another pedal");
    ears.between (gain (3.0f, 6000.0) - gain (0.0f, 6000.0), 8.0, 25.0, "what a guitar loses at 6 kHz");
    ears.between (gain (0.0f, 1000.0) - gain (2.0f, 1000.0), 15.0, 26.0, "the volume of the guitar at 6");
    ears.between (ears.range ("boost", 1000.0), 60.0, 300.0, "Boost closes, range");
}

void couteiroCircuit (double)
{
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<CouteiroCircuit> ("couteiro", { { "guitar", { 1.0, G::guitar }, -74.0 }, { "hard", { 1.0, G::guitar }, -77.0 }, { "half", { 0.5, G::guitar }, -73.0 },
                                                        { "clean", { 1.0, G::volume6 }, -75.0 }, { "quiet", { 0.9, G::guitar }, -71.0 }, { "pedal", { 0.8, G::pedal }, -76.0 } });
}

//==============================================================================
const Subject empurrao { "empurrao",
                         { { "volume", 40.0f }, { "treble", 50.0f }, { "bass", 50.0f } },
                         { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f } },
                         { { 440.0, -72.0 }, { 1318.5, -68.0 }, { 2637.0, -54.0 } }, 12.0, 1, -43.0 };

void empurraoChecks (double rate)
{
    checksFor (empurrao, rate);
    const Listener ears { empurrao, rate };
    const auto gain = [&] (float volume, float treble, float bass, double hz)
    { return ears.level ({ { "volume", volume }, { "treble", treble }, { "bass", bass }, { "source", 3.0f } }, hz, -90.0) + 90.0; };

    ears.between (gain (0.0f, 50.0f, 50.0f, 1000.0), 10.0, 20.0, "gain with Volume at 0");
    ears.between (gain (100.0f, 50.0f, 50.0f, 1000.0), 38.0, 60.0, "gain with Volume at 10");
    ears.between (gain (0.0f, 50.0f, 100.0f, 50.0) - gain (0.0f, 50.0f, 0.0f, 50.0), 20.0, 45.0, "travel of Bass at 50 Hz");
    ears.between (gain (0.0f, 100.0f, 50.0f, 8000.0) - gain (0.0f, 0.0f, 50.0f, 8000.0), 30.0, 55.0, "travel of Treble at 8 kHz");
}

void empurraoCircuit (double)
{
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<EmpurraoCircuit> ("empurrao", { { "clean", { 0.0, 0.5, 0.5, G::guitar }, -61.0 }, { "boost", { 0.65, 0.2, 0.5, G::guitar }, -62.0 }, { "fuzz", { 1.0, 0.7, 0.7, G::guitar }, -58.0 },
                                                        { "full", { 1.0, 1.0, 1.0, G::guitar }, -56.0 }, { "cut", { 0.8, 0.0, 0.0, G::guitar }, -60.0 }, { "pedal", { 0.9, 0.4, 0.3, G::pedal }, -79.0 } });
}
}

std::vector<TestGroup> rigPedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { // Each one also goes into rig_pedals in CMakeLists.txt.
             { "Demais", rates, demaisChecks }, { "Demais circuit", {}, demaisCircuit }, { "Demais cost", {}, [] (double) { cost (demais); } },
             { "Pelucia", rates, peluciaChecks }, { "Pelucia circuit", {}, peluciaCircuit }, { "Pelucia cost", {}, [] (double) { cost (pelucia); } },
             { "Couteiro", rates, couteiroChecks }, { "Couteiro circuit", {}, couteiroCircuit }, { "Couteiro cost", {}, [] (double) { cost (couteiro); } },
             { "Empurrao", rates, empurraoChecks }, { "Empurrao circuit", {}, empurraoCircuit }, { "Empurrao cost", {}, [] (double) { cost (empurrao); } },
             // next
    };
}
