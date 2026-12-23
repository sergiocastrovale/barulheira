// Measures the Hairy pedal: the circuit against SPICE, everything else through its real processBlock().

#include "Testing.h"
#include "Hairy.h"

namespace
{
using barulheira::Hairy;
using Rig = PedalRig<Hairy>;

const Settings fuzz { { "volume", 25.0f }, { "blend", 100.0f }, { "tone", 50.0f }, { "sustain", 60.0f }, { "gate", 0.0f },
                      { "mids", 0.0f }, { "freq", 1000.0f }, { "wicker", 0.0f }, { "high_q", 0.0f }, { "mids_on", 0.0f } };

const Settings typical = with (fuzz, { { "blend", 70.0f }, { "gate", 20.0f }, { "mids_on", 1.0f }, { "mids", 4.0f } });

double toDb (double gain)       { return 20.0 * std::log10 (gain + 1.0e-12); }

//==============================================================================
/** The circuit model must follow the SPICE simulation of the same schematic, volt for volt. */
void circuitAgainstSpice()
{
    struct Case { const char* name; double sustain, tone, trebleCut, limitDb; };

    for (const auto& c : { Case { "guitar", 0.7, 0.5, 1.0, -58.0 }, Case { "bass", 1.0, 0.3, 1.0, -65.0 }, Case { "wicker", 0.5, 0.8, 0.0, -50.0 },
                           Case { "quiet", 0.0, 0.5, 1.0, -60.0 }, Case { "hot", 1.0, 1.0, 0.0, -60.0 } })
    {
        Buffer reference;
        auto rate = 0.0;
        const auto file = juce::File (SPICE_FOLDER).getChildFile (juce::String ("hairy_") + c.name + ".wav");

        if (! readWav (file, reference, rate))
        {
            check (false, "can read " + file.getFullPathName());
            continue;
        }

        barulheira::FuzzCore core;
        core.setControls (c.sustain, c.tone, c.trebleCut);
        constexpr auto group = barulheira::FuzzCore::groupSize;
        core.prepare (rate * group);
        auto error = 0.0, power = 0.0;

        for (int i = 2; i < reference.getNumSamples() - 1; ++i)
        {
            // The plugin sees a smoothly oversampled input, so give the circuit the same here.
            const auto in = [&] (int at) { return (double) reference.getSample (0, at); };
            const auto a = in (i - 2), b = in (i - 1), c1 = in (i), d = in (i + 1);
            std::array<double, group> volts;

            for (int k = 0; k < group; ++k)
            {
                const auto u = (k + 1.0) / group;
                volts[(size_t) k] = b + 0.5 * u * (c1 - a + u * (2.0 * a - 5.0 * b + 4.0 * c1 - d + u * (3.0 * (b - c1) + d - a)));
            }

            core.process (volts.data());
            const auto expected = (double) reference.getSample (1, i), actual = volts.back();
            error += (actual - expected) * (actual - expected);
            power += expected * expected;
        }

        const auto db = 10.0 * std::log10 (error / power);
        std::cout << "SPICE " << juce::String (c.name).paddedRight (' ', 8) << juce::String (db, 1) << " dB difference" << std::endl;
        check (db < c.limitDb, juce::String ("circuit matches SPICE for ") + c.name + ": " + juce::String (db, 1) + " dB");
        check (core.solver().worstIterations < core.solver().maxIterations, juce::String ("equations solved for every sample of ") + c.name);
    }
}

//==============================================================================
struct Spectrum { double harmonicsDb, restDb; std::vector<double> harmonicDb; };

/** Plays a steady tone and splits the audible output into its harmonics and everything else, which is aliasing. */
Spectrum spectrum (double rate, double wantedHz, double peakDb, const Settings& settings)
{
    constexpr int order = 15, n = 1 << order;
    const auto bin = (int) std::round (wantedHz * n / rate) | 1;
    Rig rig (rate, 1, 512, settings);
    auto audio = sine (rate, 1, 1.0 + n / rate, bin * rate / n, peakDb);
    rig.run (audio);

    std::vector<float> data ((size_t) (2 * n), 0.0f);
    std::copy_n (audio.getReadPointer (0, audio.getNumSamples() - n), n, data.begin());
    juce::dsp::FFT (order).performFrequencyOnlyForwardTransform (data.data(), true);

    Spectrum result {};
    auto harmonics = 0.0, rest = 0.0;

    for (int k = 2; k < juce::jmin (0.5, 20000.0 / rate) * n; ++k)
    {
        const auto level = data[(size_t) k] * 2.0 / n;
        (k % bin == 0 ? harmonics : rest) += level * level;

        if (k % bin == 0)
            result.harmonicDb.push_back (toDb (level));
    }

    result.harmonicsDb = 10.0 * std::log10 (harmonics + 1.0e-30);
    result.restDb = 10.0 * std::log10 (rest / harmonics + 1.0e-30);
    return result;
}

void aliasing (double rate)
{
    for (const auto wicker : { 0.0f, 1.0f })
    {
        for (const auto& [hz, limit] : { std::pair { 440.0, -65.0 }, std::pair { 1318.5, -55.0 }, std::pair { 2637.0, -48.0 } })
        {
            const auto s = spectrum (rate, hz, -12.0, with (fuzz, { { "sustain", 100.0f }, { "tone", 100.0f }, { "wicker", wicker } }));
            const auto where = "aliasing at " + juce::String (rate) + ", " + juce::String (hz) + " Hz, wicker " + juce::String (wicker) + ": " + juce::String (s.restDb, 1) + " dB";
            std::cout << where << std::endl;
            check (s.restDb < limit, where);
        }
    }
}

void fuzzCharacter (double rate)
{
    const auto where = " at " + juce::String (rate);

    // Sustain: a 30 dB quieter note must come out nearly as loud.
    const auto loud = spectrum (rate, 220.0, -10.0, with (fuzz, { { "sustain", 100.0f } })).harmonicsDb;
    const auto soft = spectrum (rate, 220.0, -40.0, with (fuzz, { { "sustain", 100.0f } })).harmonicsDb;
    check (loud - soft < 10.0, "sustain holds quiet notes up, difference " + juce::String (loud - soft, 1) + " dB" + where);

    // Tone: left is dark, right is bright.
    const auto tilt = [&] (float tone)
    {
        const auto h = spectrum (rate, 110.0, -20.0, with (fuzz, { { "tone", tone } })).harmonicDb;
        return h[40] - h[0];    // 4.5 kHz against 110 Hz
    };
    const auto dark = tilt (0.0f), bright = tilt (100.0f);
    check (bright - dark > 25.0, "tone knob tilts the spectrum by " + juce::String (bright - dark, 1) + " dB" + where);

    // Wicker: lets high harmonics through, leaves the fundamental alone.
    const auto stock = spectrum (rate, 220.0, -20.0, fuzz).harmonicDb, open = spectrum (rate, 220.0, -20.0, with (fuzz, { { "wicker", 1.0f } })).harmonicDb;
    check (open[44] - stock[44] > 6.0, "wicker opens 9.9 kHz by " + juce::String (open[44] - stock[44], 1) + " dB" + where);
    checkNear (open[0] - stock[0], 0.0, 1.5, "wicker keeps the fundamental" + where);
}

void blendAndBypass (double rate, int channels, int block)
{
    const auto input = noise (channels, 8192, 0.4f);
    const auto where = " at " + juce::String (rate) + ", " + juce::String (channels) + " ch, block " + juce::String (block);

    // Volume at 25% is unity for the clean path.
    for (const auto& [name, settings] : std::map<juce::String, Settings> { { "blend 0%", with (fuzz, { { "blend", 0.0f } }) },
                                                                           { "host bypass", with (fuzz, { { "bypass", 1.0f } }) } })
    {
        Rig rig (rate, channels, block, settings);
        auto audio = input;
        rig.run (audio);
        const auto delay = rig.pedal.getLatencySamples();
        const Buffer dry (const_cast<float**> (input.getArrayOfReadPointers()), channels, 0, input.getNumSamples() - delay);
        const Buffer wet (audio.getArrayOfWritePointers(), channels, delay, input.getNumSamples() - delay);
        check (maxDifference (dry, wet) < 1.0e-6, name + " is the clean input, delayed as reported" + where);
        check (delay < 0.0005 * rate, "delay stays below half a millisecond: " + juce::String (delay) + where);
    }
}

void midsSection (double rate)
{
    // The mids sit after the fuzz, so each harmonic moves by exactly the filter's gain.
    using Eq = barulheira::MidsEq;

    for (const auto hz : { 310.0f, 1000.0f, 5000.0f })
    {
        const auto level = [&] (const Settings& changes) { return spectrum (rate, hz, -30.0, with (fuzz, changes)).harmonicDb[0]; };
        const auto off = level ({});

        for (const auto resonant : { 0.0f, 1.0f })
        {
            const auto lift = resonant > 0.5f ? Eq::highLiftDb : Eq::lowLiftDb;
            for (const auto db : { -10.0f, 0.0f, 10.0f })
                checkNear (level ({ { "mids_on", 1.0f }, { "mids", db }, { "freq", hz }, { "high_q", resonant } }) - off, db + lift, 0.3,
                           "mids " + juce::String (db) + " dB at " + juce::String (hz) + " Hz, high Q " + juce::String (resonant) + ", rate " + juce::String (rate));
        }

        // High Q is narrow: an octave away little is left.
        const auto beside = [&] (float q) { return spectrum (rate, 1000.0, -30.0, with (fuzz, { { "mids_on", 1.0f }, { "mids", 10.0f }, { "freq", 500.0f }, { "high_q", q } })).harmonicDb[0]; };
        check (beside (0.0f) - beside (1.0f) > 1.5, "high Q is narrower at " + juce::String (rate));
    }
}

void noiseGate (double rate)
{
    // A note, then only hiss, with the most gain the pedal has.
    const auto play = [&] (float gate)
    {
        Rig rig (rate, 1, 64, with (fuzz, { { "sustain", 100.0f }, { "gate", gate } }));
        auto audio = noise (1, (int) rate, 0.0003f);
        audio.addFrom (0, 0, sine (rate, 1, 0.5, 196.0, -15.0), 0, 0, (int) (rate * 0.5));
        rig.run (audio);
        const auto level = [&] (double from, double to) { return toDb (audio.getRMSLevel (0, (int) (from * rate), (int) ((to - from) * rate))); };
        return std::array { level (0.2, 0.45), level (0.7, 1.0) };
    };

    const auto off = play (0.0f), on = play (50.0f);
    const auto where = " at " + juce::String (rate);
    check (off[1] > -60.0, "gate off lets hiss through, " + juce::String (off[1], 1) + " dB" + where);
    check (on[1] < -120.0, "gate silences hiss, " + juce::String (on[1], 1) + " dB" + where);
    checkNear (on[0], off[0], 0.01, "gate leaves the note alone" + where);
}

void silence (double rate)
{
    Rig rig (rate, 2, 512, with (fuzz, { { "sustain", 100.0f }, { "volume", 100.0f } }));
    Buffer audio (2, (int) rate);
    audio.clear();
    rig.run (audio);
    const auto db = toDb (audio.getMagnitude (0, audio.getNumSamples()));
    check (db < -100.0, "no thump and no hum from silence: " + juce::String (db, 1) + " dB at " + juce::String (rate));
}

void clicks (double rate)
{
    // A fuzz is all steps, so listen to silence: only the switch itself can be heard.
    for (const auto* id : { "mids_on", "high_q", "bypass", "wicker" })
    {
        Rig rig (rate, 1, 64, fuzz);
        Buffer audio (1, (int) rate);
        audio.clear();
        rig.run (audio, 0, (int) rate / 2 / 64 * 64);
        rig.apply ({ { id, 1.0f } });
        rig.run (audio, (int) rate / 2 / 64 * 64);
        const auto db = toDb (audio.getMagnitude (0, audio.getNumSamples()));
        check (db < -60.0, juce::String ("no click from ") + id + ": " + juce::String (db, 1) + " dB at " + juce::String (rate));
    }
}

/** Left and right share one circuit until they differ. Neither state may be heard. */
void sharedCircuit (double rate)
{
    auto input = noise (2, 24000, 0.2f);
    input.copyFrom (1, 0, input, 0, 0, 12000);
    auto stereo = input;
    Rig (rate, 2, 256, fuzz).run (stereo);

    for (int ch = 0; ch < 2; ++ch)
    {
        Buffer mono (1, input.getNumSamples());
        mono.copyFrom (0, 0, input, ch, 0, input.getNumSamples());
        Rig (rate, 1, 256, fuzz).run (mono);
        const Buffer side (stereo.getArrayOfWritePointers() + ch, 1, input.getNumSamples());
        check (juce::exactlyEqual (maxDifference (side, mono), 0.0), "stereo channel " + juce::String (ch) + " equals mono at " + juce::String (rate));
    }
}

//==============================================================================
void checksAt (double rate)
{
    aliasing (rate);
    fuzzCharacter (rate);
    midsSection (rate);
    noiseGate (rate);
    silence (rate);
    clicks (rate);
    sharedCircuit (rate);
    robustness<Hairy> (rate, { { "volume", 100.0f }, { "sustain", 100.0f }, { "tone", 100.0f }, { "wicker", 1.0f },
                               { "mids_on", 1.0f }, { "mids", 10.0f }, { "high_q", 1.0f } });
    blockSizeIndependence<Hairy> (rate, typical, 1.0e-6);     // JUCE's filters round tiny values at the end of a block

    for (const auto channels : { 1, 2 })
        for (const auto block : { 1, 512 })
            blendAndBypass (rate, channels, block);
}

void generalChecks()
{
    circuitAgainstSpice();
    monoToStereo<Hairy>();
    realtimeSafety<Hairy> (Rig (48000.0, 2, 256, {}).pedal.getLatencySamples());
    savedState<Hairy> ({ { "volume", 61.0f }, { "blend", 42.0f }, { "tone", 73.0f }, { "sustain", 88.0f }, { "gate", 17.0f }, { "mids", -6.5f },
                         { "freq", 440.0f }, { "wicker", 1.0f }, { "high_q", 1.0f }, { "mids_on", 1.0f }, { "bypass", 1.0f } });
    editorLayout<Hairy> (13);
    processingCost<Hairy> (typical, 40.0);
    processingCost<Hairy> (with (typical, { { "wicker", 1.0f } }), 40.0);
}
}

int main (int argc, char** argv)
{
    return runTests<Hairy> (argc, argv, { { "mids_on", 1.0f }, { "wicker", 1.0f } }, generalChecks, checksAt, { 44100.0, 48000.0, 96000.0, 192000.0 });
}
