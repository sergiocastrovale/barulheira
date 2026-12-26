// Measures the pedals that are nothing but their circuit: Abismo, Bisturi, Crista, Dezena, Fado, Ferrugem, Bruto and Quimera.

#include "CircuitTesting.h"

#include <complex>

#include "AbismoCircuit.h"
#include "BisturiCircuit.h"
#include "BrutoCircuit.h"
#include "CristaCircuit.h"
#include "DezenaCircuit.h"
#include "FadoCircuit.h"
#include "FerrugemCircuit.h"
#include "QuimeraCircuit.h"

namespace
{
using barulheira::AbismoCircuit;
using barulheira::BisturiCircuit;
using barulheira::BrutoCircuit;
using barulheira::CristaCircuit;
using barulheira::DezenaCircuit;
using barulheira::FadoCircuit;
using barulheira::FerrugemCircuit;
using barulheira::QuimeraCircuit;

//==============================================================================
const Subject abismo { "abismo",
                       { { "oct2", 50.0f }, { "direct", 60.0f }, { "oct1", 70.0f } },
                       { { "oct2", 100.0f }, { "direct", 100.0f }, { "oct1", 100.0f } },
                       { { 110.0, -88.0 }, { 440.0, -84.0 }, { 880.0, -72.0 } }, 9.0, 4 };

const Subject crista { "crista",
                       { { "level", 50.0f }, { "tone", 50.0f }, { "gain", 60.0f }, { "clipping", 0.0f } },
                       { { "level", 100.0f }, { "tone", 100.0f }, { "gain", 100.0f }, { "clipping", 1.0f } },
                       { { 440.0, -80.0 }, { 1318.5, -66.0 }, { 2637.0, -60.0 } }, 8.0 };

const Subject fado { "fado",
                     { { "level", 50.0f }, { "tone", 50.0f }, { "gain", 60.0f } },
                     { { "level", 100.0f }, { "tone", 100.0f }, { "gain", 100.0f } },
                     { { 440.0, -68.0 }, { 1318.5, -54.0 }, { 2637.0, -48.0 } }, 25.0 };

const Subject quimera { "quimera",
                        { { "gain", 60.0f }, { "treble", 50.0f }, { "output", 50.0f } },
                        { { "gain", 100.0f }, { "treble", 100.0f }, { "output", 100.0f } },
                        { { 440.0, -110.0 }, { 1318.5, -78.0 }, { 2637.0, -65.0 } }, 13.0 };

const Subject ferrugem { "ferrugem",
                         { { "distortion", 60.0f }, { "filter", 40.0f }, { "volume", 50.0f } },
                         { { "distortion", 100.0f }, { "filter", 0.0f }, { "volume", 100.0f } },
                         { { 440.0, -86.0 }, { 1318.5, -70.0 }, { 2637.0, -64.0 } }, 9.0 };

const Subject bruto { "bruto",
                      { { "volume", 50.0f }, { "bass", 50.0f }, { "treble", 50.0f }, { "presence", 50.0f }, { "tight", 40.0f }, { "gain", 60.0f }, { "trim", 50.0f } },
                      { { "volume", 100.0f }, { "bass", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "tight", 0.0f }, { "gain", 100.0f }, { "trim", 100.0f } },
                      { { 440.0, -64.0 }, { 1318.5, -46.0 }, { 2637.0, -50.0 } }, 16.0 };

const std::array<std::pair<const char*, double>, 10> dezenaBands { { { "hz31", 31.25 }, { "hz62", 62.5 }, { "hz125", 125.0 }, { "hz250", 250.0 }, { "hz500", 500.0 },
                                                                     { "hz1000", 1000.0 }, { "hz2000", 2000.0 }, { "hz4000", 4000.0 }, { "hz8000", 8000.0 }, { "hz16000", 16000.0 } } };

const Subject dezena { "dezena",
                       { { "hz62", 4.0f }, { "hz250", -5.0f }, { "hz500", -3.0f }, { "hz2000", 6.0f }, { "hz8000", 3.0f }, { "volume", -2.0f }, { "gain", 2.0f } },
                       { { "hz31", 12.0f }, { "hz62", 12.0f }, { "hz125", 12.0f }, { "hz250", 12.0f }, { "hz500", 12.0f }, { "hz1000", 12.0f }, { "hz2000", 12.0f }, { "hz4000", 12.0f },
                         { "hz8000", 12.0f }, { "hz16000", 12.0f }, { "volume", 12.0f }, { "gain", 12.0f } },
                       { { 440.0, -70.0 }, { 1318.5, -55.0 }, { 2637.0, -45.0 } }, 8.0 };

const Subject bisturi { "bisturi",
                        { { "bass_frequency", 40.0f }, { "bass_width", 80.0f }, { "bass_boost", 30.0f }, { "mid_boost", 62.0f }, { "treble_frequency", 80.0f }, { "treble_boost", 70.0f } },
                        { { "level", 100.0f }, { "bass_frequency", 42.7f }, { "bass_width", 100.0f }, { "bass_boost", 100.0f }, { "mid_width", 100.0f }, { "mid_boost", 100.0f },
                          { "treble_frequency", 67.3f }, { "treble_width", 100.0f }, { "treble_boost", 100.0f } },
                        { { 440.0, -66.0 }, { 1318.5, -55.0 }, { 2637.0, -39.0 } }, 9.0 };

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

