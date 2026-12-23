// Measures the Hairy pedal: the circuit against SPICE, everything else through the plugin's real processBlock().

#include "Testing.h"
#include "Hairy.h"

namespace
{
using barulheira::Hairy;

struct HairyRig : Rig
{
    HairyRig (double rate, int channels, int block, const Settings& settings) : Rig ("hairy", rate, channels, block, settings) {}
};

const Settings fuzz { { "volume", 25.0f }, { "blend", 100.0f }, { "tone", 50.0f }, { "sustain", 60.0f }, { "gate", 0.0f },
                      { "mids", 0.0f }, { "freq", 1000.0f }, { "wicker", 0.0f }, { "high_q", 0.0f }, { "mids_on", 0.0f } };

const Settings typical = with (fuzz, { { "blend", 70.0f }, { "gate", 20.0f }, { "mids_on", 1.0f }, { "mids", 4.0f } });

//==============================================================================
/** The circuit model must follow the SPICE simulation of the same schematic, volt for volt. */
void circuitAgainstSpice()
{
    struct Case { const char* name; double sustain, tone, trebleCut, limitDb; };

    for (const auto& c : { Case { "guitar", 0.7, 0.5, 1.0, -58.0 }, Case { "bass", 1.0, 0.3, 1.0, -65.0 }, Case { "wicker", 0.5, 0.8, 0.0, -50.0 },
                           Case { "quiet", 0.0, 0.5, 1.0, -60.0 }, Case { "hot", 1.0, 1.0, 0.0, -60.0 } })
    {
        barulheira::FuzzCore core;
        core.setControls (c.sustain, c.tone, c.trebleCut);
        core.prepare (spiceRate * barulheira::FuzzCore::groupSize);
        againstSpice (juce::String ("hairy_") + c.name, barulheira::FuzzCore::groupSize, c.limitDb, [&core] (double* volts) { core.process (volts); });
        check (core.solver().worstIterations < core.solver().maxIterations, juce::String ("equations solved for every sample of ") + c.name);
    }
}

//==============================================================================
Spectrum spectrum (double rate, double wantedHz, double peakDb, const Settings& settings)
{
    return ::spectrum ("hairy", rate, wantedHz, peakDb, settings);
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
        HairyRig rig (rate, channels, block, settings);
        auto audio = input;
        rig.run (audio);
        const auto delay = rig.plugin.getLatencySamples();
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
        HairyRig rig (rate, 1, 64, with (fuzz, { { "sustain", 100.0f }, { "gate", gate } }));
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

void clicks (double rate)
{
    // A fuzz is all steps, so listen to silence: only the switch itself can be heard.
    for (const auto* id : { "mids_on", "high_q", "bypass", "wicker" })
    {
        HairyRig rig (rate, 1, 64, fuzz);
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
    HairyRig (rate, 2, 256, fuzz).run (stereo);

    for (int ch = 0; ch < 2; ++ch)
    {
        Buffer mono (1, input.getNumSamples());
        mono.copyFrom (0, 0, input, ch, 0, input.getNumSamples());
        HairyRig (rate, 1, 256, fuzz).run (mono);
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
    silence ("hairy", rate, with (fuzz, { { "sustain", 100.0f }, { "volume", 100.0f } }));
    clicks (rate);
    sharedCircuit (rate);
    robustness ("hairy", rate, { { "volume", 100.0f }, { "sustain", 100.0f }, { "tone", 100.0f }, { "wicker", 1.0f },
                               { "mids_on", 1.0f }, { "mids", 10.0f }, { "high_q", 1.0f } });
    blockSizeIndependence ("hairy", rate, typical, 1.0e-6);     // JUCE's filters round tiny values at the end of a block

    for (const auto channels : { 1, 2 })
        for (const auto block : { 1, 512 })
            blendAndBypass (rate, channels, block);
}

void general (double)
{
    circuitAgainstSpice();
}

void cost (double)
{
    processingCost ("hairy", "Hairy", typical, 20.0);
    processingCost ("hairy", "Hairy with open Wicker", with (typical, { { "wicker", 1.0f } }), 20.0);
}
}

std::vector<TestGroup> hairyTests()
{
    return { { "Hairy", { 44100.0, 48000.0, 96000.0, 192000.0 }, checksAt },
             { "Hairy circuit", {}, general },
             { "Hairy cost", {}, cost } };
}
