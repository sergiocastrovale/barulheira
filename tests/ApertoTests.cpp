// Measures the Aperto pedal through the plugin's real processBlock().

#include "Testing.h"
#include "Aperto.h"

namespace
{
using barulheira::Aperto;

struct ApertoRig : Rig
{
    ApertoRig (double rate, int channels, int block, const Settings& settings) : Rig ("aperto", rate, channels, block, settings) {}
};

const Settings typical { { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "in", 60.0f }, { "thru", 60.0f }, { "dry", 30.0f }, { "bass", 5.0f }, { "treble", -4.0f } };
const Settings loudest { { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "in", 100.0f }, { "attrel1", 100.0f }, { "thru", 100.0f }, { "attrel2", 100.0f }, { "dry", 100.0f }, { "out", 100.0f },
                         { "boost", 24.0f }, { "bass", 12.0f }, { "mid", 12.0f }, { "treble", 12.0f } };

const Settings flat { { "comp_on", 0.0f }, { "boost_on", 0.0f }, { "bass", 0.0f }, { "mid", 0.0f }, { "treble", 0.0f } };

/** Only the first compressor works, and the output has the level it leaves with. */
const Settings firstOnly = with (flat, { { "comp_on", 1.0f }, { "attrel1", 0.0f }, { "thru", 0.0f }, { "out", 100.0f }, { "dry", 0.0f } });

//==============================================================================
void transparency (double rate, int channels, int block, const juce::String& where)
{
    const auto input = noise (channels, 8192, 0.9f);

    for (const auto& [name, settings] : std::map<juce::String, Settings> {
             { "all off",       flat },
             { "boost at 0 dB", with (flat, { { "boost_on", 1.0f }, { "boost", 0.0f } }) },
             { "host bypass",   { { "bypass", 1.0f }, { "comp_on", 1.0f }, { "boost_on", 1.0f }, { "bass", 12.0f } } } })
    {
        ApertoRig rig (rate, channels, block, settings);
        auto audio = input;
        rig.run (audio);

        const auto delay = rig.plugin.getLatencySamples(), rest = audio.getNumSamples() - delay;
        auto worst = 0.0;
        for (int ch = 0; ch < channels; ++ch)
            for (int i = 0; i < rest; ++i)
                worst = juce::jmax (worst, (double) std::abs (audio.getSample (ch, i + delay) - input.getSample (ch, i)));

        check (worst < 1.0e-6, "transparent with " + name + " " + where);
    }
}

void boostAccuracy (double rate)
{
    for (const auto db : { 1.0f, 6.0f, 12.0f, 24.0f })
    {
        ApertoRig rig (rate, 1, 256, with (flat, { { "boost_on", 1.0f }, { "boost", db } }));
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
            ApertoRig rig (rate, 1, 256, with (flat, { { p.id, db } }));
            auto audio = sine (rate, 1, 1.0, p.hz, -20.0);
            rig.run (audio);
            checkNear (analyse (audio, rate, p.hz, 0.5).levelDb + 20.0, p.share * db, 0.5,
                       juce::String (p.id) + " " + juce::String (db) + " dB at " + juce::String (p.hz) + " Hz, rate " + juce::String (rate));
        }
    }
}

Tone play (double rate, const Settings& settings, double hz, double peakDb, double seconds = 2.0)
{
    ApertoRig rig (rate, 2, 256, settings);
    auto audio = sine (rate, 2, seconds, hz, peakDb);
    rig.run (audio);
    return analyse (audio, rate, hz, 0.5);
}

