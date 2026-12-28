// Everything in the top strip: levels, gate, transpose, doubler, meters, tuner and presets.

#include "Testing.h"
#include "dsp/PitchDetector.h"

#include <complex>

namespace
{
juce::String at (double rate)       { return " at " + juce::String (rate); }

/** The strip alone: an empty board. */
struct StripRig : Rig
{
    StripRig (double rate, int channels, int block, const Settings& settings) : Rig ({}, rate, channels, block, settings)
    {
        plugin.setBoard ({});
        plugin.prepareToPlay (rate, block);
    }
};

double rmsDb (const Buffer& b, double from, double to, double rate, int ch = 0)
{
    return juce::Decibels::gainToDecibels ((double) b.getRMSLevel (ch, (int) (from * rate), (int) ((to - from) * rate)), -200.0);
}

//==============================================================================
void levels (double rate)
{
    for (const auto* id : { "input", "output" })
    {
        for (const auto db : { -24.0f, 0.0f, 24.0f })
        {
            StripRig rig (rate, 2, 128, { { id, db } });
            auto audio = sine (rate, 2, 0.5, 997.0, -30.0);
            rig.run (audio);
            checkNear (analyse (audio, rate, 997.0, 0.3).levelDb, -30.0 + db, 0.01, juce::String (id) + " level " + juce::String (db) + " dB" + at (rate));
        }
    }

    StripRig rig (rate, 2, 128, { { "input", 6.0f }, { "output", -12.0f } });
    auto audio = sine (rate, 2, 0.5, 997.0, -20.0);
    rig.plugin.inputMeter.take();
    rig.run (audio);
    checkNear (juce::Decibels::gainToDecibels (rig.plugin.inputMeter.take()), -14.0, 0.1, "input meter" + at (rate));
    checkNear (juce::Decibels::gainToDecibels (rig.plugin.outputMeter.take()), -26.0, 0.1, "output meter" + at (rate));
    check (rig.plugin.inputMeter.take() <= 0.0f, "meters start over after reading" + at (rate));
}

void monoAndStereo (double rate)
{
    const auto input = noise (2, 8192, 0.5f);

    StripRig mono (rate, 2, 128, { { "mono", 1.0f } });
    auto audio = input;
    mono.run (audio);
    check (maxDifference (Buffer (audio.getArrayOfWritePointers(), 1, 8192), Buffer (const_cast<float**> (input.getArrayOfReadPointers()), 1, 8192)) < 1.0e-7
               && maxDifference (Buffer (audio.getArrayOfWritePointers(), 1, 8192), Buffer (audio.getArrayOfWritePointers() + 1, 1, 8192)) <= 0.0,
           "mono plays the left input on both sides" + at (rate));

    StripRig stereo (rate, 2, 128, { { "mono", 0.0f } });
    audio = input;
    stereo.run (audio);
    check (maxDifference (audio, input) < 1.0e-7, "stereo leaves both sides alone" + at (rate));
}

void doubler (double rate)
{
    const auto input = noise (2, (int) (0.3 * rate), 0.5f);

    for (const auto ms : { 1.0f, 12.0f, 30.0f })
    {
        StripRig rig (rate, 2, 100, { { "doubler_on", 1.0f }, { "doubler", ms } });
        auto audio = input;
        rig.run (audio);
        const auto delay = juce::roundToInt (0.001 * ms * rate), rest = audio.getNumSamples() - delay;
        auto* in = const_cast<float**> (input.getArrayOfReadPointers());
        check (maxDifference (Buffer (audio.getArrayOfWritePointers(), 1, audio.getNumSamples()), Buffer (in, 1, audio.getNumSamples())) < 1.0e-7,
               "doubler leaves the left side alone" + at (rate));
        check (maxDifference (Buffer (audio.getArrayOfWritePointers() + 1, 1, delay, rest), Buffer (in, 1, 0, rest)) < 1.0e-7,
               "right side comes " + juce::String (ms) + " ms later" + at (rate));
        check (rig.plugin.getLatencySamples() == 0, "doubler reports no delay, left is on time" + at (rate));
    }

    // Switching it and turning the knob, in the middle of a tone.
    StripRig rig (rate, 2, 64, { { "doubler_on", 0.0f }, { "doubler", 7.0f } });
    auto audio = sine (rate, 2, 1.0, 110.0, -12.0);
    const auto quarter = audio.getNumSamples() / 4 / 64 * 64;
    rig.run (audio, 0, quarter);
    rig.apply ({ { "doubler_on", 1.0f } });
    rig.run (audio, quarter, 2 * quarter);
    rig.apply ({ { "doubler", 23.0f } });
    rig.run (audio, 2 * quarter, 3 * quarter);
    rig.apply ({ { "doubler_on", 0.0f } });
    rig.run (audio, 3 * quarter);
    const Buffer right (audio.getArrayOfWritePointers() + 1, 1, audio.getNumSamples());
    const auto steady = maxStep (right, 1, quarter), limit = steady + 0.5 / (0.020 * rate);
    check (maxStep (right, quarter, audio.getNumSamples()) <= limit, "doubler does not click" + at (rate));
}

void gate (double rate)
{
    // A note until 0.5 s, then hiss at -72 dB.
    const auto play = [rate] (const Settings& settings)
    {
        StripRig rig (rate, 1, 64, settings);
        auto audio = noise (1, (int) (1.5 * rate), 0.0003f);
        audio.addFrom (0, 0, sine (rate, 1, 0.5, 196.0, -15.0), 0, 0, (int) (0.5 * rate));
        rig.run (audio);
        return audio;
    };

    const auto off = play ({ { "gate_on", 0.0f }, { "gate", -60.0f } }), on = play ({ { "gate_on", 1.0f }, { "gate", -60.0f } }), low = play ({ { "gate_on", 1.0f }, { "gate", -90.0f } });
    check (rmsDb (off, 1.2, 1.5, rate) > -80.0, "gate off lets hiss through" + at (rate));
    check (rmsDb (on, 1.2, 1.5, rate) < -120.0, "gate silences hiss, " + juce::String (rmsDb (on, 1.2, 1.5, rate), 1) + " dB" + at (rate));
    checkNear (rmsDb (on, 0.1, 0.5, rate), rmsDb (off, 0.1, 0.5, rate), 0.01, "gate leaves the note alone" + at (rate));
    checkNear (rmsDb (low, 1.2, 1.5, rate), rmsDb (off, 1.2, 1.5, rate), 0.1, "a low threshold lets hiss through" + at (rate));
}

/** Notes with a few harmonics each, all sounding on. */
Buffer notes (double rate, int channels, double seconds, const std::vector<double>& hertz)
{
    Buffer sum (channels, (int) (rate * seconds));
    sum.clear();

    for (const auto hz : hertz)
        for (int harmonic = 1; harmonic <= 6; ++harmonic)
        {
            const auto partial = sine (rate, channels, seconds, hz * harmonic, -20.0 - 6.0 * harmonic);
            for (int ch = 0; ch < channels; ++ch)
                sum.addFrom (ch, 0, partial, ch, 0, sum.getNumSamples());
        }

    return sum;
}

/** What is left of the last second after taking out the notes, in dB below all of it. */
double strangeSound (const Buffer& audio, double rate, const std::vector<double>& hertz)
{
    const auto length = (int) rate, start = audio.getNumSamples() - length;
    auto wanted = 0.0, all = 0.0;

    const auto window = [length] (int i) { return 1.0 - std::cos (juce::MathConstants<double>::twoPi * i / length); };

    for (int i = 0; i < length; ++i)
        all += juce::square (audio.getSample (0, start + i) * window (i));

    // A window of a second is 4 Hz wide, and notes do not fall on whole Hz.
    std::vector<int> bins;
    for (const auto hz : hertz)
        for (int harmonic = 1; harmonic <= 6; ++harmonic)
            for (int offset = -3; offset <= 3; ++offset)
                if (const auto bin = juce::roundToInt (hz * harmonic) + offset; std::find (bins.begin(), bins.end(), bin) == bins.end())
                    bins.push_back (bin);

    for (const auto bin : bins)
    {
        std::complex<double> sum, turn = std::polar (1.0, juce::MathConstants<double>::twoPi * bin / length), at = 1.0;

        for (int i = 0; i < length; ++i, at *= turn)
            sum += at * (double) audio.getSample (0, start + i) * window (i);

        wanted += 2.0 * std::norm (sum) / length;
    }

    return 10.0 * std::log10 (juce::jmax (1.0e-9, 1.0 - wanted / all));
}

void transposer (double rate)
{
    // Every step hits the note, from a low B of a bass to high up the neck.
    auto worst = 0.0;

    for (int st = -12; st <= 12; ++st)
    {
        for (const auto hz : { 61.74, 82.41, 220.0, 659.26 })
        {
            StripRig rig (rate, 1, 256, { { "transpose", (float) st } });
            auto audio = notes (rate, 1, 0.6, { hz });
            rig.run (audio);
            barulheira::dsp::PitchDetector detector;
            detector.prepare (rate);
            detector.push (audio.getReadPointer (0), audio.getNumSamples());
            const auto pitch = detector.detect();
            const auto cents = pitch ? 1200.0 * std::log2 (pitch->hz / (hz * std::exp2 (st / 12.0))) : 9999.0;
            worst = juce::jmax (worst, std::abs (cents));
            check (std::abs (cents) < 5.0, juce::String (hz) + " Hz moved by " + juce::String (st) + " semitones is off by " + juce::String (cents, 2) + " cents" + at (rate));
            checkNear (rmsDb (audio, 0.2, 0.6, rate), rmsDb (notes (rate, 1, 0.6, { hz }), 0.2, 0.6, rate), 1.0, "and as loud as before" + at (rate));
        }
    }

    std::cout << "transpose: largest error " << juce::String (worst, 2) << " cents" << at (rate) << std::endl;

    // Chords stay chords.
    for (const auto& [name, chord, limitDb] : { std::tuple { "low B of a bass", std::vector { 30.87 }, -30.0 }, { "power chord", std::vector { 82.41, 123.47, 164.81 }, -25.0 },
                                                { "E major", std::vector { 82.41, 123.47, 164.81, 207.65, 246.94, 329.63 }, -20.0 } })
    {
        for (const auto st : { -12, -5, -2, -1, 1, 3, 7 })
        {
            auto moved = chord;
            for (auto& hz : moved)
                hz *= std::exp2 (st / 12.0);

            StripRig rig (rate, 1, 256, { { "transpose", (float) st } });
            auto audio = notes (rate, 1, 1.5, chord);
            rig.run (audio);
            const auto db = strangeSound (audio, rate, moved);
            std::cout << "transpose: " << name << ", " << st << " semitones, strange sounds at " << juce::String (db, 1) << " dB" << at (rate) << std::endl;
            check (db < limitDb, juce::String (name) + " moved by " + juce::String (st) + " stays clean: " + juce::String (db, 1) + " dB" + at (rate));
        }
    }

    // How late a swell comes.
    for (const auto st : { -12, -5, -2, 2, 5, 12 })
    {
        StripRig rig (rate, 1, 256, { { "transpose", (float) st } });
        auto audio = sine (rate, 1, 0.6, 196.0, -12.0);
        const auto centre = [rate] (const Buffer& b)
        {
            auto sum = 0.0, moment = 0.0;
            for (int i = 0; i < b.getNumSamples(); ++i)
            {
                const auto power = juce::square ((double) b.getSample (0, i));
                sum += power;
                moment += power * i;
            }
            return 1000.0 * moment / sum / rate;
        };

        for (int i = 0; i < audio.getNumSamples(); ++i)
            audio.setSample (0, i, audio.getSample (0, i) * (float) std::exp (-0.5 * juce::square ((i / rate - 0.3) / 0.04)));

        const auto before = centre (audio);
        rig.run (audio);
        const auto delay = centre (audio) - before;
        std::cout << "transpose: " << st << " semitones, delay " << juce::String (delay, 1) << " ms" << at (rate) << std::endl;
        check (delay > 1.0 && delay < 22.0, "short delay at " + juce::String (st) + ": " + juce::String (delay, 1) + " ms" + at (rate));
    }

    // Zero is the plugin without it. The DAW hears of the delay, and gets it back.
    StripRig rig (rate, 2, 100, { { "mono", 0.0f }, { "transpose", -3.0f } });
    const auto input = noise (2, 40000 / 100 * 100, 0.3f);
    auto audio = input;
    const auto late = juce::roundToInt (barulheira::dsp::Transposer::averageDelay * rate);
    check (rig.plugin.getLatencySamples() == late, "tells the DAW about its delay" + at (rate));
    rig.run (audio, 0, 20000);
    rig.apply ({ { "transpose", 0.0f } });
    check (rig.plugin.getLatencySamples() == 0, "which is gone at zero" + at (rate));
    rig.run (audio, 20000);
    const auto same = 20000 + (int) (0.02 * rate), rest = audio.getNumSamples() - same;
    check (maxDifference (Buffer (audio.getArrayOfWritePointers(), 2, same, rest), Buffer (const_cast<float**> (input.getArrayOfReadPointers()), 2, same, rest)) <= 1.0e-7, "zero changes nothing" + at (rate));

    // The bypass of the DAW is as late as it was told.
    StripRig bypassed (rate, 2, 100, { { "mono", 0.0f }, { "transpose", -3.0f }, { "bypass", 1.0f } });
    audio = input;
    bypassed.run (audio);
    const auto length = audio.getNumSamples() - late;
    check (maxDifference (Buffer (audio.getArrayOfWritePointers(), 2, late, length), Buffer (const_cast<float**> (input.getArrayOfReadPointers()), 2, 0, length)) <= 0.0, "bypass is on time" + at (rate));

    // Both sides jump together.
    StripRig mono (rate, 2, 128, { { "mono", 1.0f }, { "transpose", 5.0f } });
    audio = notes (rate, 2, 0.5, { 110.0, 164.81 });
    mono.run (audio);
    check (maxDifference (Buffer (audio.getArrayOfWritePointers(), 1, audio.getNumSamples()), Buffer (audio.getArrayOfWritePointers() + 1, 1, audio.getNumSamples())) <= 0.0, "mono stays mono" + at (rate));

    StripRig opposite (rate, 2, 128, { { "mono", 0.0f }, { "transpose", -5.0f } });
    audio = notes (rate, 2, 1.5, { 110.0 });
    audio.applyGain (1, 0, audio.getNumSamples(), -1.0f);
    opposite.run (audio);
    check (strangeSound (audio, rate, { 110.0 * std::exp2 (-5 / 12.0) }) < -25.0, "works for opposite sides too" + at (rate));

    // Turning the knob while a note sounds
    StripRig turned (rate, 1, 64, { { "transpose", 0.0f } });
    audio = sine (rate, 1, 1.8, 110.0, -12.0);
    const auto part = audio.getNumSamples() / 9 / 64 * 64;
    auto from = 0;

    for (const auto st : { 0, -2, -12, 0, 7, 12, -12, 1, 0 })
    {
        turned.apply ({ { "transpose", (float) st } });
        turned.run (audio, from, from + part);
        from += part;
    }

    const auto steepest = juce::MathConstants<double>::twoPi * 220.0 / rate * 0.251;
    check (maxStep (audio, 1, from) < 1.3 * steepest + 0.3 / (0.006 * rate), "turning it does not click" + at (rate));

    // Text, as a DAW shows it
    auto& parameter = turned.parameter ("transpose");
    check (parameter.getText (parameter.convertTo0to1 (3.0f), 32) == "+3" && parameter.getText (parameter.convertTo0to1 (-12.0f), 32) == "-12" && parameter.getText (parameter.convertTo0to1 (0.0f), 32) == "0", "shows whole semitones");
    check (juce::approximatelyEqual (parameter.convertFrom0to1 (parameter.getValueForText ("-5")), -5.0f), "and understands them");

    const Settings most { { "mono", 0.0f }, { "transpose", 12.0f } };
    robustness ({}, rate, with (most, { { "input", 24.0f } }));
    robustness ({}, rate, with (most, { { "transpose", -12.0f } }));
    blockSizeIndependence ({}, rate, with (most, { { "transpose", -5.0f }, { "amp1_on", 0.0f }, { "aperto_on", 0.0f } }), 1.0e-6);
}

void transposerCost (double)
{
    processingCost ({}, "transposing, with pedals off", { { "mono", 0.0f }, { "aperto_on", 0.0f }, { "amp1_on", 0.0f }, { "transpose", -5.0f } }, 2.5);
}

/** While the tuner is open the plugin is silent, and the tuner gets every sample of the input. */
void tunerFeed (double rate)
{
    StripRig rig (rate, 2, 128, {});
    auto audio = noise (2, 12800, 0.3f);
    const auto input = audio;
    rig.plugin.tuner.open = true;
    rig.run (audio);
    const auto faded = juce::jmin (6400, (int) (0.011 * rate) + 128);
    check (audio.getMagnitude (faded, 12800 - faded) <= 0.0f, "silent while the tuner is open" + at (rate));

    std::vector<float> heard (20000);
    const auto count = rig.plugin.tuner.pull (heard.data(), (int) heard.size());
    check (count == 12800 && maxDifference (Buffer (std::array { heard.data() }.data(), 1, 12800), Buffer (const_cast<float**> (input.getArrayOfReadPointers()), 1, 12800)) < 1.0e-7,
           "the tuner hears the input" + at (rate));

    rig.plugin.tuner.open = false;
    audio = noise (2, 12800, 0.3f);
    rig.run (audio);
    check (audio.getRMSLevel (0, 6400, 6400) > 0.1f && rig.plugin.tuner.pull (heard.data(), 100) == 0, "sound is back after closing the tuner" + at (rate));
}

void limiter (double rate)
{
    const auto limit = juce::Decibels::decibelsToGain (barulheira::dsp::Limiter::ceilingDb);
    const auto play = [rate] (const Buffer& input, const Settings& settings)
    {
        StripRig rig (rate, 2, 128, with ({ { "limiter", 1.0f }, { "mono", 0.0f } }, settings));
        auto audio = input;
        rig.run (audio);
        return audio;
    };

    // What is not too loud passes as it is.
    const auto quiet = noise (2, (int) rate / 2, 0.85f);
    check (maxDifference (play (quiet, {}), play (quiet, { { "limiter", 0.0f } })) <= 0.0, "the limiter changes nothing below its level" + at (rate));

    // A burst 20 dB too loud between two quiet parts
    const auto length = (int) (1.8 * rate), from = (int) (0.4 * rate), to = (int) (0.8 * rate);
    auto input = sine (rate, 2, 1.8, 220.0, -20.0);
    for (int i = from; i < to; ++i)
    {
        input.setSample (0, i, 100.0f * input.getSample (0, i));
        input.setSample (1, i, 0.5f * input.getSample (1, i));
    }

    const auto free = play (input, { { "limiter", 0.0f } }), held = play (input, {});
    check (free.getMagnitude (0, length) > 9.0f, "without it nothing is held back" + at (rate));
    check (held.getMagnitude (0, length) < 1.0001f * limit, "nothing gets louder than the limit" + at (rate));

    {
        // The switch that versions 1.1 and 1.2 had
        StripRig old (rate, 2, 128, { { "limiter", 1.0f }, { "mono", 0.0f } });
        old.plugin.params.getParameter ("limiter")->setValueNotifyingHost (0.0f);
        auto audio = input;
        old.run (audio);
        check (maxDifference (audio, held) <= 0.0, "nothing switches it off" + at (rate));
    }

    const auto changed = [&] (double start, double end) { auto worst = 0.0f; for (auto i = (int) (start * rate); i < (int) (end * rate); ++i) worst = juce::jmax (worst, std::abs (held.getSample (1, i) - free.getSample (1, i))); return worst; };
    check (changed (0.0, 0.4) <= 0.0f, "nothing changes before the loud part" + at (rate));

    // Both sides are turned down together, so the picture stays in its place.
    const auto ratio = [&] (const Buffer& b) { return b.getRMSLevel (1, from + (to - from) / 2, 4000) / b.getRMSLevel (0, from + (to - from) / 2, 4000); };
    checkNear (toDb (ratio (held)), toDb (ratio (free)), 0.01, "both sides are turned down alike" + at (rate));

    // Once at its place it does not follow the wave, or a low note would be distorted.
    auto copy = held;
    const auto loud = analyse (Buffer (copy.getArrayOfWritePointers(), 2, to - (int) (0.02 * rate)), rate, 220.0, 0.2);
    check (loud.residualDb < loud.levelDb - 60.0, "a steady loud note stays clean: " + juce::String (loud.residualDb - loud.levelDb, 1) + " dB" + at (rate));

    checkNear (rmsDb (held, 0.82, 0.84, rate, 1), rmsDb (free, 0.82, 0.84, rate, 1) - 21.0, 0.3, "it waits a moment" + at (rate));
    check (rmsDb (held, 1.0, 1.02, rate, 1) > rmsDb (held, 0.82, 0.84, rate, 1) + 6.0, "then lets go" + at (rate));
    checkNear (rmsDb (held, 1.75, 1.79, rate, 1), rmsDb (free, 1.75, 1.79, rate, 1), 0.2, "until all is as before" + at (rate));

    // Off and on again while it works: no jump in the level upwards
    StripRig rig (rate, 1, 64, { { "limiter", 1.0f } });
    auto steady = sine (rate, 1, 0.5, 100.0, 12.0);
    rig.run (steady, 0, (int) (0.25 * rate));
    rig.apply ({ { "limiter", 0.0f } });
    rig.run (steady, (int) (0.25 * rate), steady.getNumSamples());
    auto step = 0.0f;
    for (int i = (int) (0.2 * rate); i < (int) (0.3 * rate); ++i)
        step = juce::jmax (step, std::abs (steady.getSample (0, i) - steady.getSample (0, i - 1)));
    check (step < 1.2f * 4.0f * (float) (juce::MathConstants<double>::twoPi * 100.0 / rate), "switching it off does not click" + at (rate));
}

/** What a project of an older version does not know. */
void oldProjects (double)
{
    const auto saved = []
    {
        barulheira::Plugin plugin (noPresets());
        juce::MemoryBlock data;
        plugin.getStateInformation (data);
        const auto xml = juce::AudioProcessor::getXmlFromBinary (data.getData(), (int) data.getSize());

        for (const auto* id : { "limiter", "amp1_blend", "dezena_gain" })
        {
            auto* child = xml->getChildByAttribute ("id", id);
            check (child != nullptr, "a project keeps " + juce::String (id));
            xml->removeChildElement (child, true);
        }

        juce::MemoryBlock old;
        juce::AudioProcessor::copyXmlToBinary (*xml, old);
        return old;
    }();

    for (const auto inApp : { false, true })
    {
        juce::AudioProcessor::setTypeOfNextNewPlugin (inApp ? juce::AudioProcessor::wrapperType_Standalone : juce::AudioProcessor::wrapperType_VST3);
        barulheira::Plugin plugin (noPresets());
        juce::AudioProcessor::setTypeOfNextNewPlugin (juce::AudioProcessor::wrapperType_Undefined);
        const auto value = [&plugin] (const char* id) { return plugin.params.getRawParameterValue (id)->load(); };
        check (value ("limiter") > 0.5f, "the limiter is on in a new project");

        for (const auto* id : { "amp1_blend", "dezena_gain", "output" })
            plugin.params.getParameter (id)->setValueNotifyingHost (0.8f);

        plugin.setStateInformation (saved.getData(), (int) saved.getSize());
        check (value ("limiter") > 0.5f, "and in one from before it");
        check (value ("amp1_blend") <= 0.0f && std::abs (value ("dezena_gain")) < 1.0e-4f, "what an old project does not know gets its default, not what was there before");
        check (std::abs (value ("output")) < 1.0e-4f, "and the rest is as it was saved");
    }
}

void stripChecks (double rate)
{
    levels (rate);
    monoAndStereo (rate);
    doubler (rate);
    gate (rate);
    limiter (rate);
    tunerFeed (rate);
}

//==============================================================================
void tunerChecks (double rate)
{
    barulheira::dsp::PitchDetector detector;

    // How strong the 1st, 2nd, 3rd... harmonic are. A picked low string often has a weak fundamental.
    const std::vector<std::pair<juce::String, std::vector<double>>> sounds {
        { "pure", { 1.0 } }, { "string", { 1.0, 0.8, 0.5, 0.35, 0.2, 0.1 } }, { "weak fundamental", { 0.15, 1.0, 0.7, 0.5, 0.3 } } };

    auto worst = 0.0;
    juce::Random random (5);

    for (const auto& [sound, harmonics] : sounds)
    {
        for (const auto hz : { 30.87, 41.2, 55.3, 73.42, 82.41, 98.0, 110.9, 146.83, 196.0, 246.94, 329.63, 440.0, 659.26, 880.0, 1046.5, 1318.5 })
        {
            detector.prepare (rate);
            std::vector<float> samples ((size_t) (0.5 * rate));

            for (size_t i = 0; i < samples.size(); ++i)
            {
                const auto t = (double) i / rate;
                auto x = 0.0003 * (random.nextDouble() - 0.5);

                for (size_t h = 0; h < harmonics.size(); ++h)
                    x += 0.1 * harmonics[h] * std::sin (juce::MathConstants<double>::twoPi * hz * (double) (h + 1) * t + (double) h) * std::exp (-2.0 * t);

                samples[i] = (float) x;
            }

            detector.push (samples.data(), (int) samples.size());
            const auto pitch = detector.detect();
            const auto cents = pitch ? 1200.0 * std::log2 (pitch->hz / hz) : 9999.0;
            worst = juce::jmax (worst, std::abs (cents));
            check (std::abs (cents) < 1.0, "tuner finds " + juce::String (hz) + " Hz, " + sound + ", error " + juce::String (cents, 2) + " cents" + at (rate));
        }
    }

    std::cout << "tuner: largest error " << juce::String (worst, 2) << " cents" << at (rate) << std::endl;

    detector.prepare (rate);
    const Buffer silence = noise (1, (int) rate / 2, 0.00005f), hiss = noise (1, (int) rate / 2, 0.1f);
    detector.push (silence.getReadPointer (0), silence.getNumSamples());
    check (! detector.detect(), "tuner shows nothing for silence" + at (rate));
    detector.push (hiss.getReadPointer (0), hiss.getNumSamples());
    check (! detector.detect(), "tuner shows nothing for noise" + at (rate));

    using View = barulheira::TunerView;
    const auto low = View::noteFor (30.8677, 440.0), sharp = View::noteFor (445.0, 440.0), other = View::noteFor (443.0, 443.0);
    check (low.name == "B" && low.octave == 0 && std::abs (low.cents) < 0.1, "30.87 Hz is a low B");
    check (sharp.name == "A" && sharp.octave == 4, "445 Hz is an A");
    checkNear (sharp.cents, 19.56, 0.1, "445 Hz is sharp");
    checkNear (other.cents, 0.0, 0.001, "the reference moves the scale");
}

//==============================================================================
/** A slip in one of the files would otherwise only be a sound that is not what it should be. */
void factoryFiles (barulheira::Plugin& plugin)
{
    for (const auto& file : juce::File (TEST_FOLDER).getSiblingFile ("presets").findChildFiles (juce::File::findFiles, false, "*.json"))
    {
        const auto json = juce::JSON::parse (file);
        check (json["folder"].toString() == file.getFileNameWithoutExtension(), file.getFileName() + " has the name of its folder");

        for (const auto& preset : *json["presets"].getArray())
        {
            const auto name = "factory preset " + preset["name"].toString();
            const auto board = juce::StringArray::fromTokens (preset["board"].toString(), ",", {});
            plugin.setBoard (board, barulheira::AmpRig::ofNewProject());
            check (plugin.getBoard().getOrder() == barulheira::Board::withAmps (board), name + " only has pedals that exist");
            check (board.contains ("amps") == (preset["amps"].size() > 0), name + " has the amps in the row if there are any");

            for (int i = 0; i < preset["amps"].size(); ++i)
            {
                // A rotating speaker is its own cabinet.
                const auto* amp = barulheira::findAmpType (preset["amps"][i]["amp"].toString());
                const auto cab = preset["amps"][i]["cab"].toString();
                check (amp != nullptr && (barulheira::findCabType (cab) != nullptr || (cab.isEmpty() && amp->cab.isEmpty())), name + " has amps and cabinets that exist");
            }

            for (const auto& value : preset["values"].getDynamicObject()->getProperties())
            {
                const auto id = value.name.toString();
                const auto* parameter = plugin.params.getParameter (id);
                check (parameter != nullptr, name + ": there is a knob " + id);
                if (parameter == nullptr)
                    continue;

                const auto& range = parameter->getNormalisableRange();
                check ((float) value.value >= range.start && (float) value.value <= range.end, name + ": " + id + " is in its range");

                // Knobs of what is not there would do nothing.
                const auto owner = id.upToFirstOccurrenceOf ("_", false, false);
                const auto slot = owner == "amp1" ? 0 : owner == "amp2" ? 1 : owner == "amp3" ? 2 : -1;
                if (slot >= 0)
                {
                    const auto rest = id.fromFirstOccurrenceOf ("_", false, false);
                    check (slot < preset["amps"].size() && (! rest.containsChar ('_') || rest.startsWith (preset["amps"][slot]["amp"].toString() + "_")), name + ": " + id + " belongs to an amp of it");
                }
                else if (barulheira::Board::everyPedal().contains (owner))
                    check (board.contains (owner), name + ": " + id + " belongs to a pedal of it");
            }
        }
    }
}

void presetChecks (double)
{
    const auto folder = juce::File::createTempFile ("barulheira-presets");
    const auto elsewhere = juce::File::createTempFile ("barulheira-other");
    folder.createDirectory();
    elsewhere.createDirectory();

    {
        barulheira::Plugin plugin (folder);
        auto& presets = plugin.presets;
        const auto value = [&plugin] (const juce::String& id) { return plugin.params.getRawParameterValue (id)->load(); };
        const auto set = [&plugin] (const juce::String& id, float v)
        {
            auto* p = plugin.params.getParameter (id);
            p->setValueNotifyingHost (p->convertTo0to1 (v));
        };
        const auto load = [&presets] (const juce::String& name) { return presets.load (*presets.find (name)); };

        // Factory presets
        const auto factory = presets.getEntries();
        check (factory.size() == 303 && factory.front().path() == "Default", "Default and 302 factory presets");
        juce::StringArray names, folders;

        for (const auto& entry : factory)
        {
            names.addIfNotAlreadyThere (entry.name, true);
            folders.addIfNotAlreadyThere (entry.folder);
            check (entry.name == presets.legalName (entry.name) && (entry.folder.isEmpty() || entry.genre.isNotEmpty()), "factory preset " + entry.name + " has a usable name and a genre");
        }

        check (names.size() == (int) factory.size(), "every name is there once");
        check (folders.joinIntoString (",") == ",Clean,Dirty,Rhythm,Heavy,Lead,Ambient,Weird,Classic,Bass,Pedals Only", "the folders have their order: " + folders.joinIntoString (","));
        factoryFiles (plugin);

        for (const auto& entry : factory)
        {
            check (presets.load (entry).wasOk() && ! presets.isModified() && presets.getCurrentName() == entry.name, "factory preset " + entry.name + " loads");
            check (! plugin.getBoard().getOrder().isEmpty(), "factory preset " + entry.name + " has pedals");
            check (presets.save (entry.name, true).failed() && presets.remove (entry).failed(), "factory preset " + entry.name + " is protected");
        }

        // Save, change, load
        load ("Default");
        set ("pelo_sustain", 91.0f);
        set ("input", 7.0f);
        set ("mono", 0.0f);
        check (presets.isModified(), "a turned knob marks the preset as changed");
        plugin.setBoard ({ "pelo", "aperto" });
        check (presets.save ("  Mein Ton / 1 ", false).wasOk(), "saves");
        const auto name = presets.getCurrentName();
        check (name == "Mein Ton  1" && folder.getChildFile (name + ".barulheira").existsAsFile() && ! presets.isModified(), "saved under a legal file name: " + name);
        check (presets.save (name, false).failed(), "does not overwrite without asking");

        load ("Default");
        checkNear (value ("pelo_sustain"), 60.0, 0.01, "loading another preset resets knobs");
        checkNear (value ("input"), 7.0, 0.01, "presets leave the input level alone");
        check (value ("mono") < 0.5f, "presets leave mono/stereo alone");
        set ("input", -3.0f);
        check (load (name).wasOk(), "loads again");
        checkNear (value ("pelo_sustain"), 91.0, 0.01, "loads the saved knob");
        checkNear (value ("input"), -3.0, 0.01, "loading leaves the input level alone");
        check (plugin.getBoard().getOrder() == juce::StringArray { "pelo", "aperto" }, "loads the saved order");
        plugin.setBoard ({ "pelo" });
        check (presets.isModified(), "a changed board marks the preset as changed");

        // Amps are part of a preset, and an old one has none
        using barulheira::AmpRig;
        load ("Default");
        check (plugin.getAmps().get() == AmpRig::ofNewProject(), "Default has one amp");
        plugin.setAmp (1, "marechal_800_2203");
        check (presets.isModified(), "another amp marks the preset as changed");
        set ("amp2_marechal_800_2203_gain", 12.0f);
        const auto two = plugin.getAmps().get();
        check (presets.save ("Two Amps", false).wasOk() && ! presets.isModified(), "saves amps");
        load ("Brute Riff");
        check (plugin.getAmps().isEmpty(), "a preset without amps takes them away");
        check (load ("Two Amps").wasOk() && plugin.getAmps().get() == two && ! presets.isModified(), "loads amps");
        checkNear (value ("amp2_marechal_800_2203_gain"), 12.0, 0.01, "with their knobs");

        // With two amps, mono or stereo is part of the sound.
        check (value ("mono") < 0.5f, "and stereo, as it was saved");
        check (juce::approximatelyEqual (value ("amp1_pan"), -100.0f) && juce::approximatelyEqual (value ("amp2_pan"), 100.0f), "and Pan");
        set ("mono", 1.0f);
        check (presets.isModified(), "mono marks a preset with two amps as changed");
        load ("Two Storms");
        check (value ("mono") < 0.5f && ! presets.isModified(), "a preset with two amps side by side switches to stereo");
        load ("Two Amps");
        plugin.setCab (1, {});
        check (presets.isModified(), "another cabinet marks the preset as changed");

        // An impulse response stays where it is. The preset only knows the way to it.
        const auto sound = elsewhere.getChildFile ("My Cab.wav");
        juce::File (TEST_FOLDER).getChildFile ("spice/marechal_800_2203_clean.wav").copyFileTo (sound);
        check (plugin.loadCabFile (1, sound).wasOk() && presets.save ("With File", false).wasOk(), "saves a preset with a file");
        check (folder.getChildFile ("With File.barulheira").getSize() < sound.getSize(), "without the sound of the file");
        load ("Default");
        check (load ("With File").wasOk() && plugin.getAmps().get()[1].getPath() == sound.getFullPathName(), "finds the file again");
        load ("Default");
        sound.deleteFile();
        const auto result = load ("With File");
        check (result.failed() && result.getErrorMessage().contains ("My Cab.wav") && plugin.getAmps().get()[1].cab == "v30_4x12", "tells when it is gone, and takes the usual cabinet");
        for (const auto* gone : { "Two Amps", "With File" })
            presets.remove (*presets.find (gone));

        // A project remembers its preset
        juce::MemoryBlock state;
        load (name);
        plugin.getStateInformation (state);
        barulheira::Plugin again (folder);
        again.setStateInformation (state.getData(), (int) state.getSize());
        check (again.presets.getCurrentName() == name && ! again.presets.isModified(), "a project knows its preset");

        // Folders
        check (presets.getFolders().isEmpty() && presets.createFolder (" Live / Set. ").wasOk() && presets.getFolders() == juce::StringArray { "Live  Set" }, "makes a folder with a legal name");
        check (presets.createFolder ("live  set").failed() && presets.createFolder ("..").failed() && presets.createFolder (" ").failed(), "refuses a folder that exists, and names that are none");
        presets.createFolder ("Another");
        check (presets.getFolders() == juce::StringArray { "Another", "Live  Set" }, "folders are in alphabetical order");
        load ("Default");
        set ("pelo_sustain", 12.0f);
        check (presets.save (name, false, "Live  Set").wasOk() && presets.getCurrentPath() == "Live  Set/" + name && presets.getCurrentName() == name && presets.getCurrentFolder() == "Live  Set", "the same name can be in another folder");
        check (presets.save (name, false, "Live  Set").failed() && presets.save ("Jazz Club Corner", true, "Live  Set").failed(), "but not twice in one, and not that of a factory preset");
        load (name);
        checkNear (value ("pelo_sustain"), 91.0, 0.01, "the name alone finds the one without a folder");
        load ("Live  Set/" + name);
        checkNear (value ("pelo_sustain"), 12.0, 0.01, "with the folder it finds the other");
        plugin.getStateInformation (state);
        again.setStateInformation (state.getData(), (int) state.getSize());
        check (again.presets.getCurrentPath() == "Live  Set/" + name && ! again.presets.isModified(), "a project knows the folder of its preset");
        check (presets.move (*presets.getCurrent(), {}).failed(), "does not move a preset over another");
        check (presets.move (*presets.getCurrent(), "Another").wasOk() && presets.getCurrentPath() == "Another/" + name && ! presets.isModified() && presets.find ("Another/" + name), "moves a preset");
        check (presets.move (*presets.find ("Glass Clean"), "Another").failed(), "a factory preset stays where it is");
        const auto all = presets.getEntries();
        check (all.back().path() == "Another/" + name && all[all.size() - 2].path() == name, "folders come last");
        check (presets.removeFolder ("Another").wasOk() && ! presets.getCurrent() && presets.isModified() && ! folder.getChildFile ("Another").exists(), "removes a folder with its presets");
        check (presets.removeFolder ("..").failed() && presets.removeFolder ("Clean").failed() && presets.removeFolder ({}).failed() && folder.isDirectory(), "only removes folders of its own");
        check (presets.removeFolder ("Live  Set").wasOk() && presets.getFolders().isEmpty(), "removes an empty folder");

        // Favourites
        const auto isFavourite = [&presets] (const juce::String& path) { return presets.find (path)->isFavourite; };
        presets.createFolder ("Live");
        load ("Default");
        presets.save ("Opener", false, "Live");
        load ("Default");
        check (presets.getCurrentFolder().isEmpty() && presets.getCurrentName() == "Default", "a preset without a folder has none");
        check (presets.getFavourites().isEmpty() && ! isFavourite ("Heavy/Djent Machine"), "no favourites at first");
        check (presets.setFavourite (*presets.find ("Heavy/Djent Machine"), true).wasOk() && presets.setFavourite (*presets.find ("Live/Opener"), true).wasOk(), "stores favourites");
        presets.setFavourite (*presets.find ("Live/Opener"), true);
        check (presets.getFavourites() == juce::StringArray { "Heavy/Djent Machine", "Live/Opener" } && isFavourite ("Live/Opener") && ! isFavourite ("Default"), "each of them once");
        check (barulheira::Plugin (folder).presets.find ("Live/Opener")->isFavourite, "another plugin knows them");
        presets.move (*presets.find ("Live/Opener"), {});
        check (isFavourite ("Opener") && presets.getFavourites().size() == 2, "a favourite can move");
        presets.move (*presets.find ("Opener"), "Live");
        presets.removeFolder ("Live");
        check (presets.getFavourites() == juce::StringArray { "Heavy/Djent Machine" }, "a folder takes its favourites with it");
        presets.save ("Opener", false);
        presets.setFavourite (*presets.find ("Opener"), true);
        presets.remove (*presets.find ("Opener"));
        presets.setFavourite (*presets.find ("Heavy/Djent Machine"), false);
        check (presets.getFavourites().isEmpty() && ! isFavourite ("Heavy/Djent Machine"), "takes favourites back");
        check (presets.find ("Glass Clean")->amps == "Fenda Dupla", "knows the amps of a factory preset: " + presets.find ("Glass Clean")->amps);

        // Browsing goes round
        const auto count = (int) presets.getEntries().size();
        load ("Default");
        presets.step (-1);
        check (presets.getCurrentName() == name, "back from the first goes to the last");
        for (int i = 0; i < count; ++i)
            presets.step (1);
        check (presets.getCurrentName() == name, "stepping through all comes back");

        // Files from others
        const auto write = [&elsewhere] (const juce::String& fileName, const juce::String& text) { auto f = elsewhere.getChildFile (fileName); f.replaceWithText (text); return f; };
        check (presets.exportTo (elsewhere.getChildFile ("Shared")).wasOk() && elsewhere.getChildFile ("Shared.barulheira").existsAsFile(), "exports");
        load ("Default");
        check (presets.import (elsewhere.getChildFile ("Shared.barulheira")).wasOk() && presets.getCurrentName() == "Shared", "imports");
        checkNear (value ("pelo_sustain"), 91.0, 0.01, "imported preset sounds the same");
        check (presets.import (elsewhere.getChildFile ("Shared.barulheira")).wasOk() && presets.getCurrentName() == "Shared imported", "a second import gets its own name");

        check (presets.import (write ("Future.barulheira", "<BarulheiraPreset board='flanger,pelo'><Value id='pelo_tone' value='33'/><Value id='flanger_x' value='1'/>"
                                                           "<Value id='pelo_blend' value='nan'/><Value id='pelo_volume' value='99999'/></BarulheiraPreset>")).wasOk(), "loads a preset with an unknown pedal");
        check (plugin.getBoard().getOrder() == juce::StringArray { "pelo" }, "leaves the unknown pedal out");
        checkNear (value ("pelo_tone"), 33.0, 0.01, "keeps the known values");
        checkNear (value ("pelo_blend"), 100.0, 0.01, "ignores what is not a number");
        checkNear (value ("pelo_volume"), 100.0, 0.01, "limits values to the knob's range");

        check (presets.import (write ("Old.barulheira", "<BarulheiraPreset board='hairy'><Value id='hairy_tone' value='21'/></BarulheiraPreset>")).wasOk(), "loads a preset from before Pelo had its name");
        check (plugin.getBoard().getOrder() == juce::StringArray { "pelo" }, "puts Pelo on the board");
        checkNear (value ("pelo_tone"), 21.0, 0.01, "keeps its knobs");

        const auto before = value ("pelo_tone");
        const auto current = presets.getCurrentName();
        for (const auto* text : { "", "hello", "<Other/>", "<BarulheiraPreset board='aperto'><Value" })
            check (presets.import (write ("Broken.barulheira", text)).failed(), "refuses a damaged file");
        check (juce::exactlyEqual (before, value ("pelo_tone")) && presets.getCurrentName() == current && ! presets.find ("Broken"), "a damaged file changes nothing");
        check (presets.import (elsewhere.getChildFile ("missing.barulheira")).failed(), "refuses a missing file");

        // Deleted by hand while the plugin runs
        load (name);
        folder.getChildFile (name + ".barulheira").deleteFile();
        check (! presets.find (name) && presets.step (1).wasOk(), "survives a preset deleted by hand");
    }

    folder.deleteRecursively();
    elsewhere.deleteRecursively();
}

//==============================================================================
/** Undo, redo, and comparing two sounds. */
void historyChecks (double)
{
    using barulheira::AmpRig;
    barulheira::Plugin plugin (noPresets());
    auto& history = plugin.history;
    const auto parameter = [&plugin] (const juce::String& id) { return plugin.params.getParameter (id); };
    const auto value = [&plugin] (const juce::String& id) { return plugin.params.getRawParameterValue (id)->load(); };
    const auto turn = [&] (const juce::String& id, float v) { barulheira::turn (*parameter (id), parameter (id)->convertTo0to1 (v)); };
    const auto act = [&] (const juce::String& id, float v) { turn (id, v); history.update(); };

    /** Everything that can be heard, and the name of the preset. */
    const auto everything = [&plugin]
    {
        juce::String text = plugin.getBoard().getOrder().joinIntoString (",") + ";" + plugin.presets.getCurrentPath();
        for (const auto& choice : plugin.getAmps().get())
            text << ";" << choice.amp << "," << choice.cab;
        for (const auto* p : plugin.getParameters())
            text << ";" << juce::String (p->getValue(), 5);
        return text;
    };

    // One control
    history.update();
    check (! history.canUndo() && ! history.canRedo(), "nothing to undo at first");
    history.undo();
    history.redo();
    const auto start = everything();
    const auto tone = value ("pelo_tone");
    act ("pelo_sustain", 91.0f);
    act ("pelo_tone", 12.0f);
    check (history.canUndo() && history.getUndoText() == "Pelo Tone", "names the control: " + history.getUndoText());
    history.undo();
    checkNear (value ("pelo_tone"), tone, 0.01, "undoes the last one");
    checkNear (value ("pelo_sustain"), 91.0, 0.01, "and only that");
    history.undo();
    check (everything() == start && ! history.canUndo() && history.canRedo(), "goes back to the start");
    history.redo();
    checkNear (value ("pelo_sustain"), 91.0, 0.01, "redoes");
    act ("pelo_volume", 5.0f);
    check (! history.canRedo(), "something new ends what could be redone");

    // A wheel makes many small moves, and a drag is one that is held.
    act ("pelo_blend", 40.0f);
    act ("pelo_blend", 50.0f);
    act ("pelo_blend", 60.0f);
    history.undo();
    checkNear (value ("pelo_blend"), parameter ("pelo_blend")->convertFrom0to1 (parameter ("pelo_blend")->getDefaultValue()), 0.01, "quick moves of one control are one step");
    auto* held = parameter ("pelo_sustain");
    held->beginChangeGesture();
    held->setValueNotifyingHost (0.2f);
    history.update();
    held->setValueNotifyingHost (0.3f);
    history.undo();
    checkNear (held->getValue(), 0.3, 0.001, "a control that is held cannot be undone");
    held->endChangeGesture();
    history.undo();
    checkNear (value ("pelo_sustain"), 91.0, 0.01, "once let go it can, in one step");

    // The DAW moves controls too.
    act ("pelo_tone", 77.0f);
    parameter ("pelo_volume")->setValueNotifyingHost (0.9f);
    history.update();
    check (history.getUndoText() == "Pelo Tone", "what the DAW does is no step");
    history.undo();
    checkNear (parameter ("pelo_volume")->getValue(), 0.9, 0.001, "and stays when something is undone");

    // Many things at once
    const auto before = everything();
    plugin.presets.load (*plugin.presets.find ("Heavy/Djent Machine"));
    history.update();
    const auto loaded = everything();
    check (history.getUndoText() == "load \"Djent Machine\"" && loaded != before, "a preset is one step: " + history.getUndoText());
    history.undo();
    check (everything() == before, "undoing it brings back the board, the amps, every control and the name");
    history.redo();
    check (everything() == loaded && ! plugin.presets.isModified(), "and redoing it the preset");
    plugin.presets.load (*plugin.presets.find ("Default"));
    history.update();
    const auto single = everything();
    plugin.setAmp (1, "voz_30");
    history.update();
    check (value ("mono") < 0.5f && history.getUndoText() == "change of amp or cabinet", "a second amp is one step");
    history.undo();
    check (everything() == single && value ("mono") > 0.5f, "undoing it also brings back mono and Pan");
    plugin.setBoard ({ "pelo", "amps" });
    history.update();
    check (history.getUndoText() == "change of pedals", "so is a change of the board");
    history.undo();
    check (everything() == single, "which comes back too");

    // Two sounds
    check (history.getSide() == 0, "starts with A");
    history.switchSide();
    check (history.getSide() == 1 && everything() == single, "B is a copy at first");
    act ("pelo_sustain", 33.0f);
    turn ("input", 5.0f);
    turn ("limiter", 0.0f);
    plugin.setAmp (0, "voz_30");
    history.update();
    const auto second = everything();
    history.switchSide();
    checkNear (value ("input"), 5.0, 0.01, "the input level stays");
    check (value ("limiter") < 0.5f, "and so does the limiter");
    check (history.getSide() == 0 && plugin.getAmps().get()[0].amp == AmpRig::ofNewProject()[0].amp && std::abs (value ("pelo_sustain") - 33.0f) > 1.0f, "A is as it was");
    history.switchSide();
    check (everything() == second, "and so is B");
    check (history.getUndoText() == "switch to B", "switching can be undone");
    history.undo();
    check (history.getSide() == 0, "back to A");
    act ("mono", 0.0f);
    history.switchSide();
    check (value ("mono") < 0.5f, "mono and stereo are the same for both with one amp each");
    history.copyToOtherSide();
    const auto copied = everything();
    history.switchSide();
    check (everything() == copied, "copies one to the other");

    // What B was at each point comes back with it.
    history.clear();
    history.update();
    check (! history.canUndo() && history.getSide() == 0, "can be cleared");
    act ("pelo_tone", 10.0f);
    history.switchSide();
    act ("pelo_tone", 20.0f);
    history.switchSide();
    act ("pelo_tone", 30.0f);
    history.switchSide();
    for (int i = 0; i < 3; ++i)
        history.undo();
    check (history.getSide() == 1, "three steps back is B");
    checkNear (value ("pelo_tone"), 20.0, 0.01, "as it was");
    history.switchSide();
    checkNear (value ("pelo_tone"), 10.0, 0.01, "and A as it was then");

    // Anything, in any order
    history.clear();
    history.update();
    juce::Random random (7);
    const auto entries = plugin.presets.getEntries();
    std::vector<juce::String> was { everything() + juce::String (history.getSide()) };

    for (int i = 0; i < 120; ++i)
    {
        const auto kind = random.nextInt (6);
        auto* p = parameter (juce::StringArray { "pelo_sustain", "aperto_on", "output", "amp1_level", "mono" }[random.nextInt (5)]);

        if (kind < 2)
            barulheira::turn (*p, p->convertTo0to1 (p->convertFrom0to1 (random.nextFloat())));
        else if (kind == 2)
            plugin.presets.load (entries[(size_t) random.nextInt ((int) entries.size())]);
        else if (kind == 3)
            plugin.setAmp (random.nextInt (2), random.nextInt (4) == 0 ? juce::String() : barulheira::ampTypes()[(size_t) random.nextInt ((int) barulheira::ampTypes().size())].id);
        else if (kind == 4)
            plugin.setBoard ({ "pelo", "amps", "aperto" });
        else
            history.switchSide();

        history.update();

        if (auto now = everything() + juce::String (history.getSide()); now != was.back())
            was.push_back (std::move (now));
    }

    // Quick turns of one control may have become one step, so every state on the way back has to be one of those seen, in order.
    const auto inOrder = [&] (bool back)
    {
        auto at = back ? (int) was.size() - 1 : 0;

        while (back ? history.canUndo() : history.canRedo())
        {
            back ? history.undo() : history.redo();
            const auto now = everything() + juce::String (history.getSide());
            while (juce::isPositiveAndBelow (at, was.size()) && was[(size_t) at] != now)
                at += back ? -1 : 1;
        }

        return at == (back ? 0 : (int) was.size() - 1);
    };
    check (was.size() > 80 && inOrder (true), "goes back through everything that was done");
    check (inOrder (false), "and forward again");

    // A project that is loaded has no past.
    juce::MemoryBlock state;
    plugin.getStateInformation (state);
    plugin.setStateInformation (state.getData(), (int) state.getSize());
    history.update();
    check (! history.canUndo() && ! history.canRedo() && history.getSide() == 0, "a loaded project starts anew");

    for (int i = 0; i < 2 * barulheira::History::maximumSteps + 10; ++i)
        act (i % 2 == 0 ? "pelo_sustain" : "pelo_tone", (float) (i % 90));
    auto steps = 0;
    for (; history.canUndo(); ++steps)
        history.undo();
    check (steps == barulheira::History::maximumSteps, "keeps a limited number of steps: " + juce::String (steps));
}

//==============================================================================
/** Loudness as in ITU-R BS.1770, without its gates. */
double loudnessOf (const Buffer& audio, double rate, int from)
{
    using Coefficients = juce::dsp::IIR::Coefficients<float>;
    auto power = 0.0;

    for (int ch = 0; ch < audio.getNumChannels(); ++ch)
    {
        juce::dsp::IIR::Filter<float> shelf (Coefficients::makeHighShelf (rate, 1681.97f, 0.7072f, juce::Decibels::decibelsToGain (4.0f))), low (Coefficients::makeHighPass (rate, 38.14f, 0.5003f));

        for (int i = 0; i < audio.getNumSamples(); ++i)
        {
            const auto x = low.processSample (shelf.processSample (audio.getSample (ch, i)));
            if (i >= from)
                power += x * x / (audio.getNumSamples() - from);
        }
    }

    return 10.0 * std::log10 (power + 1.0e-12) - 0.69;
}

/** Stepping through the presets should not make anyone jump. */
void presetLevels (const juce::String& folder)
{
    constexpr auto rate = 48000.0;
    const auto guitar = chords();
    barulheira::Plugin plugin (noPresets());
    plugin.setRateAndBufferSizeDetails (rate, 512);
    juce::MidiBuffer midi;

    for (const auto& entry : plugin.presets.getEntries())
    {
        if (entry.folder != folder)
            continue;

        plugin.presets.load (entry);
        plugin.prepareToPlay (rate, 512);
        Buffer audio (2, 4 * 48000);

        for (int ch = 0; ch < 2; ++ch)
            audio.copyFrom (ch, 0, guitar, ch, 0, audio.getNumSamples());

        const auto start = juce::Time::getMillisecondCounterHiRes();

        for (int from = 0; from + 512 <= audio.getNumSamples(); from += 512)
        {
            Buffer block (audio.getArrayOfWritePointers(), 2, from, 512);
            plugin.processBlock (block, midi);
        }

        const auto percent = (juce::Time::getMillisecondCounterHiRes() - start) / 10.0 * rate / audio.getNumSamples();

        const auto loudness = loudnessOf (audio, rate, 48000);
        const auto side = [&] (int ch) { Buffer one (audio.getArrayOfWritePointers() + ch, 1, audio.getNumSamples()); return juce::String (loudnessOf (one, rate, 48000), 1); };
        std::cout << "Preset " << entry.name.paddedRight (' ', 24) << juce::String (loudness, 1) << " LUFS, left " << side (0) << ", right " << side (1)
                  << ", peak " << juce::String (toDb (audio.getMagnitude (0, audio.getNumSamples())), 1) << " dB, " << juce::roundToInt (percent) << "% of a core" << std::endl;
        check (loudness > -25.0 && loudness < -16.0, "preset " + entry.name + " is about as loud as the others: " + juce::String (loudness, 1) + " LUFS");
        check (audio.getMagnitude (0, audio.getNumSamples()) < 0.9f, "preset " + entry.name + " does not clip");
    }
}
}

std::vector<TestGroup> stripTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };
    std::vector<TestGroup> groups { { "Strip", rates, stripChecks }, { "Transpose", rates, transposer }, { "Transpose cost", {}, transposerCost }, { "Tuner", rates, tunerChecks }, { "Presets", {}, presetChecks }, { "Old projects", {}, oldProjects }, { "History", {}, historyChecks } };

    // One for each folder, so they can run at the same time.
    for (const auto* folder : { "", "Clean", "Dirty", "Rhythm", "Heavy", "Lead", "Ambient", "Weird", "Classic", "Bass", "Pedals Only" })
        groups.push_back ({ (juce::String ("Preset levels ") + folder).trim(), {}, [folder] (double) { presetLevels (folder); } });

    return groups;
}