    // The op amp may be far beyond what the diodes let through at the moment when they are switched in.
    for (const auto block : { 64, 512 })
    {
        Rig rig ("crista", rate, 2, block, crista.typical);
        auto audio = chords();
        juce::Random random (5);
        auto loudest = 0.0f;
        for (int from = 0, step = juce::roundToInt (0.05 * rate); from + step < audio.getNumSamples(); from += step)
        {
            rig.apply ({ { "clipping", (float) random.nextInt (3) } });
            rig.run (audio, from, from + step);
            loudest = juce::jmax (loudest, audio.getMagnitude (from, step));
        }
        check (loudest < 4.0f, "switching the clipping never gets loud: " + juce::String (toDb (loudest), 1) + " dB with blocks of " + juce::String (block));
    }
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

void abismoChecks (double rate)
{
    checksFor (abismo, rate);
    const Listener ears { abismo, rate };
    const Settings nothing { { "oct2", 0.0f }, { "direct", 0.0f }, { "oct1", 0.0f } };
    ears.between (ears.level (nothing, 440.0), -300.0, -100.0, "All knobs at zero");

    // The table in the service notes: 600 Hz, one knob at maximum, levels in dBm, where 0 is 0.775 V. We play peaks, 1.0 is 1 V.
    for (const auto& [knob, parts, input, expected, tolerance] : std::vector<std::tuple<const char*, int, double, double, double>> {
             { "direct", 1, -20.0, -18.0, 1.0 }, { "oct1", 2, -20.0, -21.0, 1.0 }, { "oct2", 4, -20.0, -24.5, 1.0 },
             { "direct", 1, -50.0, -48.0, 1.0 }, { "oct1", 2, -50.0, -54.5, 1.0 }, { "oct2", 4, -50.0, -61.0, 3.0 } })
    {
        if (rate > 100000.0)
            break;                                      // spectrum() would play 633 Hz

        const auto dbm = spectrum ("abismo", rate, 600.0, input + 0.79, with (nothing, { { knob, 100.0f } }), parts).harmonicsDb - 0.79;
        checkNear (dbm, expected, tolerance, "level in the service notes, " + juce::String (knob) + " from " + juce::String (input) + " dBm at " + juce::String (rate));
    }

    // Their lowest input: 60 dB below 0.775 V, at 250 Hz.
    check (spectrum ("abismo", rate, 250.0, -59.2, with (nothing, { { "oct1", 100.0f } }), 2).harmonicDb[0] > -70.0, "still finds the octave at -60 dBm at " + juce::String (rate));

    // From the low B of a bass to the high E of a guitar. Every note has to come out one and two octaves lower, and nothing else.
    for (const auto hz : { 30.87, 41.2, 82.41, 110.0, 196.0, 329.63, 659.26, 987.77, 1318.5 })
    {
        for (const auto parts : { 2, 4 })
        {
            if (hz / parts < 5.0 * rate / 32768.0)
                continue;                               // too low to be told from its neighbours at this rate

            const auto measured = spectrum ("abismo", rate, hz, -14.0, with (nothing, { { parts == 2 ? "oct1" : "oct2", 100.0f } }), parts);
            const auto where = juce::String (hz) + " Hz, " + juce::String (parts == 2 ? "one octave" : "two octaves") + " down at " + juce::String (rate);
            std::cout << where << ": " << juce::String (measured.harmonicDb[0], 1) << " dB, next " << juce::String (measured.harmonicDb[1], 1) << " and " << juce::String (measured.harmonicDb[2], 1) << ", rest " << juce::String (measured.restDb, 1) << std::endl;
            check (measured.restDb < -40.0, "steady octave from " + where);
            check (measured.harmonicDb[0] > measured.harmonicDb[1] + 3.0, "the octave is louder than the note, " + where);
        }
    }
}

void ferrugemChecks (double rate)
{
    checksFor (ferrugem, rate);
    const Listener ears { ferrugem, rate };
    const Settings open { { "filter", 0.0f }, { "volume", 100.0f } };
    const auto gain = [&] (double hz) { return ears.level (with (open, { { "distortion", 100.0f } }), hz, -85.0) - ears.level (with (open, { { "distortion", 0.0f } }), hz, -85.0); };

    // Lows: the gain that the resistors ask for. Highs: whatever an LM308 has left, 420 kHz divided by the frequency.
    ears.between (gain (100.0), 46.0, 50.0, "Distortion adds at 100 Hz");
    ears.between (gain (400.0), 58.0, 62.0, "Distortion adds at 400 Hz");
    ears.between (gain (3000.0), 41.0, 45.0, "Distortion adds at 3 kHz");
    ears.between (ears.range ("filter", 5000.0) - ears.range ("filter", 100.0), -26.0, -16.0, "Filter darkens by");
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

void dezenaChecks (double rate)
{
    checksFor (dezena, rate);
    const Listener ears { dezena, rate };

    // At exactly this frequency. spectrum() moves it to one that fits, which is too far away for a low band.
    const auto level = [&] (const Settings& changes, double hz)
    {
        Rig rig ("dezena", rate, 1, 512, changes);
        auto audio = sine (rate, 1, 1.5, hz, -50.0);
        rig.run (audio);
        return analyse (audio, rate, hz, 0.4).levelDb + 50.0;
    };

    // The maker says +-1 dB from 20 Hz to 20 kHz with all sliders in the middle. The resistors at the output take 0.4 dB.
    for (const auto hz : { 30.0, 100.0, 440.0, 1000.0, 3000.0, 6000.0, 10000.0, 16000.0 })
        ears.between (level ({}, hz), -1.0, 0.6, "with all sliders in the middle at " + juce::String (hz) + " Hz");

    // Every slider does what its scale says at its own frequency. The coils are a few percent beside the printed numbers, as in the original.
    for (size_t k = 0; k < dezenaBands.size(); ++k)
    {
        const auto [id, printed] = dezenaBands[k];
        const auto hz = k + 1 < dezenaBands.size() ? DezenaCircuit::centreOf (k) : 15800.0;

        checkNear (hz, printed, 0.09 * printed, "resonance of " + juce::String (id));

        for (const auto db : { -12.0f, -6.0f, 3.0f, 12.0f })
        {
            const auto reached = level ({ { id, db } }, hz) - level ({}, hz);
            // The highest band is a shelf, and at full travel not quite there at 16 kHz.
            const auto tolerance = k + 1 == dezenaBands.size() && std::abs (db) > 10.0f ? 1.6 : 0.25;
            checkNear (reached, db, tolerance, juce::String (id) + " at " + juce::String (db) + " dB, at " + juce::String (rate));
        }
    }

    checkNear (level ({ { "gain", 9.0f } }, 440.0) - level ({}, 440.0), 9.0, 0.1, "Gain at " + juce::String (rate));
    checkNear (level ({ { "volume", -9.0f } }, 440.0) - level ({}, 440.0), -9.0, 0.1, "Volume at " + juce::String (rate));

    // The maker's largest level is 14 dBV, 7.09 V. The input can be 1 V here, so Gain takes it there.
    const auto harmonics = [&] (double peakDb) { const auto h = spectrum ("dezena", rate, 1000.0, peakDb, { { "gain", 12.0f }, { "volume", -12.0f } }).harmonicDb; return h[2] - h[0]; };
    ears.between (harmonics (4.8), -300.0, -90.0, "third harmonic just below the largest level");
    ears.between (harmonics (7.0), -60.0, -15.0, "third harmonic above the largest level");
}

void bisturiChecks (double rate)
{
    checksFor (bisturi, rate);

    // At exactly this frequency. Without any width a band needs seconds to swing in.
    const auto level = [&] (const Settings& changes, double hz, double db = -50.0)
    {
        Rig rig ("bisturi", rate, 1, 512, changes);
        auto audio = sine (rate, 1, 1.5, hz, db);
        rig.run (audio);
        return analyse (audio, rate, hz, 0.7).levelDb - db;
    };

    for (const auto hz : { 30.0, 100.0, 440.0, 1000.0, 3000.0, 10000.0, 16000.0 })
        checkNear (level ({}, hz), 0.0, 0.15, "bisturi as it comes at " + juce::String (hz) + " Hz, at " + juce::String (rate));

    // The maker says 26 dB with everything flat.
    checkNear (level ({ { "level", 100.0f } }, 1000.0), 26.0, 0.8, "all of Input level at " + juce::String (rate));

    const auto inRange = [] (double value, double low, double high, const juce::String& what) { check (value >= low && value <= high, what + ": " + juce::String (value, 3)); };

    struct Band { const char* name; std::vector<std::pair<float, double>> printed; double lowest, highest; };
    const std::array<Band, 3> bands { { { "bass",   { { 26.2f, 50.0 }, { 42.7f, 100.0 }, { 70.0f, 200.0 }, { 88.0f, 400.0 } }, 25.0, 500.0 },
                                        { "mid",    { { 17.9f, 200.0 }, { 36.8f, 400.0 }, { 62.5f, 800.0 }, { 70.0f, 1000.0 }, { 86.8f, 2000.0 } }, 150.0, 2500.0 },
                                        { "treble", { { 21.4f, 1000.0 }, { 40.9f, 2000.0 }, { 67.3f, 4000.0 }, { 82.7f, 8000.0 } }, 600.0, 10000.0 } } };

    for (size_t i = 0; i < bands.size(); ++i)
    {
        const auto& [name, printed, lowest, highest] = bands[i];
        const juce::String id (name);
        const auto turned = [&] (float frequency, float width, float boost) { return Settings { { id + "_frequency", frequency }, { id + "_width", width }, { id + "_boost", boost } }; };
        const auto where = id + " at " + juce::String (rate);

        // The numbers around the knobs. The parts of a real one are 5 to 10 % off as well.
        for (const auto& [knob, hz] : printed)
            checkNear (BisturiCircuit::hertz (i, 0.01 * knob), hz, 0.09 * hz, "frequency printed on " + where);
        inRange (BisturiCircuit::hertz (i, 0.0) / lowest, 0.95, 1.3, "lowest frequency of " + where);
        inRange (BisturiCircuit::hertz (i, 1.0) / highest, 0.95, 1.2, "highest frequency of " + where);

        for (const auto& [knob, db] : std::vector<std::pair<float, double>> { { 15.5f, -15.0 }, { 30.2f, -6.0 }, { 50.0f, 0.0 }, { 62.3f, 3.0 }, { 75.8f, 9.0 }, { 89.5f, 18.0 }, { 100.0f, 21.6 } })
        {
            const auto hz = BisturiCircuit::hertz (i, 0.6);
            for (const auto width : { 30.0f, 100.0f })
                checkNear (level (turned (60.0f, width, knob), hz), db, 0.15, "boost printed on " + where);
        }

        const auto middle = BisturiCircuit::hertz (i, 0.6);
        check (level (turned (60.0f, 60.0f, 0.0f), middle) < -45.0, "nothing left in the middle of the band of " + where);

        // Where half of the boost in decibels is left is what the readout of the width says, for a boost as large as a cut.
        const auto octaves = 2.0 * std::asinh (0.5 / BisturiCircuit::quality (0.5)) / std::log (2.0);
        const auto edge = level (turned (60.0f, 50.0f, 100.0f), middle * std::pow (2.0, 0.5 * octaves));
        // A peak of 12 times that is mixed from the plain signal and 11 parts of a band that is down by 3 dB and turned by 45 degrees.
        checkNear (edge, 20.0 * std::log10 (std::abs (std::complex<double> (1.0, 0.0) + 10.99 / std::complex<double> (1.0, 1.0))), 0.3, "width of " + where);
    }

    // The amplifiers reach the end of the supply. 13.5 V behind 21 dB of gain.
    const auto harmonics = [&] (float knob, double peakDb) { const auto h = spectrum ("bisturi", rate, 1000.0, peakDb, { { "level", knob } }).harmonicDb; return h[2] - h[0]; };
    check (harmonics (50.0f, -6.0) < -72.0, "as clean as the maker says below the end of the supply at " + juce::String (rate));
    check (harmonics (95.0f, 0.0) > -40.0, "clips at the end of the supply at " + juce::String (rate));
}

//==============================================================================
void bisturiCircuit (double)
{
    constexpr auto full = 1.0;
    circuitAgainstSpice<BisturiCircuit> ("bisturi", { { "guitar", { 0.30,  { { { 0.42, 0.8, 0.155 },  { 0.37, 0.35, 0.623 }, { 0.69, 0.5, 0.698 } } } }, -70.0 },
                                                      { "narrow", { 0.265, { { { 0.625, 0.0, 0.811 }, { 0.42, 0.0, 0.0 },     { 0.20, 0.0, 0.895 } } } }, -50.0 },
                                                      { "broad",  { 0.4,   { { { 0.69, full, 0.188 }, { 0.625, full, full },  { 0.825, full, 0.242 } } } }, -60.0 },
                                                      { "loud",   { 0.8,   { { { 0.42, 0.6, 0.698 },  { 0.625, 0.5, 0.811 },  { 0.37, 0.7, 0.302 } } } }, -50.0 } }, 1);
}

void dezenaCircuit (double)
{
    circuitAgainstSpice<DezenaCircuit> ("dezena", { { "flat",  { 0.0, 0.0, {} }, -90.0 },
                                                    { "scoop", { 0.0, 3.0, { 2.0, 6.0, 5.0, -3.0, -9.0, -10.0, -4.0, 5.0, 6.0, 3.0 } }, -85.0 },
                                                    { "solo",  { 6.0, 4.0, { -12.0, -8.0, -3.0, 0.0, 3.0, 7.0, 6.0, 2.0, -4.0, -8.0 } }, -74.0 },
                                                    { "wild",  { 0.0, 0.0, { 12.0, -12.0, 12.0, -12.0, 12.0, -12.0, 12.0, -12.0, 12.0, -12.0 } }, -78.0 },
                                                    { "coils", { 12.0, -12.0, { 12.0 } }, -66.0 },
                                                    { "full",  { 12.0, 12.0, { 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0, 12.0 } }, -66.0 } }, 1);
}

void abismoCircuit (double)
{
    circuitAgainstSpice<AbismoCircuit> ("abismo", { { "guitar", { 0.0, 0.5, 0.8 }, -65.0 }, { "octaves", { 1.0, 0.0, 0.5 }, -56.0 }, { "bass", { 0.5, 0.7, 1.0 }, -65.0 },
                                                    { "loud",   { 0.7, 1.0, 1.0 }, -58.0 }, { "quiet",   { 1.0, 0.2, 1.0 }, -38.0 } }, 1);
}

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

void quimeraChecks (double rate)
{
    checksFor (quimera, rate);
    const Listener ears { quimera, rate };
    const auto level = [&] (float gain, float treble, double hz, double db = -60.0) { return ears.level ({ { "gain", gain }, { "treble", treble }, { "output", 100.0f } }, hz, db) - db; };

    // What the parts list computes to, at 50 % TREBLE: a clean boost without GAIN, a hump in the mids that grows with it.
    ears.between (level (0.0f, 50.0f, 100.0), 13.2, 14.2, "clean boost");
    ears.between (level (100.0f, 50.0f, 800.0), 46.9, 48.9, "gain in the mids");
    ears.between (level (100.0f, 50.0f, 100.0), 28.0, 30.0, "gain in the bass");
    ears.between (level (100.0f, 50.0f, 6400.0), 25.7, 27.7, "gain in the treble");

    const auto treble = [&] (float knob, double hz) { return level (0.0f, knob, hz) - level (0.0f, 50.0f, hz); };
    ears.between (treble (0.0f, 5000.0), -11.0, -9.0, "treble cut");
    ears.between (treble (100.0f, 5000.0), 12.0, 14.0, "treble boost");
    ears.between (treble (100.0f, 100.0), -0.5, 0.5, "treble boost in the bass");

    const auto third = [&] (float gain) { const auto h = spectrum ("quimera", rate, 220.0, -10.0, { { "gain", gain }, { "output", 50.0f } }).harmonicDb; return h[2] - h[0]; };
    ears.between (third (0.0f), -300.0, -100.0, "third harmonic without GAIN");
    ears.between (third (100.0f), -20.0, -8.0, "third harmonic with all GAIN");
}

void quimeraCircuit (double)
{
    circuitAgainstSpice<QuimeraCircuit> ("quimera", { { "boost", { 0.0, 0.5, 0.8 }, -66.0 }, { "edge",  { 0.4, 0.6, 0.5 }, -66.0 }, { "drive", { 1.0, 1.0, 1.0 }, -58.0 },
                                                      { "quiet", { 0.8, 0.0, 0.6 }, -62.0 }, { "bass",  { 0.6, 0.3, 0.4 }, -68.0 } });
}

void ferrugemCircuit (double)
{
    circuitAgainstSpice<FerrugemCircuit> ("ferrugem", { { "guitar", { 0.6, 0.4, 0.5 }, -61.0 }, { "full",  { 1.0, 0.0, 1.0 }, -61.0 }, { "clean", { 0.0, 0.0, 0.6 }, -80.0 },
                                                        { "quiet",  { 0.7, 0.7, 0.5 }, -72.0 }, { "bass",  { 0.4, 1.0, 0.8 }, -61.0 } });
}

void brutoCircuit (double)
{
    circuitAgainstSpice<BrutoCircuit> ("bruto", { { "guitar", { 0.6, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5 }, -46.0 },
                                                  { "full",   { 1.0, 0.0, 1.0, 1.0, 1.0, 1.0, 1.0 }, -38.0 },
                                                  { "tight",  { 0.8, 1.0, 0.2, 0.7, 0.8, 0.7, 0.3 }, -44.0 },
                                                  { "quiet",  { 0.0, 0.3, 0.0, 0.0, 0.0, 0.5, 0.2 }, -75.0 },
                                                  { "bass",   { 0.3, 0.0, 0.7, 0.3, 0.3, 0.6, 0.5 }, -48.0 } });
}

}

std::vector<TestGroup> circuitPedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Abismo", rates, abismoChecks }, { "Abismo circuit", {}, abismoCircuit }, { "Abismo cost", {}, [] (double) { cost (abismo); } },
             { "Crista", rates, cristaChecks }, { "Crista circuit", {}, cristaCircuit }, { "Crista cost", {}, [] (double) { cost (crista); } },
             { "Dezena", rates, dezenaChecks }, { "Dezena circuit", {}, dezenaCircuit }, { "Dezena cost", {}, [] (double) { cost (dezena); } },
             { "Bisturi", rates, bisturiChecks }, { "Bisturi circuit", {}, bisturiCircuit }, { "Bisturi cost", {}, [] (double) { cost (bisturi); } },
             { "Fado", rates, fadoChecks },     { "Fado circuit", {}, fadoCircuit },     { "Fado cost", {}, [] (double) { cost (fado); } },
             { "Quimera", rates, quimeraChecks }, { "Quimera circuit", {}, quimeraCircuit }, { "Quimera cost", {}, [] (double) { cost (quimera); } },
             { "Ferrugem", rates, ferrugemChecks }, { "Ferrugem circuit", {}, ferrugemCircuit }, { "Ferrugem cost", {}, [] (double) { cost (ferrugem); } },
             { "Bruto", rates, brutoChecks },   { "Bruto circuit", {}, brutoCircuit },   { "Bruto cost", {}, [] (double) { cost (bruto); } } };
}
