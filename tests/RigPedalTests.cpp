// Measures the pedals of the classic rigs that are nothing but their circuit, like ClassicPedalTests.cpp.

#include "CircuitTesting.h"

#include "CouteiroCircuit.h"
#include "DadoCircuit.h"
#include "DemaisCircuit.h"
#include "EmpurraoCircuit.h"
#include "FabricaCircuit.h"
#include "MofoCircuit.h"
#include "QuebraCircuit.h"
#include "FagulhaCircuit.h"
#include "PedrinhaCircuit.h"
#include "TrituradorCircuit.h"
#include "ChefiaCircuit.h"

namespace
{
using barulheira::CouteiroCircuit;
using barulheira::DadoCircuit;
using barulheira::DemaisCircuit;
using barulheira::EmpurraoCircuit;
using barulheira::FabricaCircuit;
using barulheira::MofoCircuit;
using barulheira::QuebraCircuit;
using barulheira::FagulhaCircuit;
using barulheira::PedrinhaCircuit;
using barulheira::TrituradorCircuit;
using barulheira::ChefiaCircuit;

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
const Subject mofo { "mofo",
                        { { "volume", 60.0f }, { "tone", 50.0f }, { "sustain", 60.0f } },
                        { { "volume", 100.0f }, { "tone", 100.0f }, { "sustain", 100.0f } },
                        { { 440.0, -78.0 }, { 1318.5, -77.0 }, { 2637.0, -82.0 } }, 14.0 };

void mofoChecks (double rate)
{
    checksFor (mofo, rate);
    const Listener ears { mofo, rate };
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

void mofoCircuit (double)
{
    circuitAgainstSpice<MofoCircuit> ("mofo", { { "guitar", { 0.6, 0.5, 0.6 }, -57.0 }, { "full", { 1.0, 1.0, 1.0 }, -46.0 }, { "clean", { 0.8, 0.0, 0.1 }, -60.0 },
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

//==============================================================================
const Subject dado { "dado",
                     { { "level", 80.0f }, { "gain", 50.0f } },
                     { { "level", 100.0f }, { "gain", 100.0f } },
                     { { 440.0, -85.0 }, { 1318.5, -70.0 }, { 2637.0, -60.0 } }, 9.0 };

void dadoChecks (double rate)
{
    checksFor (dado, rate);
    const Listener ears { dado, rate };
    const auto gain = [&] (float knob, double hz) { return ears.level ({ { "gain", knob }, { "level", 100.0f } }, hz, -90.0) + 90.0; };

    // 1 MOhm against 4.7k and up to 500k, as in Demais. The larger pot behind the 10k takes less.
    ears.between (gain (0.0f, 1000.0), 7.5, 9.5, "gain with Gain at 0");
    ears.between (gain (100.0f, 3000.0), 39.0, 46.0, "gain with Gain at 10");
    ears.between (gain (100.0f, 720.0) - gain (100.0f, 82.0), 15.0, 20.0, "mids over lows at 10");
    ears.between (ears.range ("level", 1000.0), 60.0, 300.0, "Level closes, range");

    // Its diodes are of silicon, those of Demais of germanium.
    const auto loud = ears.level ({ { "level", 100.0f }, { "gain", 100.0f } }, 440.0, -12.0);
    const auto softer = Listener { demais, rate }.level ({ { "output", 100.0f }, { "distortion", 100.0f } }, 440.0, -12.0);
    ears.between (loud - softer, 4.0, 9.0, "louder than Demais when both clip");
}

void dadoCircuit (double)
{
    circuitAgainstSpice<DadoCircuit> ("dado", { { "guitar", { 0.8, 0.5 }, -62.0 }, { "full", { 1.0, 1.0 }, -57.0 }, { "boost", { 1.0, 0.0 }, -68.0 },
                                                { "quiet", { 0.6, 0.8 }, -80.0 }, { "bass", { 0.7, 0.4 }, -60.0 } });
}

//==============================================================================
const Subject quebra { "quebra",
                       { { "gain", 50.0f }, { "tone", 50.0f }, { "volume", 70.0f } },
                       { { "gain", 100.0f }, { "tone", 100.0f }, { "volume", 100.0f }, { "version", 1.0f } },
                       { { 440.0, -110.0 }, { 1318.5, -78.0 }, { 2637.0, -52.0 } }, 9.0 };      // the last one drives the op amp hard against its supply

void quebraChecks (double rate)
{
    checksFor (quebra, rate);
    const Listener ears { quebra, rate };
    const auto gain = [&] (float knob, float version, double hz) { return ears.level ({ { "gain", knob }, { "tone", 100.0f }, { "volume", 100.0f }, { "version", version } }, hz, -90.0) + 90.0; };

    // Gain adds up to 100k to the feedback of the first amplifier and takes as much from the input of the second.
    ears.between (gain (100.0f, 0.0f, 1000.0) - gain (0.0f, 0.0f, 1000.0), 28.0, 38.0, "travel of Gain");
    // At 0 the first amplifier only follows, so what is in its leg does not count.
    ears.between (gain (0.0f, 1.0f, 1000.0) - gain (0.0f, 0.0f, 1000.0), -0.5, 0.5, "the versions with Gain at 0");
    ears.between (gain (100.0f, 1.0f, 3000.0) - gain (100.0f, 0.0f, 3000.0), 4.0, 16.0, "gain of the second version over the first");
    ears.between (ears.range ("tone", 4000.0), 8.0, 24.0, "Tone at 4 kHz, range");
    ears.between (ears.range ("volume", 1000.0), 60.0, 300.0, "Volume closes, range");
}

void quebraCircuit (double)
{
    using Q = QuebraCircuit;
    circuitAgainstSpice<QuebraCircuit> ("quebra", { { "guitar", { 0.6, 0.5, 0.7, Q::first }, -53.0 }, { "full", { 1.0, 1.0, 1.0, Q::first }, -54.0 }, { "clean", { 0.0, 0.3, 1.0, Q::first }, -50.0 },
                                                    { "quiet", { 0.8, 0.8, 0.6, Q::second }, -54.0 }, { "second", { 0.9, 0.6, 0.8, Q::second }, -53.0 } });
}

//==============================================================================
const Subject fabrica { "fabrica",
                        { { "volume", 30.0f }, { "gate", 80.0f }, { "comp", 20.0f }, { "drive", 100.0f }, { "stab", 100.0f } },
                        { { "volume", 100.0f }, { "gate", 75.0f }, { "comp", 0.0f }, { "drive", 100.0f }, { "stab", 100.0f } },
                        { { 440.0, -60.0 }, { 1318.5, -58.0 }, { 2637.0, -55.0 } }, 20.0, 1, -48.0, 5.0,     // its output capacitor takes seconds to settle
                        -100.0 };     // the most gain of all pedals, also for what the solver leaves over

/** How often a second and how loud the pedal swings on its own after a note, with the other knobs as the maker sets them for a radio. */
std::pair<double, double> squeal (double rate, float stab)
{
    const auto second = (int) rate;
    Buffer audio (1, 2 * second);
    audio.clear();
    audio.copyFrom (0, 0, sine (rate, 1, 0.2, 196.0, -30.0), 0, 0, second / 5);
    Rig ("fabrica", rate, 1, 256, { { "volume", 30.0f }, { "gate", 0.0f }, { "comp", 30.0f }, { "drive", 50.0f }, { "stab", stab } }).run (audio);

    const auto* y = audio.getReadPointer (0);
    auto count = 0;
    for (int i = second; i < 2 * second; ++i)
        count += y[i - 1] < 0.0f && y[i] >= 0.0f;
    return { count, toDb (audio.getRMSLevel (0, second, second)) };
}

void fabricaChecks (double rate)
{
    checksFor (fabrica, rate);
    const Listener ears { fabrica, rate };
    ears.between (ears.range ("volume", 1000.0), 60.0, 300.0, "Volume closes, range");

    // Stab fully up: quiet. Less of it: a tone that falls. The numbers are those of SPICE.
    const auto quiet = squeal (rate, 100.0f), high = squeal (rate, 85.0f), low = squeal (rate, 60.0f);
    std::cout << "fabrica squeals at " << high.first << " and " << low.first << " Hz, silent " << quiet.second << " dB" << std::endl;
    check (quiet.second < -50.0, "fabrica does not squeal with Stab fully up: " + juce::String (quiet.second, 1) + " dB at " + juce::String (rate));
    check (high.second > -30.0 && std::abs (high.first - 932.0) < 20.0, "fabrica squeals with Stab at 3:30: " + juce::String (high.first) + " Hz at " + juce::String (rate));
    check (low.second > -30.0 && std::abs (low.first - 472.0) < 15.0, "fabrica squeals lower with Stab at 1:00: " + juce::String (low.first) + " Hz at " + juce::String (rate));
}

void fabricaCircuit (double)
{
    using G = barulheira::dsp::circuit::GuitarSource;
    circuitAgainstSpice<FabricaCircuit> ("fabrica", { { "compression", { 0.3, 0.8, 0.2, 1.0, 1.0, G::guitar }, -43.0 }, { "smooth", { 0.3, 0.0, 0.8, 1.0, 1.0, G::guitar }, -46.0 },
                                                      { "octave", { 0.3, 0.75, 0.0, 0.0, 1.0, G::guitar }, -34.0 } });
}

//==============================================================================
const Subject chefia { "chefia",
                       { { "gain", 50.0f }, { "bass", 50.0f }, { "middle", 50.0f }, { "treble", 50.0f }, { "level", 60.0f } },
                       { { "gain", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "level", 100.0f } },
                       { { 440.0, -60.0 }, { 1318.5, -60.0 }, { 2637.0, -50.0 } }, 9.0 };

void chefiaChecks (double rate)
{
    checksFor (chefia, rate);
    const Listener ears { chefia, rate };
    const auto gain = [&] (float knob, double hz) { return ears.level ({ { "gain", knob }, { "bass", 50.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "level", 100.0f } }, hz, -110.0) + 110.0; };

    ears.between (gain (100.0f, 1000.0) - gain (0.0f, 1000.0), 40.0, 60.0, "travel of Gain");
    ears.between (ears.range ("bass", 80.0), 6.0, 30.0, "Bass at 80 Hz, range");
    ears.between (ears.range ("middle", 700.0), 6.0, 30.0, "Middle at 700 Hz, range");
    ears.between (ears.range ("treble", 4000.0), 6.0, 30.0, "Treble at 4 kHz, range");
    ears.between (ears.range ("level", 1000.0), 60.0, 300.0, "Level closes, range");
}

void chefiaCircuit (double)
{
    circuitAgainstSpice<ChefiaCircuit> ("chefia", { { "guitar", { 0.5, 0.5, 0.5, 0.5, 0.6 }, -45.0 }, { "blues", { 0.7, 0.7, 1.0, 0.85, 0.6 }, -46.0 }, { "full", { 1.0, 1.0, 1.0, 1.0, 1.0 }, -45.0 },
                                                    { "clean", { 0.0, 0.3, 0.2, 0.8, 1.0 }, -85.0 }, { "quiet", { 0.6, 0.0, 0.0, 0.0, 0.8 }, -78.0 } });
}

//==============================================================================
const Subject triturador { "triturador",
                           { { "gain", 50.0f }, { "bass", 50.0f }, { "contour", 50.0f }, { "treble", 50.0f }, { "volume", 50.0f } },
                           { { "gain", 100.0f }, { "bass", 100.0f }, { "contour", 0.0f }, { "treble", 100.0f }, { "volume", 100.0f } },
                           { { 440.0, -60.0 }, { 1318.5, -60.0 }, { 2637.0, -50.0 } }, 9.0 };

void trituradorChecks (double rate)
{
    checksFor (triturador, rate);
    const Listener ears { triturador, rate };
    const auto level = [&] (float contour, double hz) { return ears.level ({ { "gain", 0.0f }, { "bass", 50.0f }, { "contour", contour }, { "treble", 50.0f }, { "volume", 100.0f } }, hz, -110.0); };

    // Contour takes the middle out, and leaves lows and highs.
    ears.between (level (0.0f, 600.0) - level (100.0f, 600.0), 12.0, 40.0, "what Contour takes from 600 Hz");
    ears.between (ears.range ("bass", 80.0), 6.0, 30.0, "Bass at 80 Hz, range");
    ears.between (ears.range ("treble", 4000.0), 8.0, 40.0, "Treble at 4 kHz, range");
    ears.between (ears.range ("volume", 1000.0), 60.0, 300.0, "Volume closes, range");
}

void trituradorCircuit (double)
{
    circuitAgainstSpice<TrituradorCircuit> ("triturador", { { "guitar", { 0.5, 0.5, 0.5, 0.5, 0.5 }, -51.0 }, { "iron", { 0.9, 0.8, 0.0, 0.8, 0.6 }, -55.0 }, { "full", { 1.0, 1.0, 1.0, 1.0, 1.0 }, -48.0 },
                                                            { "clean", { 0.0, 0.3, 0.2, 0.8, 1.0 }, -82.0 }, { "quiet", { 0.6, 0.0, 1.0, 0.0, 0.8 }, -76.0 } });
}

//==============================================================================
// The speed stays the same, because two sweeps that began at different times never meet again.
const Subject pedrinha { "pedrinha", { { "rate", 45.0f } }, { { "rate", 45.0f }, { "color", 1.0f } }, {}, 9.0 };

void pedrinhaChecks (double rate)
{
    checksFor (pedrinha, rate);
    const Listener ears { pedrinha, rate };

    // Far above the notches the four stages turn the signal once around, so both halves add up.
    ears.between (ears.level ({}, 12000.0) + 50.0, -0.5, 1.5, "the sum of clean and turned");
}

void pedrinhaCircuit (double)
{
    using C = PedrinhaCircuit;
    circuitAgainstSpice<C> ("pedrinha", { { "slow", { 0.3, false }, -36.0 }, { "middle", { 0.6, false }, -43.0 }, { "fast", { 0.9, false }, -28.0 }, { "loud", { 0.8, false }, -34.0 },
                                          { "color", { 0.7, true }, -33.0 }, { "quiet", { 0.8, true }, -38.0 } }, 1);

    // How far and how fast the oscillator moves, against the full circuit in ngspice. Current for each stage in uA, seconds of one sweep.
    struct Sweep { double knob; bool color; double low, high, seconds; };
    for (const auto& s : { Sweep { 0.0, false, 15.9, 140.9, 13.03 }, Sweep { 0.6, false, 15.6, 141.1, 1.411 }, Sweep { 1.0, false, 14.3, 143.5, 0.0936 }, Sweep { 0.6, true, 9.95, 206.9, 2.040 }, Sweep { 1.0, true, 8.85, 206.5, 0.1332 } })
    {
        C circuit;
        circuit.prepare (48000.0, { s.knob, s.color });
        auto low = 1.0, high = 0.0, before = 0.0, first = 0.0, last = 0.0;
        auto turns = 0;

        for (int i = 0; i < (int) (2.6 * s.seconds * 48000.0); ++i)
        {
            circuit.process (barulheira::dsp::circuit::Pair (0.0));
            const auto now = circuit.getAmperes();
            low = juce::jmin (low, now);
            high = juce::jmax (high, now);

            if (before < 50.0e-6 && now >= 50.0e-6)
                (turns++ == 0 ? first : last) = i / 48000.0;
            before = now;
        }

        const auto seconds = (last - first) / (turns - 1);
        const auto name = "pedrinha: Rate at " + juce::String (s.knob, 1) + (s.color ? " with Color, " : ", ");
        std::cout << name << low * 1.0e6 << " to " << high * 1.0e6 << " uA, " << seconds << " s" << std::endl;
        checkNear (low * 1.0e6, s.low, 0.03 * s.low, name + "lowest current");
        checkNear (high * 1.0e6, s.high, 0.03 * s.high, name + "highest current");
        checkNear (seconds, s.seconds, 0.03 * s.seconds, name + "seconds of a sweep");
    }

    // The current stands still, so everything between the harmonics is folded back.
    for (const auto color : { false, true })
    {
        C circuit;
        circuit.hold (40.0e-6);
        circuit.prepare (192000.0, { 0.5, color });
        const auto levels = harmonicsOf (circuit, 451, 0.25, 1);
        std::cout << "aliasing of pedrinha: " << levels.back() - levels.front() << " dB" << std::endl;
        check (levels.back() - levels.front() < -75.0, "pedrinha: aliasing");
    }
}

//==============================================================================
const Subject fagulha { "fagulha",
                        { { "drive", 40.0f }, { "level", 50.0f } },
                        { { "drive", 100.0f }, { "level", 100.0f } },
                        { { 440.0, -110.0 }, { 1318.5, -80.0 }, { 2637.0, -63.0 } }, 9.0 };

void fagulhaChecks (double rate)
{
    checksFor (fagulha, rate);
    const Listener ears { fagulha, rate };

    // 33k to 1033k against 4.7k, less what the 47 nF in the leg hold back at 1 kHz.
    ears.between (ears.range ("drive", 1000.0), 24.0, 30.0, "Drive adds");
    // Lows leave twice: below 720 Hz in the leg, and below 340 Hz in front of it. Highs leave once, above 880 Hz.
    const auto hump = [&] (double hz) { return ears.level ({ { "drive", 20.0f } }, hz); };
    ears.between (hump (720.0) - hump (82.0), 22.0, 30.0, "mids over lows");
    ears.between (hump (720.0) - hump (5000.0), 6.0, 16.0, "mids over highs");
    ears.between (ears.range ("level", 1000.0), 60.0, 300.0, "Level closes, range");
}

void fagulhaCircuit (double)
{
    circuitAgainstSpice<FagulhaCircuit> ("fagulha", { { "guitar", { 0.5, 0.5 }, -60.0 }, { "full", { 1.0, 0.8 }, -58.0 }, { "boost", { 0.0, 1.0 }, -65.0 },
                                                      { "quiet", { 0.8, 0.5 }, -65.0 }, { "bass", { 0.6, 0.6 }, -60.0 } });
}
}

std::vector<TestGroup> rigPedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { // Each one also goes into rig_pedals in CMakeLists.txt.
             { "Demais", rates, demaisChecks }, { "Demais circuit", {}, demaisCircuit }, { "Demais cost", {}, [] (double) { cost (demais); } },
             { "Mofo", rates, mofoChecks }, { "Mofo circuit", {}, mofoCircuit }, { "Mofo cost", {}, [] (double) { cost (mofo); } },
             { "Couteiro", rates, couteiroChecks }, { "Couteiro circuit", {}, couteiroCircuit }, { "Couteiro cost", {}, [] (double) { cost (couteiro); } },
             { "Empurrao", rates, empurraoChecks }, { "Empurrao circuit", {}, empurraoCircuit }, { "Empurrao cost", {}, [] (double) { cost (empurrao); } },
             { "Dado", rates, dadoChecks }, { "Dado circuit", {}, dadoCircuit }, { "Dado cost", {}, [] (double) { cost (dado); } },
             { "Quebra", rates, quebraChecks }, { "Quebra circuit", {}, quebraCircuit }, { "Quebra cost", {}, [] (double) { cost (quebra); } },
             { "Fabrica", rates, fabricaChecks }, { "Fabrica circuit", {}, fabricaCircuit }, { "Fabrica cost", {}, [] (double) { cost (fabrica); } },
             { "Chefia", rates, chefiaChecks }, { "Chefia circuit", {}, chefiaCircuit }, { "Chefia cost", {}, [] (double) { cost (chefia); } },
             { "Triturador", rates, trituradorChecks }, { "Triturador circuit", {}, trituradorCircuit }, { "Triturador cost", {}, [] (double) { cost (triturador); } },
             { "Pedrinha", rates, pedrinhaChecks }, { "Pedrinha circuit", {}, pedrinhaCircuit }, { "Pedrinha cost", {}, [] (double) { cost (pedrinha); } },
             { "Fagulha", rates, fagulhaChecks }, { "Fagulha circuit", {}, fagulhaCircuit }, { "Fagulha cost", {}, [] (double) { cost (fagulha); } },
             // next
    };
}