void compressorCurve (double rate)
{
    using Fet = barulheira::dsp::FetCompressor;

    // In at 50% is +18 dB. Thru at 0% takes 20 dB away before the second compressor, and Out at 100% adds 24 dB.
    for (const auto level : { -50.0, -34.0, -28.0, -18.0, -8.0 })
    {
        const auto inside = level + 18.0;
        const auto tone = play (rate, with (firstOnly, { { "in", 50.0f } }), 997.0, level);
        checkNear (tone.levelDb, inside - Fet::reductionDb (inside) - 20.0 + 24.1, 0.4, "one compressor, input " + juce::String (level) + " dB at " + juce::String (rate));
    }

    // Both: the second one gets what the first one leaves over.
    for (const auto level : { -40.0, -20.0, -8.0 })
    {
        const auto first = level + 18.0 - Fet::reductionDb (level + 18.0) + 10.0;
        const auto tone = play (rate, with (firstOnly, { { "in", 50.0f }, { "thru", 75.0f }, { "attrel2", 0.0f }, { "out", 50.0f } }), 997.0, level);
        checkNear (tone.levelDb, first - Fet::reductionDb (first), 0.5, "two compressors, input " + juce::String (level) + " dB at " + juce::String (rate));
    }

    // Far above the threshold: 4:1 from one, 16:1 from two.
    const auto slope = [&] (const Settings& s) { return 12.0 / (play (rate, s, 997.0, -4.0).levelDb - play (rate, s, 997.0, -16.0).levelDb); };
    checkNear (slope (with (firstOnly, { { "in", 50.0f } })), 4.0, 0.3, "ratio of one compressor at " + juce::String (rate));
    checkNear (slope (with (firstOnly, { { "in", 50.0f }, { "thru", 100.0f }, { "out", 40.0f } })), 16.0, 3.0, "ratio of both at " + juce::String (rate));

    // Dry is the input itself, at its own level and in phase with the rest.
    for (const auto hz : { 41.2, 997.0, 5000.0 })
    {
        checkNear (play (rate, with (firstOnly, { { "out", 0.0f }, { "dry", 100.0f } }), hz, -10.0).levelDb, -10.0, 0.05, "Dry alone at " + juce::String (hz) + " Hz");
        const auto quiet = with (firstOnly, { { "in", 0.0f }, { "thru", 50.0f }, { "out", 50.0f }, { "dry", 100.0f } });
        checkNear (play (rate, quiet, hz, -40.0).levelDb, -34.0, 0.1, "Dry and Out add up at " + juce::String (hz) + " Hz");
    }

    check (play (rate, with (firstOnly, { { "out", 0.0f } }), 997.0, -10.0).levelDb < -100.0, "Out at 0% is silent");
}

/** The times that can be measured from outside, for a step without a waveform. */
void compressorTiming()
{
    using Fet = barulheira::dsp::FetCompressor;
    constexpr auto rate = 768000.0;

    for (const auto& [knob, attack, release] : { std::tuple { 0.0, 20.0e-6, 1.1 }, std::tuple { 0.5, 126.0e-6, 0.235 }, std::tuple { 1.0, 800.0e-6, 0.050 } })
    {
        Fet fet;
        fet.prepare (rate);
        fet.setTimes (knob);

        const auto until = [&] (double volts, auto&& there)
        {
            auto steps = 0;
            for (; steps < (int) (3.0 * rate) && ! there(); ++steps)
            {
                auto l = volts, r = volts;
                fet.process (l, r);
            }
            return steps / rate;
        };

        const auto full = Fet::reductionDb (6.0), share = 1.0 - std::exp (-1.0);
        const auto name = " with the knob at " + juce::String (100.0 * knob) + "%";
        checkNear (1.0e6 * until (2.0, [&] { return fet.currentReductionDb() >= share * full; }), 1.0e6 * attack, 0.05e6 * attack + 2.0, "attack in microseconds" + name);

        // A short sound is forgotten in the time of the knob.
        until (2.0, [&] { return fet.currentReductionDb() >= 0.97 * full; });
        const auto from = fet.currentReductionDb();
        checkNear (1000.0 * until (0.0, [&] { return fet.currentReductionDb() <= (1.0 - share) * from; }), 1000.0 * release, 120.0 * release, "release in ms" + name);
    }

    // After a long loud passage a part stays for more than half a second, even with the fastest release.
    Fet fet;
    fet.prepare (rate);
    fet.setTimes (1.0);
    const auto after = [&] (double volts, double seconds)
    {
        for (int i = 0; i < (int) (seconds * rate); ++i)
        {
            auto l = volts, r = volts;
            fet.process (l, r);
        }
        return fet.currentReductionDb();
    };
    const auto held = after (2.0, 2.0), soon = after (0.0, 0.15), later = after (0.0, 0.5), end = after (0.0, 1.0);
    check (soon < 0.4 * held && soon > 0.15 * held, "most of it goes quickly");
    check (later > 0.02 * held && later < 0.15 * held && end < 0.01 * held, "the rest takes its time");
}

