// Measures the Aperto pedal through its real processBlock().

#include "Testing.h"
#include "Aperto.h"

namespace
{
using barulheira::Aperto;
using Rig = PedalRig<Aperto>;

const Settings typical { { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "comp", 60.0f }, { "blend", 70.0f }, { "bass", 5.0f }, { "treble", -4.0f } };

const Settings flat { { "comp_on", 0.0f }, { "boost_on", 0.0f }, { "bass", 0.0f }, { "mid", 0.0f }, { "treble", 0.0f } };

//==============================================================================
void transparency (double rate, int channels, int block, const juce::String& where)
{
    const auto input = noise (channels, 8192, 0.9f);

    for (const auto& [name, settings] : std::map<juce::String, Settings> {
             { "all off",       flat },
             { "blend 0%",      with (flat, { { "comp_on", 1.0f }, { "comp", 100.0f }, { "blend", 0.0f } }) },
             { "boost at 0 dB", with (flat, { { "boost_on", 1.0f }, { "boost", 0.0f } }) },
             { "comp at 0%",    with (flat, { { "comp_on", 1.0f }, { "comp", 0.0f } }) },
             { "host bypass",   { { "bypass", 1.0f }, { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "bass", 12.0f } } } })
    {
        Rig rig (rate, channels, block, settings);
        auto audio = input;
        rig.run (audio);
        check (maxDifference (audio, input) < 1.0e-6, "transparent with " + name + " " + where);
    }
}

void boostAccuracy (double rate)
{
    for (const auto db : { 1.0f, 6.0f, 12.0f, 24.0f })
    {
        Rig rig (rate, 1, 256, with (flat, { { "boost_on", 1.0f }, { "boost", db } }));
        auto audio = sine (rate, 1, 0.5, 997.0, -30.0);
        rig.run (audio);
        const auto tone = analyse (audio, rate, 997.0, 0.3);
        const auto where = "boost " + juce::String (db) + " dB at " + juce::String (rate);
        checkNear (tone.levelDb, -30.0 + db, 0.1, where);
        check (tone.residualDb < -100.0, where + " distortion " + juce::String (tone.residualDb, 1) + " dB");
    }
}

void equaliser (double rate)
{
    struct Point { const char* id; double hz; double share; };

    // share: how much of the knob's dB value should arrive at that frequency.
    for (const auto& p : { Point { "bass", 20.0, 1.0 },     Point { "bass", 100.0, 0.5 },    Point { "bass", 3000.0, 0.0 },
                           Point { "mid", 650.0, 1.0 },     Point { "mid", 20.0, 0.0 },
                           Point { "treble", 3500.0, 0.5 }, Point { "treble", 16000.0, 1.0 }, Point { "treble", 150.0, 0.0 } })
    {
        for (const auto db : { -12.0f, 12.0f })
        {
            Rig rig (rate, 1, 256, with (flat, { { p.id, db } }));
            auto audio = sine (rate, 1, 1.0, p.hz, -20.0);
            rig.run (audio);
            checkNear (analyse (audio, rate, p.hz, 0.5).levelDb + 20.0, p.share * db, 0.5,
                       juce::String (p.id) + " " + juce::String (db) + " dB at " + juce::String (p.hz) + " Hz, rate " + juce::String (rate));
        }
    }
}

void compressorCurve (double rate)
{
    using Comp = barulheira::dsp::Compressor;

    for (const auto amount : { 25.0f, 50.0f, 100.0f })
    {
        for (const auto level : { -50.0, -30.0, -18.0, -6.0 })
        {
            Rig rig (rate, 2, 256, with (flat, { { "comp_on", 1.0f }, { "comp", amount }, { "blend", 100.0f } }));
            auto audio = sine (rate, 2, 1.5, 997.0, level);
            rig.run (audio);

            const auto curve = Comp::curveFor (amount * 0.01f);
            const auto expected = level + curve.makeupDb - Comp::reductionDb ((float) level, curve.thresholdDb, curve.slope);
            const auto tone = analyse (audio, rate, 997.0, 0.3);
            const auto where = "comp " + juce::String (amount) + "% input " + juce::String (level) + " dB at " + juce::String (rate);
            checkNear (tone.levelDb, expected, 0.3, where);
            check (tone.residualDb < -60.0, where + " distortion " + juce::String (tone.residualDb, 1) + " dB");
        }
    }

    // Low notes are the hard case: the gain must not follow the waveform.
    for (const auto hz : { 30.9, 41.2, 82.4 })
    {
        Rig rig (rate, 1, 256, with (flat, { { "comp_on", 1.0f }, { "comp", 100.0f }, { "blend", 100.0f } }));
        auto audio = sine (rate, 1, 2.0, hz, -10.0);
        rig.run (audio);
        const auto tone = analyse (audio, rate, hz, 1.0);
        check (tone.residualDb < -50.0, "low note " + juce::String (hz) + " Hz distortion " + juce::String (tone.residualDb, 1) + " dB");
    }
}

void compressorTiming (double rate)
{
    using Comp = barulheira::dsp::Compressor;

    // Loud for 0.5 s, then 20 dB quieter. Track the gain through the envelope of a high tone.
    Rig rig (rate, 1, 64, with (flat, { { "comp_on", 1.0f }, { "comp", 100.0f }, { "blend", 100.0f } }));
    const auto hz = rate / 8.0;     // the peak of each cycle always lands on a sample
    auto input = sine (rate, 1, 2.0, hz, -40.0);
    const auto loud = (int) (rate * 0.5), quiet = (int) (rate * 1.0);
    input.applyGain (loud, quiet - loud, 10.0f);
    auto audio = input;
    rig.run (audio);

    const auto gainDb = [&] (int at)
    {
        auto in = 0.0f, out = 0.0f;
        for (int i = at; i < at + 8; ++i)
        {
            in = juce::jmax (in, std::abs (input.getSample (0, i)));
            out = juce::jmax (out, std::abs (audio.getSample (0, i)));
        }
        return 20.0 * std::log10 (out / in);
    };

    const auto rest = gainDb (loud - 16), squeezed = gainDb (quiet - 16);
    check (rest - squeezed > 8.0, "timing test compresses");

    const auto crossing = [&] (int from, double target, bool falling)
    {
        for (int i = from; i < audio.getNumSamples() - 16; ++i)
            if (falling ? gainDb (i) <= target : gainDb (i) >= target)
                return 1000.0 * (i - from) / rate;
        return -1.0;
    };

    const auto depth = rest - squeezed, reached = 1.0 - std::exp (-1.0);
    checkNear (crossing (loud, rest - depth * reached, true), 1000.0 * Comp::attackSeconds, 1.0, "attack ms at " + juce::String (rate));
    checkNear (crossing (quiet, squeezed + depth * reached, false), 1000.0 * (Comp::holdSeconds + Comp::releaseSeconds + Comp::attackSeconds), 8.0, "release incl. hold ms at " + juce::String (rate));
}

void clicks (double rate)
{
    // Switching must not create a step much larger than the tone's own slope.
    for (const auto* id : { "comp_on", "boost_on", "bypass" })
    {
        const auto settings = with (flat, { { "comp", 100.0f }, { "blend", 100.0f }, { "boost", 12.0f }, { "bass", 6.0f }, { "bypass", 0.0f } });
        Rig rig (rate, 1, 64, settings);
        auto audio = sine (rate, 1, 1.0, 110.0, -20.0);
        const auto third = audio.getNumSamples() / 3 / 64 * 64;
        rig.run (audio, 0, third);
        rig.apply ({ { id, 1.0f } });
        rig.run (audio, third, 2 * third);
        rig.apply ({ { id, 0.0f } });
        rig.run (audio, 2 * third);

        const auto steady = juce::jmax (maxStep (audio, third / 2, third), maxStep (audio, 2 * third - third / 4, 2 * third));
        const auto toggled = juce::jmax (maxStep (audio, third - 1, third + third / 4), maxStep (audio, 2 * third - 1, 2 * third + third / 4));
        const auto fadeLimit = 0.1 * 4.0 / (0.010 * rate);   // full fade of the loudest signal over 10 ms
        check (toggled <= steady + fadeLimit, juce::String ("no click on ") + id + " at " + juce::String (rate)
                                                  + ": step " + juce::String (toggled, 5) + ", limit " + juce::String (steady + fadeLimit, 5));
    }
}

void checksAt (double rate)
{
    for (const auto channels : { 1, 2 })
        for (const auto block : { 1, 32, 512, 2048 })
            transparency (rate, channels, block, "at " + juce::String (rate) + ", " + juce::String (channels) + " ch, block " + juce::String (block));

    boostAccuracy (rate);
    equaliser (rate);
    compressorCurve (rate);
    compressorTiming (rate);
    clicks (rate);
    robustness<Aperto> (rate, { { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "comp", 100.0f }, { "blend", 100.0f },
                                { "boost", 24.0f }, { "bass", 12.0f }, { "mid", 12.0f }, { "treble", 12.0f } });
    blockSizeIndependence<Aperto> (rate, typical);
}

void generalChecks()
{
    monoToStereo<Aperto>();
    realtimeSafety<Aperto> (0);
    savedState<Aperto> ({ { "comp_on", 0.0f }, { "boost_on", 1.0f }, { "comp", 73.0f }, { "blend", 21.0f }, { "boost", 13.5f },
                          { "bass", -7.0f }, { "mid", 3.2f }, { "treble", 11.0f }, { "bypass", 1.0f } });
    editorLayout<Aperto> (10);
    processingCost<Aperto> (typical, 5.0);
}
}

int main (int argc, char** argv)
{
    return runTests<Aperto> (argc, argv, { { "boost_on", 1.0f } }, generalChecks, checksAt, { 44100.0, 48000.0, 96000.0 });
}