/** Measured on real units: Austin Moore, An Investigation into Non-Linear Sonic Signatures, University of Huddersfield, 2017. */
void distortion (double rate)
{
    const auto percent = [] (const Tone& t) { return 100.0 * std::pow (10.0, t.residualDb / 20.0); };

    // The input stage of a Revision D without compression, table 5-1. 0 dBu is 1.095 V peak.
    for (const auto& [dbu, low, high] : { std::tuple { 0.0, 0.003, 0.02 }, std::tuple { 9.0, 0.03, 0.12 }, std::tuple { 16.0, 0.12, 0.5 } })
    {
        auto real = 0.0, sum = 0.0, total = 0.0;
        for (int i = 0; i < 4096; ++i)
        {
            const auto s = std::sin (juce::MathConstants<double>::twoPi * i / 4096.0), y = barulheira::StackedCompressor::preamp (1.0954 * std::pow (10.0, dbu / 20.0) * s);
            real += y * s;
            total += y * y;
        }
        real /= 2048.0;
        sum = total / 4096.0 - 0.5 * real * real;
        const auto thd = 100.0 * std::sqrt (juce::jmax (0.0, sum) / (0.5 * real * real));
        check (thd > low && thd < high, "preamp at " + juce::String (dbu) + " dBu distorts by " + juce::String (thd, 3) + "%");
    }

    // 7 dB of reduction, table 6-2 and 6-3: 0.16 and 0.37% at 1 kHz, 2.5 and 3.8% at 50 Hz with the fastest release.
    // One compressor at 4:1 reduces by 7 dB when the level inside is 9.33 dB above the threshold.
    const auto at7 = [&] (float knob, double hz) { return percent (play (rate, with (firstOnly, { { "in", 25.0f }, { "attrel1", knob } }), hz, -9.67)); };
    const auto fast1k = at7 (100.0f, 1000.0), slow1k = at7 (0.0f, 1000.0), fast50 = at7 (100.0f, 50.0), slow50 = at7 (0.0f, 50.0);
    std::cout << "Distortion at 7 dB: 1 kHz " << fast1k << " / " << slow1k << "%, 50 Hz " << fast50 << " / " << slow50 << "% (fast / slow release) at " << rate << std::endl;
    check (fast1k > 0.08 && fast1k < 0.6, "1 kHz, fast release: " + juce::String (fast1k, 2) + "%");
    check (fast50 > 1.5 && fast50 < 5.0, "50 Hz, fast release: " + juce::String (fast50, 2) + "%");
    check (slow1k < 0.25, "1 kHz, slow release: " + juce::String (slow1k, 2) + "%");
    check (toDb (fast50 / slow50) > 15.0, "a slow release cleans up low notes by " + juce::String (toDb (fast50 / slow50), 1) + " dB");

    // A low B stays clean with a slow release, whatever the level.
    const auto lowB = play (rate, with (firstOnly, { { "in", 60.0f }, { "thru", 70.0f }, { "attrel2", 0.0f }, { "out", 50.0f } }), 30.9, -10.0, 3.0).residualDb;
    check (lowB < -34.0, "low B through both: " + juce::String (lowB, 1) + " dB");

    // Too much In overdrives the preamp.
    const auto clipped = percent (play (rate, with (firstOnly, { { "in", 100.0f }, { "out", 50.0f } }), 997.0, -6.0));
    check (clipped > 10.0, "In at 100% distorts by " + juce::String (clipped, 1) + "%");

    for (const auto& [hz, limit] : { std::pair { 440.0, -70.0 }, std::pair { 1318.5, -60.0 }, std::pair { 2637.0, -55.0 } })
    {
        const auto measured = spectrum ("aperto", rate, hz, -12.0, with (firstOnly, { { "in", 100.0f }, { "thru", 60.0f }, { "out", 50.0f }, { "attrel1", 100.0f }, { "attrel2", 100.0f } })).restDb;
        const auto where = "aliasing of aperto at " + juce::String (rate) + ", " + juce::String (hz) + " Hz: " + juce::String (measured, 1) + " dB";
        std::cout << where << std::endl;
        check (measured < limit, where);
    }
}

/** The louder side decides for both, so the image does not move. */
void stereoImage (double rate)
{
    ApertoRig rig (rate, 2, 256, with (firstOnly, { { "in", 60.0f }, { "thru", 70.0f }, { "out", 50.0f } }));
    auto audio = sine (rate, 2, 1.0, 440.0, -10.0);
    audio.applyGain (1, 0, audio.getNumSamples(), 0.25f);
    rig.run (audio);
    checkNear (analyse (audio, rate, 440.0, 0.3, 0).levelDb - analyse (audio, rate, 440.0, 0.3, 1).levelDb, 12.04, 0.05, "left stays 12 dB louder");
}

void clicks (double rate)
{
    // Switching must not create a step much larger than the tone's own slope.
    for (const auto* id : { "comp_on", "boost_on", "bypass" })
    {
        const auto settings = with (flat, { { "in", 60.0f }, { "thru", 50.0f }, { "out", 40.0f }, { "boost", 12.0f }, { "bass", 6.0f }, { "bypass", 0.0f } });
        ApertoRig rig (rate, 1, 64, settings);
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
    distortion (rate);
    stereoImage (rate);
    clicks (rate);
    silence ("aperto", rate, loudest);
    robustness ("aperto", rate, loudest);
    blockSizeIndependence ("aperto", rate, typical, 1.0e-6);
}

void once (double)
{
    compressorTiming();
    processingCost ("aperto", "Aperto", typical, 6.0);
}
}

std::vector<TestGroup> apertoTests()
{
    return { { "Aperto", { 44100.0, 48000.0, 96000.0 }, checksAt },
             { "Aperto cost", {}, once } };
}
