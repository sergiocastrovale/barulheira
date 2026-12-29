// Cabinets, and the slots that hold them and the amps. Each amp by itself is in AmpCircuitTests.cpp.

#include "CircuitTesting.h"

#include "AmpRig.h"
#include "CabRecordings.h"

#include <numeric>

namespace
{
using barulheira::AmpRig;
using namespace barulheira::dsp;

juce::String at (double rate)       { return " at " + juce::String (rate); }

/** Channels of audio from a sample on. The audio must stay alive. */
Buffer part (const Buffer& b, int channel, int from, int count)
{
    return { const_cast<float**> (b.getArrayOfReadPointers()) + channel, 1, from, count };
}

//==============================================================================
double responseDb (const std::vector<float>& impulse, double rate, double hertz)
{
    std::complex<double> sum;
    for (size_t i = 0; i < impulse.size(); ++i)
        sum += (double) impulse[i] * std::polar (1.0, -juce::MathConstants<double>::twoPi * hertz * (double) i / rate);
    return toDb (std::abs (sum));
}

/** Mean level of a range. A real speaker has narrow peaks and holes, so two single notes say little about its tone. */
double rangeDb (const std::vector<float>& impulse, double rate, double from, double to)
{
    constexpr int steps = 60;
    auto power = 0.0;
    for (int i = 0; i < steps; ++i)
        power += std::pow (10.0, 0.1 * responseDb (impulse, rate, from * std::pow (to / from, (i + 0.5) / steps))) / steps;
    return 10.0 * std::log10 (power);
}

/** Two microphones in front of one cabinet. */
void twoMics (double rate)
{
    // A click through the cabinet alone
    const auto listen = [rate] (const Settings& settings)
    {
        barulheira::Plugin plugin (noPresets());
        auto& params = plugin.params;
        for (const auto& [id, v] : settings)
            params.getParameter ("amp1_" + id)->setValueNotifyingHost (params.getParameter ("amp1_" + id)->convertTo0to1 (v));

        barulheira::Cabinet cabinet (params, "amp1");
        cabinet.set (barulheira::cabTypes().front().id, nullptr);
        cabinet.prepare (rate, 512, 1);
        Buffer click (1, (int) (0.04 * rate));
        click.clear();
        click.setSample (0, 0, 1.0f);
        cabinet.process (click);
        return std::vector<float> (click.getReadPointer (0), click.getReadPointer (0) + click.getNumSamples());
    };
    const auto difference = [] (const std::vector<float>& a, const std::vector<float>& b) { auto worst = 0.0f; for (size_t i = 0; i < a.size(); ++i) worst = juce::jmax (worst, std::abs (a[i] - b[i])); return worst; };

    const Settings first { { "mic", 0.0f }, { "position", 10.0f }, { "distance", 2.0f } }, second { { "mic2", 1.0f }, { "position2", 80.0f }, { "distance2", 12.0f } };
    const Settings swapped { { "mic", 1.0f }, { "position", 80.0f }, { "distance", 12.0f } };
    const auto one = listen (with (first, second)), two = listen (swapped);
    check (difference (one, listen (first)) <= 0.0f, "with Blend at 0 only the first microphone is heard" + at (rate));
    check (difference (two, listen (with (with (first, second), { { "blend", 100.0f } }))) <= 1.0e-7f, "with Blend at 100 only the second" + at (rate));
    check (difference (one, two) > 0.01f, "and they differ" + at (rate));

    // In between it is as loud as ever, lies between both, and has no holes.
    for (const auto blend : { 20.0f, 50.0f, 80.0f })
    {
        const auto both = listen (with (with (first, second), { { "blend", blend } }));
        const auto what = " with Blend at " + juce::String (blend) + at (rate);
        checkNear (toDb (loudnessCorrection (both, rate)), 0.0, 0.1, "as loud as one microphone" + what);

        for (auto hz = 100.0; hz < 8000.0; hz *= 1.3)
        {
            const auto a = responseDb (one, rate, hz), b = responseDb (two, rate, hz), now = responseDb (both, rate, hz);
            check (now > juce::jmin (a, b) - 1.5 && now < juce::jmax (a, b) + 1.5, juce::String (hz, 0) + " Hz lies between both microphones: " + juce::String (a, 1) + ", " + juce::String (b, 1) + ", " + juce::String (now, 1) + what);
        }
    }
}

/** The corrected cabinets against the recordings they follow: the mean of all speakers, in thirds of an octave from 80 Hz on. */
void recordedChecks (double rate)
{
    juce::StringArray lines, seen;
    juce::File (TEST_FOLDER).getChildFile ("cab_targets.txt").readLines (lines);
    lines.removeEmptyStrings();

    for (const auto& line : lines)
    {
        const auto words = juce::StringArray::fromTokens (line, " ", {});
        const auto* cab = barulheira::findCabType (words[0]);
        check (cab != nullptr && words.size() == 26, "a recorded cabinet exists: " + words[0]);
        if (cab == nullptr)
            continue;

        seen.addIfNotAlreadyThere (words[0]);
        const auto impulse = makeImpulse (*cab->model, { (Microphone::Type) words[1].getIntValue(), words[2].getDoubleValue(), words[3].getDoubleValue() }, rate);
        std::vector<double> errors;

        for (int band = 0; band < words.size() - 4; ++band)
        {
            const auto middle = 80.0 * std::exp2 (band / 3.0);
            errors.push_back (rangeDb (impulse, rate, middle * std::exp2 (-1.0 / 6.0), middle * std::exp2 (1.0 / 6.0)) - words[band + 4].getDoubleValue());
        }

        const auto mean = std::accumulate (errors.begin(), errors.end(), 0.0) / (double) errors.size();
        auto square = 0.0;
        for (const auto e : errors)
            square += (e - mean) * (e - mean) / (double) errors.size();

        const auto what = cab->name + ", microphone " + words[1] + " at " + words[2] + ": " + juce::String (std::sqrt (square), 2) + " dB from the recordings" + at (rate);
        std::cout << what << std::endl;
        check (std::sqrt (square) < 1.0, what);
    }

    // What open cabinets have in common follows no recording of its own.
    const auto& common = barulheira::recordings::open_back.front().front();
    for (const auto& cab : barulheira::cabTypes())
        for (const auto& recordings : cab.model->recordings)
        {
            // Or it borrows those of a cabinet that is compared.
            const auto isSame = [&] (const auto& others) { return ! others.empty() && ! recordings.empty() && others.front().decibels == recordings.front().decibels; };
            const auto isBorrowed = [&] (const auto& other) { return seen.contains (other.id) && std::any_of (other.model->recordings.begin(), other.model->recordings.end(), isSame); };
            check (recordings.empty() || seen.contains (cab.id) || recordings.front().decibels == common.decibels
                       || std::any_of (barulheira::cabTypes().begin(), barulheira::cabTypes().end(), isBorrowed), cab.name + " is compared with its recordings");
        }
}

/** Impulse responses from files keep their tone at any sample rate. */
void files (double rate)
{
    for (const auto fileRate : { 44100.0, 48000.0, 88200.0, 96000.0 })
    {
        // Where the click falls between two samples makes a difference to bad ways of changing the rate. A click right at the
        // start is the hardest case, because a good way also needs what would come before it.
        for (const auto place : { 0, 3, 40, 71, 110 })
        {
            auto file = std::make_shared<barulheira::CabFile>();
            file->path = juce::String (place);
            file->sampleRate = fileRate;
            file->samples.assign (2000, 0.0f);
            file->samples[(size_t) place] = 1.0f;
            file->gain = loudnessCorrection (file->samples, fileRate);

            barulheira::Plugin plugin (noPresets());
            barulheira::Cabinet cabinet (plugin.params, "amp1");
            cabinet.set (barulheira::CabFile::cabID, file);
            cabinet.prepare (rate, 8192, 1);
            Buffer click (1, 8192);
            click.clear();
            click.setSample (0, 0, 1.0f);
            cabinet.process (click);
            const std::vector<float> response (click.getReadPointer (0), click.getReadPointer (0) + click.getNumSamples());
            const auto what = " of a file with " + juce::String (fileRate) + " and a click at " + juce::String (place) + at (rate);

            for (const auto hertz : { 200.0, 3000.0, 8000.0, 12000.0, 16000.0 })
                checkNear (responseDb (response, rate, hertz), toDb (file->gain), place < 10 ? 1.5 : 0.2, juce::String (hertz) + " Hz" + what);
        }
    }
}

/** Nobody turns the message loop here, as if a bounce were much faster than real time. */
void automatedMicrophone (double rate)
{
    const auto play = [rate] (bool bounces, float before, float after)
    {
        Rig rig ({}, rate, 2, 256, {});
        rig.plugin.setBoard ({ AmpRig::id }, Rig::ampAt ("amp1_marechal_800_2203", "v30_4x12"));
        auto& position = *rig.plugin.params.getParameter ("amp1_position");
        position.setValueNotifyingHost (before);
        rig.plugin.setNonRealtime (bounces);
        rig.plugin.prepareToPlay (rate, 256);
        auto audio = noise (2, (int) (0.6 * rate), 0.05f);
        const auto moment = audio.getNumSamples() / 3;
        rig.run (audio, 0, moment);
        position.setValueNotifyingHost (after);
        rig.run (audio, moment, audio.getNumSamples());
        return audio;
    };
    const auto late = (int) (0.2 * rate), from = (int) (0.4 * rate);
    const auto moved = play (true, 0.0f, 1.0f), there = play (true, 1.0f, 1.0f), live = play (false, 0.0f, 1.0f);
    const auto level = there.getMagnitude (from, late);
    check (maxDifference (part (moved, 0, from, late - 256), part (there, 0, from, late - 256)) < 1.0e-3 * level, "a bounce follows an automated microphone at once" + at (rate));
    check (maxDifference (part (live, 0, from, late - 256), part (there, 0, from, late - 256)) > 0.05 * level, "which can be heard" + at (rate));
    check (maxStep (moved, (int) (0.19 * rate), (int) (0.26 * rate)) < 1.5 * juce::jmax (maxStep (there, 0, there.getNumSamples()), maxStep (live, 0, live.getNumSamples())), "without a click" + at (rate));
}

/** Against the plain sum, in blocks of any length. */
void convolver (double)
{
    for (const auto& [length, block] : { std::pair (1, 32), { 63, 64 }, { 64, 64 }, { 65, 64 }, { 3000, 128 }, { 3000, 4096 }, { 40000, 32 } })
    {
        const auto sound = noise (2, 6000, 0.5f), response = noise (1, length, 0.1f);
        const std::vector<float> impulse (response.getReadPointer (0), response.getReadPointer (0) + length);
        Convolver convolver (impulse, 2, block);
        auto worst = 0.0;

        for (const auto again : { false, true })
        {
            if (again)
                convolver.reset();

            Buffer audio;
            audio.makeCopyOf (sound);
            juce::Random random (length);

            for (int start = 0; start < audio.getNumSamples();)
            {
                const auto count = juce::jmin (1 + random.nextInt (2 * block), audio.getNumSamples() - start);
                float* const channels[] { audio.getWritePointer (0, start), audio.getWritePointer (1, start) };
                convolver.process (channels, 2, count);
                start += count;
            }

            for (int ch = 0; ch < 2; ++ch)
                for (int i = 0; i < audio.getNumSamples(); i += 7)
                {
                    auto sum = 0.0;
                    for (int k = 0; k <= juce::jmin (i, length - 1); ++k)
                        sum += (double) impulse[(size_t) k] * sound.getSample (ch, i - k);
                    worst = juce::jmax (worst, std::abs (sum - audio.getSample (ch, i)));
                }
        }

        check (worst < 3.0e-6 * std::sqrt ((double) length) + 1.0e-6, "an impulse response of " + juce::String (length) + " samples is right, also after a reset: " + juce::String (toDb (worst), 1) + " dB off");
    }
}

void cabinetChecks (double rate)
{
    automatedMicrophone (rate);
    files (rate);
    twoMics (rate);
    recordedChecks (rate);

    for (const auto& cab : barulheira::cabTypes())
    {
        if (cab.model == nullptr)
            continue;

        // On the axis and from a metre away, the published curve must come back above the notes where the box matters.
        const auto far = makeImpulse (*cab.model, { Microphone::condenser, 0.0, 1.0 }, rate);
        auto alone = *cab.model;
        alone.neighbours.clear();
        alone.openBack.reset();
        alone.inBox = alone.measured;
        alone.recordings = {};
        const auto single = makeImpulse (alone, { Microphone::condenser, 0.0, 1.0 }, rate);
        auto sum = 0.0, worst = 0.0, count = 0.0;
        std::vector<double> errors;

        for (auto hz = 200.0; hz < 4000.0; hz *= 1.05)
        {
            errors.push_back (responseDb (single, rate, hz) - cab.model->speaker.at (hz));
            sum += errors.back();
            ++count;
        }

        for (const auto e : errors)
            worst = juce::jmax (worst, std::abs (e - sum / count));

        std::cout << cab.name << ": largest difference to the published curve " << juce::String (worst, 2) << " dB" << at (rate) << std::endl;
        check (worst < 1.0, cab.name + " follows the curve of its speaker, difference " + juce::String (worst, 2) + " dB" + at (rate));
        check (! far.empty() && std::abs (far[0]) > 0.0f, "sound of " + cab.name + " starts at once" + at (rate));

        // Moving the microphone changes the tone and not the loudness.
        for (const auto type : { Microphone::dynamic, Microphone::ribbon, Microphone::condenser })
        {
            auto before = 1000.0, middle = 0.0;

            for (const auto position : { 0.0, 0.5, 1.0 })
            {
                const auto start = juce::Time::getMillisecondCounterHiRes();
                const auto impulse = makeImpulse (*cab.model, { type, position, 0.025 }, rate);
                const auto took = juce::Time::getMillisecondCounterHiRes() - start;
                checkNear (toDb (loudnessCorrection (impulse, rate)), 0.0, 0.5, cab.name + " is as loud as always, position " + juce::String (position) + at (rate));
                const auto bright = rangeDb (impulse, rate, 2000.0, 5000.0) - rangeDb (impulse, rate, 200.0, 1000.0);
                check (bright < before + 0.3, cab.name + " gets darker towards the edge: " + juce::String (bright, 1) + " dB" + at (rate));
                before = bright;
                if (position <= 0.0)
                    middle = bright;
                if (type == Microphone::dynamic && position > 0.9)
                    std::cout << cab.name << ": calculated in " << juce::String (took, 1) << " ms" << at (rate) << std::endl;
            }

            check (before < middle - 3.0, cab.name + " is clearly darker at the edge, by " + juce::String (middle - before, 1) + " dB" + at (rate));

            const auto bass = [&] (double distance) { const auto i = makeImpulse (*cab.model, { type, 0.4, distance }, rate); return responseDb (i, rate, 90.0) - responseDb (i, rate, 700.0); };
            check (bass (0.01) > bass (0.30) + 2.0, cab.name + " gets more bass close up" + at (rate));
        }
    }
}

//==============================================================================
void slotChecks (double rate)
{
    const auto play = [rate] (const AmpRig::Choices& choices, const Settings& settings, Buffer audio)
    {
        Rig rig ({}, rate, audio.getNumChannels(), 128, with ({ { "mono", 0.0f } }, settings));
        rig.plugin.setBoard ({ AmpRig::id }, choices);
        rig.plugin.prepareToPlay (rate, 128);
        rig.run (audio);
        return audio;
    };

    const auto length = (int) (0.25 * rate);
    const auto input = noise (2, length, 0.05f);
    const juce::String cab ("v30_4x12");
    const auto one = Rig::ampAt ("amp1_marechal_800_2203", cab), second = Rig::ampAt ("amp2_marechal_800_2203", cab);
    const AmpRig::Choices both { one[0], second[1] };
    const auto alone = play (one, {}, input);

    // One amp, in any slot, plays both sides and keeps them apart.
    auto onlyLeft = input;
    onlyLeft.clear (1, 0, length);
    const auto leftAlone = play (one, {}, onlyLeft);
    check (maxDifference (part (leftAlone, 0, 0, length), part (alone, 0, 0, length)) < 2.0e-3 * alone.getMagnitude (0, length)
               && leftAlone.getMagnitude (1, 0, length) < 1.0e-3f * leftAlone.getMagnitude (0, 0, length), "one amp keeps the sides apart" + at (rate));
    check (maxDifference (play (second, {}, input), alone) < 1.0e-6, "it makes no difference which slot it is in" + at (rate));

    // A second amp delays as much as the first, however they are connected.
    const auto latency = [&] (const AmpRig::Choices& choices, float mono)
    {
        Rig rig ({}, rate, 2, 128, { { "mono", mono } });
        rig.plugin.setBoard ({ AmpRig::id }, choices);
        rig.plugin.prepareToPlay (rate, 128);
        return rig.plugin.getLatencySamples();
    };
    const auto late = latency (one, 0.0f);
    std::cout << "one amp delays by " << late << " samples" << at (rate) << std::endl;
    check (late < 0.0005 * rate, "an amp delays by less than half a millisecond: " + juce::String (late) + at (rate));
    check (latency (one, 1.0f) == late && latency (both, 0.0f) == 2 * late && latency (both, 1.0f) == 2 * late, "two amps delay twice as much, in mono and stereo" + at (rate));

    // In stereo the first is on the left and the second on the right, each with its own knobs.
    const Settings quiet { { "amp1_marechal_800_2203_gain", 10.0f } }, loud { { "amp2_marechal_800_2203_gain", 90.0f }, { "amp2_level", -6.0f } }, apart { { "amp1_pan", -100.0f }, { "amp2_pan", 100.0f } };
    const auto firstAlone = play (one, quiet, input), otherAlone = play (second, loud, input), sides = play (both, with (with (quiet, loud), apart), input);
    const auto close = 2.0e-3 * otherAlone.getMagnitude (0, length);
    check (maxDifference (part (sides, 0, late, length - late), part (firstAlone, 0, 0, length - late)) < close, "in stereo the first amp plays the left side" + at (rate));
    check (maxDifference (part (sides, 1, late, length - late), part (otherAlone, 1, 0, length - late)) < close, "in stereo the second amp plays the right side" + at (rate));
    check (maxDifference (part (firstAlone, 0, 0, length), part (otherAlone, 0, 0, length)) > 0.01, "each slot has its own knobs" + at (rate));

    // Pan makes the side quieter that the amp moves away from.
    const auto panned = [&] (const AmpRig::Choices& choices, const Settings& s, std::array<std::array<float, 2>, 2> gains, const Settings& where, const juce::String& what)
    {
        const auto audio = play (choices, with (s, where), input);
        const auto isTwo = AmpRig::count (choices) == 2;
        for (int ch = 0; ch < 2; ++ch)
        {
            auto worst = 0.0f;
            for (int i = late; i < length; ++i)
            {
                // One amp keeps its sides, each of two plays what it hears on one of them.
                const auto wanted = isTwo ? gains[0][(size_t) ch] * firstAlone.getSample (0, i - late) + gains[1][(size_t) ch] * otherAlone.getSample (1, i - late)
                                          : gains[0][(size_t) ch] * firstAlone.getSample (ch, i);
                worst = juce::jmax (worst, std::abs (audio.getSample (ch, i) - wanted));
            }
            check (worst < close, what + ", side " + juce::String (ch) + ", difference " + juce::String (worst, 6) + at (rate));
        }
    };
    panned (one, quiet, { { { 1.0f, 0.4f } } }, { { "amp1_pan", -60.0f } }, "one amp a little to the left");
    panned (one, quiet, { { { 0.0f, 1.0f } } }, { { "amp1_pan", 100.0f }, { "mono", 0.0f } }, "one amp on the right");
    panned (both, with (quiet, loud), { { { 1.0f, 1.0f }, { 1.0f, 1.0f } } }, {}, "two amps in the middle");
    panned (both, with (quiet, loud), { { { 0.75f, 1.0f }, { 1.0f, 0.5f } } }, { { "amp1_pan", 25.0f }, { "amp2_pan", -50.0f } }, "two amps in between");
    check (play (one, { { "mono", 1.0f }, { "amp1_pan", -100.0f } }, input).getMagnitude (1, 0, length) <= 0.0f, "one amp can be panned in mono too" + at (rate));

    // In mono the first, with its cabinet, drives the second. The same as playing what the first makes through the second.
    const auto inMono = [] (const Settings& s) { return with (s, { { "mono", 1.0f } }); };
    const auto chained = play (both, inMono (with (quiet, loud)), input), byHand = play (second, inMono (loud), play (one, inMono (quiet), input));
    check (maxDifference (chained, byHand) < 1.0e-5 && chained.getMagnitude (0, length) > 0.01f, "in mono the first amp drives the second, difference " + juce::String (maxDifference (chained, byHand), 7) + at (rate));
    check (maxDifference (part (chained, 0, 0, length), part (chained, 1, 0, length)) <= 0.0, "in mono both sides are the same" + at (rate));
    check (maxDifference (play (both, inMono (with (with (quiet, loud), apart)), input), chained) <= 0.0, "there Pan does nothing" + at (rate));

    // A third one hears both sides, and plays in the middle of the others.
    const auto third = Rig::ampAt ("amp3_marechal_800_2203", cab);
    const AmpRig::Choices trio { one[0], second[1], third[2] };
    const Settings middle { { "amp3_marechal_800_2203_gain", 50.0f }, { "amp3_level", -3.0f } };
    const auto all = with (with (quiet, loud), middle);
    const auto middleAlone = play (third, middle, input), allSides = play (trio, with (all, apart), input);
    auto farthest = 0.0f;
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 2 * late; i < length; ++i)
            farthest = juce::jmax (farthest, std::abs (allSides.getSample (ch, i) - (ch == 0 ? firstAlone : otherAlone).getSample (ch, i - 2 * late) - middleAlone.getSample (ch, i - 2 * late)));
    check (farthest < close, "in stereo three amps play left, right and in the middle, difference " + juce::String (farthest, 6) + at (rate));
    check (latency (trio, 0.0f) == 3 * late && latency (trio, 1.0f) == 3 * late, "three amps delay three times as much" + at (rate));
    const auto rowOfThree = play (trio, inMono (all), input), rowByHand = play (third, inMono (middle), chained);
    check (maxDifference (rowOfThree, rowByHand) < 1.0e-5 && rowOfThree.getMagnitude (0, length) > 0.01f, "in mono the second amp drives the third, difference " + juce::String (maxDifference (rowOfThree, rowByHand), 7) + at (rate));
    const AmpRig::Choices ends { one[0], {}, third[2] };
    const auto withGap = play (ends, with (with (quiet, middle), { { "amp1_pan", -100.0f }, { "amp3_pan", 100.0f } }), input);
    check (maxDifference (part (withGap, 1, late, length - late), part (middleAlone, 1, 0, length - late)) < close, "with an empty slot between them, the last of two hears the right side" + at (rate));

    // On a mono track there are no sides.
    Buffer single (1, length);
    single.copyFrom (0, 0, input, 0, 0, length);
    check (maxDifference (play (both, with (with (quiet, loud), apart), single), part (chained, 0, 0, length)) < 1.0e-5, "on a mono track they are in a row too" + at (rate));

    // An amp that is off counts as not there.
    for (const auto mono : { 0.0f, 1.0f })
    {
        const auto kind = juce::String (mono > 0.0f ? " in mono" : " in stereo") + at (rate);
        const Settings base { { "mono", mono } };
        const auto withoutSecond = play (both, with (base, { { "amp2_on", 0.0f } }), input), withoutFirst = play (both, with (base, { { "amp1_on", 0.0f } }), input);
        const auto expected = play (one, base, input);

        for (int ch = 0; ch < 2; ++ch)
            check (maxDifference (part (withoutSecond, ch, late, length - late), part (expected, ch, 0, length - late)) < 1.0e-6
                       && maxDifference (part (withoutFirst, ch, late, length - late), part (expected, ch, 0, length - late)) < 1.0e-6, "with one of two amps off, the other plays both sides" + kind);

        const auto passed = play (both, with (base, { { "amp1_on", 0.0f }, { "amp2_on", 0.0f } }), input);
        check (maxDifference (part (passed, 0, 2 * late, length - 2 * late), part (input, 0, 0, length - 2 * late)) < 1.0e-6, "with every amp off the signal passes, delayed as reported" + kind);
    }

    // An impulse response from a file: exactly that, and not a sample late.
    const auto file = juce::File::createTempFile (".wav");
    const auto writeWav = [&file] (const Buffer& samples, double fileRate)
    {
        file.deleteFile();
        std::unique_ptr<juce::OutputStream> stream = std::make_unique<juce::FileOutputStream> (file);
        const auto writer = juce::WavAudioFormat().createWriterFor (stream, juce::AudioFormatWriterOptions{}.withSampleRate (fileRate).withNumChannels (samples.getNumChannels()).withBitsPerSample (32)
                                                                                                                .withSampleFormat (juce::AudioFormatWriterOptions::SampleFormat::floatingPoint));
        return writer != nullptr && writer->writeFromAudioSampleBuffer (samples, 0, samples.getNumSamples());
    };

    Buffer response (2, 300);
    response.clear();
    response.setSample (0, 0, 0.2f);
    response.setSample (0, 7, -0.1f);
    response.setSample (1, 3, 1.0f);                // the second channel does not count
    check (writeWav (response, rate), "writes a test file");
    auto loaded = one;
    juce::String why;
    loaded[0].cab = barulheira::CabFile::cabID;
    loaded[0].file = barulheira::CabFile::read (file, why);
    check (loaded[0].file != nullptr, "reads an impulse response, " + why);
    auto bare = one;
    bare[0].cab.clear();
    const auto dry = play (bare, {}, input), wet = play (loaded, {}, input);
    const auto scale = (float) loudnessCorrection ([&] { std::vector<float> v (300); v[0] = 0.2f; v[7] = -0.1f; return v; }(), rate);
    auto worst = 0.0f;
    for (int i = 0; i < length; ++i)
        worst = juce::jmax (worst, std::abs (wet.getSample (0, i) - scale * (0.2f * dry.getSample (0, i) - (i >= 7 ? 0.1f * dry.getSample (0, i - 7) : 0.0f))));
    check (worst < 1.0e-5f, "a loaded impulse response is applied exactly and without delay, difference " + juce::String (worst, 7) + at (rate));

    // A file made at another sample rate must sound the same.
    const auto& model = *barulheira::findCabType (cab)->model;
    const auto other = rate > 60000.0 ? 48000.0 : 96000.0;
    const auto impulse = makeImpulse (model, {}, other);
    writeWav (Buffer (std::array { const_cast<float*> (impulse.data()) }.data(), 1, (int) impulse.size()), other);
    loaded[0].file = barulheira::CabFile::read (file, why);
    const auto low = sine (rate, 2, 0.4, 700.0, -50.0);
    const auto own = play (one, {}, low), foreign = play (loaded, {}, low);
    checkNear (analyse (foreign, rate, 700.0, 0.2).levelDb, analyse (own, rate, 700.0, 0.2).levelDb, 0.5, "a file made at " + juce::String (other) + " Hz is as loud" + at (rate));
    file.deleteFile();

    // Filters
    const auto level = [&] (double hz, const Settings& s) { return analyse (play (bare, s, sine (rate, 2, 0.4, hz, -50.0)), rate, hz, 0.2).levelDb; };
    checkNear (level (100.0, { { "amp1_lowcut", 200.0f } }) - level (100.0, {}), -12.3, 0.5, "low cut" + at (rate));
    checkNear (level (8000.0, { { "amp1_highcut", 4000.0f } }) - level (8000.0, {}), -12.3, rate < 50000.0 ? 6.0 : 1.5, "high cut" + at (rate));
}

//==============================================================================
/** A second amp of the same kind starts as a copy of the first. */
void twins()
{
    barulheira::Plugin plugin (noPresets());
    const auto value = [&plugin] (const juce::String& id) { return plugin.params.getRawParameterValue (id)->load(); };
    const auto set = [&plugin] (const juce::String& id, float to) { auto& p = *plugin.params.getParameter (id); p.setValueNotifyingHost (p.convertTo0to1 (to)); };
    const Settings changed { { "marechal_800_2203_gain", 33.0f }, { "marechal_800_2203_low", 1.0f }, { "level", -4.0f }, { "mic", 2.0f }, { "position", 71.0f }, { "distance", 12.0f }, { "lowcut", 90.0f }, { "highcut", 5000.0f }, { "mic2", 0.0f }, { "position2", 12.0f }, { "distance2", 9.0f }, { "blend", 35.0f } };

    for (const auto& [id, v] : changed)
        set ("amp1_" + id, v);
    set ("mono", 1.0f);
    set ("amp1_pan", 30.0f);
    set ("amp1_fenda_dupla_volume", 11.0f);
    set ("amp2_fenda_dupla_volume", 77.0f);
    check (plugin.loadCabFile (0, juce::File (TEST_FOLDER).getChildFile ("spice/marechal_800_2203_clean.wav")).wasOk(), "a sound file in the first slot");

    // Another one first: its knobs stay as they are.
    plugin.setAmp (1, "fenda_dupla");
    checkNear (value ("amp2_fenda_dupla_volume"), 77.0, 0.01, "another kind of amp keeps its own knobs");
    checkNear (value ("amp2_level"), 0.0, 0.01, "and its level");
    const auto isApart = [&value] { return juce::approximatelyEqual (value ("amp1_pan"), -100.0f) && juce::approximatelyEqual (value ("amp2_pan"), 100.0f); };
    check (value ("mono") < 0.5f && isApart(), "a second amp turns on stereo, the first goes left and the second right");

    plugin.setAmp (1, "marechal_800_2203");
    for (const auto& [id, v] : changed)
        checkNear (value ("amp2_" + id), value ("amp1_" + id), 1.0e-6, "the second of the same kind copies " + id);
    checkNear (value ("amp2_fenda_dupla_volume"), 77.0, 0.01, "and nothing of other amps");
    const auto& amps = plugin.getAmps().get();
    check (amps[1] == amps[0] && amps[1].file != nullptr, "it copies the cabinet with its sound file");

    check (isApart(), "but not where it plays");
    set ("mono", 1.0f);
    set ("amp2_pan", 20.0f);
    plugin.setAmp (1, "fenda_dupla");
    plugin.setAmp (1, "marechal_800_2203");
    check (value ("mono") > 0.5f && juce::approximatelyEqual (value ("amp2_pan"), 20.0f), "changing one of two amps leaves mono and Pan alone");

    // From then on they are two.
    set ("amp2_marechal_800_2203_gain", 80.0f);
    plugin.setAmp (1, "marechal_800_2203");
    checkNear (value ("amp1_marechal_800_2203_gain"), 33.0, 0.01, "a knob of the second leaves the first alone");
    checkNear (value ("amp2_marechal_800_2203_gain"), 80.0, 0.01, "choosing the same amp again changes nothing");

    // A third one
    set ("amp1_pan", -70.0f);
    set ("amp2_pan", 20.0f);
    plugin.setAmp (2, "fenda_dupla");
    check (value ("mono") > 0.5f && juce::approximatelyEqual (value ("amp1_pan"), -70.0f) && juce::approximatelyEqual (value ("amp2_pan"), 20.0f) && juce::approximatelyEqual (value ("amp3_pan"), 0.0f), "a third amp starts in the middle and moves nothing");
    plugin.setAmp (2, "marechal_800_2203");
    checkNear (value ("amp3_marechal_800_2203_gain"), 33.0, 0.01, "it copies the first one of the same kind");
    plugin.setAmp (2, {});
    check (value ("mono") > 0.5f && juce::approximatelyEqual (value ("amp1_pan"), -70.0f), "without it the others stay as they are");

    set ("mono", 0.0f);
    plugin.setAmp (0, {});
    check (value ("mono") > 0.5f, "taking one of two amps out turns on mono");
    check (juce::approximatelyEqual (value ("amp1_pan"), 0.0f) && juce::approximatelyEqual (value ("amp2_pan"), 0.0f), "an amp that is left alone goes to the middle");
    plugin.setAmp (0, "fenda_dupla");
    plugin.setAmp (1, {});
    check (value ("mono") > 0.5f && juce::approximatelyEqual (value ("amp1_pan"), 0.0f), "the same when the second one goes");
    set ("mono", 0.0f);
    plugin.setAmp (0, {});
    plugin.setAmp (0, "voz_30");
    check (value ("mono") < 0.5f, "a single amp leaves mono and stereo alone");
    plugin.setAmp (0, {});
    plugin.setAmp (1, "voz_30");
    plugin.setAmp (2, "fenda_dupla");
    check (value ("mono") < 0.5f && juce::approximatelyEqual (value ("amp2_pan"), -100.0f) && juce::approximatelyEqual (value ("amp3_pan"), 100.0f), "two amps go left and right in any two slots");
}

/** Amps, cabinets and microphones that change while everything plays. */
void changes (double)
{
    constexpr auto rate = 48000.0;
    const auto cab = juce::String ("v30_4x12");
    const auto one = Rig::ampAt ("amp1_marechal_800_2203", cab), none = Rig::ampAt ("amp1_marechal_800_2203"), empty = AmpRig::Choices();
    const AmpRig::Choices two { one[0], Rig::ampAt ("amp2_fenda_dupla", "oxford_2x12")[1] };

    // The timer of the rig does not run here, so the test does its work.
    Rig rig ({}, rate, 2, 64, { { "mono", 0.0f }, { "amp1_marechal_800_2203_gain", 20.0f }, { "amp1_marechal_800_2203_master", 20.0f }, { "amp2_fenda_dupla_volume", 20.0f } });
    rig.plugin.setBoard ({ AmpRig::id }, one);
    rig.plugin.prepareToPlay (rate, 64);
    auto& amps = const_cast<AmpRig&> (rig.plugin.getAmps());
    const auto run = [&] (double seconds)
    {
        auto audio = sine (rate, 2, seconds, 110.0, -30.0);
        rig.run (audio);
        amps.refresh();
        return audio;
    };

    run (1.0);
    const auto steady = maxStep (run (0.5), 100, 24000);

    const std::vector<std::pair<juce::String, std::function<void()>>> actions {
        { "a second amp", [&] { rig.plugin.setAmps (two); } },
        { "mono", [&] { rig.apply ({ { "mono", 1.0f } }); } },
        { "switching the first of two off", [&] { rig.apply ({ { "amp1_on", 0.0f } }); } },
        { "switching it on", [&] { rig.apply ({ { "amp1_on", 1.0f } }); } },
        { "stereo", [&] { rig.apply ({ { "mono", 0.0f } }); } },
        { "turning Pan", [&] { rig.apply ({ { "amp1_pan", -100.0f }, { "amp2_pan", 100.0f } }); } },
        { "taking it out again", [&] { rig.plugin.setAmps (one); } },
        { "no cabinet", [&] { rig.plugin.setAmps (none); } },
        { "a cabinet", [&] { rig.plugin.setAmps (one); } },
        { "moving the microphone", [&] { rig.apply ({ { "amp1_position", 90.0f }, { "amp1_mic", 1.0f } }); amps.refresh(); } },
        { "switching off", [&] { rig.apply ({ { "amp1_on", 0.0f } }); } },
        { "switching on", [&] { rig.apply ({ { "amp1_on", 1.0f } }); } },
        { "taking the last amp out", [&] { rig.plugin.setAmps (empty); } },
        { "the first amp", [&] { rig.plugin.setAmps (one); } } };

    for (const auto& [name, action] : actions)
    {
        action();
        const auto audio = run (0.5);
        const auto step = maxStep (audio, 1, 24000), limit = 3.0 * steady + 0.02;
        check (step < limit, name + " does not click, step " + juce::String (step, 4) + ", limit " + juce::String (limit, 4));
        run (0.5);
    }

    check (rig.plugin.getBoard().getOrder() == juce::StringArray { AmpRig::id }, "the amps have a place on the board while there is one");
    rig.plugin.setAmps (empty);
    check (rig.plugin.getBoard().getOrder().isEmpty(), "and none without");
    rig.plugin.setBoard ({ "pelo", "neblina" });
    rig.plugin.setAmp (1, "marechal_800_2203");
    check (rig.plugin.getBoard().getOrder() == juce::StringArray { "pelo", "amps", "neblina" }, "the first amp goes in front of modulation, echo and reverb");
    check (amps.get()[1].cab == cab, "it brings its cabinet");
    rig.plugin.setCab (1, {});
    check (amps.get()[1].cab.isEmpty(), "no cabinet is a choice");
    twins();
    check (rig.plugin.loadCabFile (1, juce::File (TEST_FOLDER).getChildFile ("parameter_ids.txt")).failed(), "refuses a file that is no sound");
    check (rig.plugin.loadCabFile (1, juce::File (TEST_FOLDER).getChildFile ("spice/marechal_800_2203_clean.wav")).wasOk(), "loads a sound file");

    // A project keeps the amps and the sound of the file.
    juce::MemoryBlock state;
    rig.plugin.getStateInformation (state);
    barulheira::Plugin again (noPresets());
    again.setStateInformation (state.getData(), (int) state.getSize());
    check (again.getAmps().get() == amps.get() && again.getBoard().getOrder() == rig.plugin.getBoard().getOrder(), "a project keeps its amps");
    check (again.getAmps().get()[1].file != nullptr && again.getAmps().get()[1].file->samples == amps.get()[1].file->samples, "and the sound of a file");

    // One from when the slots were left, centre and right keeps its amps, and they still play side by side.
    juce::MemoryBlock three;
    juce::AudioProcessor::copyXmlToBinary (*juce::parseXML ("<Barulheira board='amps' centre_amp='trovoada' centre_cab='v30_4x12' right_amp='vidro' right_cab=''><PARAM id='centre_trovoada_gain' value='12.0'/>"
                                                            "<PARAM id='right_level' value='-7.0'/><PARAM id='mono' value='1.0'/></Barulheira>"), three);
    again.setStateInformation (three.getData(), (int) three.getSize());
    const auto now = [&again] (const char* id) { return again.params.getRawParameterValue (id)->load(); };
    check (again.getAmps().get() == AmpRig::Choices { one[0], AmpRig::Choice { "fenda_dupla", {}, nullptr } }, "a project with the old slots keeps two amps");
    check (juce::approximatelyEqual (now ("amp1_marechal_800_2203_gain"), 12.0f) && juce::approximatelyEqual (now ("amp2_level"), -7.0f) && now ("mono") < 0.5f, "with their knobs, side by side");
    check (juce::approximatelyEqual (now ("amp1_pan"), -100.0f) && juce::approximatelyEqual (now ("amp2_pan"), 100.0f), "left and right");
    juce::AudioProcessor::copyXmlToBinary (*juce::parseXML ("<Barulheira board='amps' left_amp='sino' centre_amp='trovoada' right_amp='vidro'><PARAM id='right_level' value='-7.0'/></Barulheira>"), three);
    again.setStateInformation (three.getData(), (int) three.getSize());
    check (AmpRig::count (again.getAmps().get()) == 3 && again.getAmps().get()[2].amp == "fenda_dupla" && juce::approximatelyEqual (now ("amp3_level"), -7.0f)
               && juce::approximatelyEqual (now ("amp1_pan"), -100.0f) && juce::approximatelyEqual (now ("amp2_pan"), 0.0f) && juce::approximatelyEqual (now ("amp3_pan"), 100.0f), "or all three, left, centre and right");

    // The first sixteen amps had other names before version 1.0 was released. Projects and presets from then open with everything in its place.
    const std::vector<std::pair<juce::String, juce::String>> renamed {
        { "trovoada", "marechal_800_2203" }, { "protesto", "marechal_800_2205" }, { "vidro", "fenda_dupla" }, { "maresia", "fenda_vibrante" },
        { "quintal", "fenda_principe" }, { "sino", "voz_30" }, { "palito", "sem_igual_30" }, { "lava", "solnado_100" },
        { "bloco", "ervilha_5150" }, { "motim", "helena_5150_3" }, { "marco", "banco_2c" }, { "estrela", "banco_estrelado" },
        { "cordel", "feiticeiro_002" }, { "olhar", "frito_be_100" }, { "baile", "bom_silva" }, { "gelo", "orlando_jc_120" } };

    for (const auto& [before, name] : renamed)
    {
        const auto* type = barulheira::findAmpType (name);
        const auto isOne = [&before] (const juce::AudioProcessorParameter* p) { return dynamic_cast<const juce::AudioProcessorParameterWithID&> (*p).paramID.startsWith ("amp2_" + before); };
        check (type != nullptr && std::none_of (again.getParameters().begin(), again.getParameters().end(), isOne), before + " is " + name);

        // One of its knobs
        juce::String knob;
        for (const auto* p : again.getParameters())
            if (const auto& id = dynamic_cast<const juce::AudioProcessorParameterWithID&> (*p).paramID; knob.isEmpty() && id.startsWith ("amp2_" + name + "_"))
                knob = id.substring (("amp2_" + name).length());

        const auto value = [&] { return again.params.getRawParameterValue ("amp2_" + name + knob)->load(); };
        const auto values = "id='amp2_" + before + knob + "' value='23.0'/>";
        const AmpRig::Choice expected { name, "oxford_2x12", nullptr };

        juce::MemoryBlock project;
        juce::AudioProcessor::copyXmlToBinary (*juce::parseXML ("<Barulheira board='amps' amp2_amp='" + before + "' amp2_cab='oxford_2x12'><PARAM " + values + "</Barulheira>"), project);
        again.setStateInformation (project.getData(), (int) project.getSize());
        check (again.getAmps().get()[1] == expected && juce::approximatelyEqual (value(), 23.0f), "a project with " + before + " opens with " + name);

        again.setStateInformation (three.getData(), (int) three.getSize());
        const auto file = juce::File::createTempFile ("barulheira");
        file.replaceWithText ("<BarulheiraPreset board='amps'><Slot name='amp2' amp='" + before + "' cab='oxford_2x12'/><Value " + values + "</BarulheiraPreset>");
        check (again.presets.load ({ "old", file }).wasOk() && again.getAmps().get()[1] == expected && juce::approximatelyEqual (value(), 23.0f), "and so does a preset");
        file.deleteFile();
    }

    // So does one with two amps from before there was a Pan. With one, that stays in the middle.
    const auto open = [&again] (const juce::String& xml)
    {
        juce::MemoryBlock data;
        juce::AudioProcessor::copyXmlToBinary (*juce::parseXML (xml), data);
        again.setStateInformation (data.getData(), (int) data.getSize());
    };
    open ("<Barulheira board='amps' amp1_amp='marechal_800_2203' amp1_cab='' amp2_amp='fenda_dupla' amp2_cab=''><PARAM id='mono' value='0.0'/></Barulheira>");
    check (juce::approximatelyEqual (now ("amp1_pan"), -100.0f) && juce::approximatelyEqual (now ("amp2_pan"), 100.0f), "two amps without a Pan play left and right");
    open ("<Barulheira board='amps' amp1_amp='marechal_800_2203' amp1_cab='' amp2_amp='fenda_dupla' amp2_cab=''><PARAM id='amp1_pan' value='-10.0'/><PARAM id='amp2_pan' value='0.0'/></Barulheira>");
    check (juce::approximatelyEqual (now ("amp1_pan"), -10.0f) && juce::approximatelyEqual (now ("amp2_pan"), 0.0f), "a saved Pan is kept");
    open ("<Barulheira board='amps' amp1_amp='marechal_800_2203' amp1_cab=''/>");
    check (juce::approximatelyEqual (now ("amp1_pan"), 0.0f), "a single amp without a Pan is in the middle");
    for (const auto& [text, value] : { std::pair { "30 L", -30.0f }, std::pair { "r 45", 45.0f }, std::pair { "C", 0.0f }, std::pair { "100 R", 100.0f } })
    {
        auto& p = *again.params.getParameter ("amp1_pan");
        checkNear (p.convertFrom0to1 (p.getValueForText (text)), value, 0.01, juce::String ("typing ") + text);
    }
    check (again.params.getParameter ("amp1_pan")->getText (0.5f, 0) == "C" && again.params.getParameter ("amp1_pan")->getText (0.0f, 0) == "100 L", "Pan is shown as C and L");

    // One from before there were amps has none, and stays like that.
    juce::MemoryBlock old;
    juce::AudioProcessor::copyXmlToBinary (*juce::parseXML ("<Barulheira board='pelo,aperto'/>"), old);
    again.setStateInformation (old.getData(), (int) old.getSize());
    check (again.getAmps().isEmpty() && again.getBoard().getOrder() == juce::StringArray { "pelo", "aperto" }, "an old project has no amps");
    juce::MemoryBlock odd;
    juce::AudioProcessor::copyXmlToBinary (*juce::parseXML ("<Barulheira board='amps,pelo' amp1_amp='flying_v' amp2_amp='marechal_800_2203' amp2_cab='shoebox'/>"), odd);
    again.setStateInformation (odd.getData(), (int) odd.getSize());
    check (again.getAmps().get()[0].amp.isEmpty() && again.getAmps().get()[1].amp == "marechal_800_2203" && again.getAmps().get()[1].cab.isEmpty(), "unknown amps and cabinets count as nothing");

    // Nothing of this may allocate memory on the audio thread.
    AllocationCounter::count = 0;
    juce::MidiBuffer midi;
    for (int i = 0; i < 300; ++i)
    {
        if (i % 6 == 0)
            (actions[(size_t) (i / 6) % actions.size()].second)();

        amps.refresh();
        auto audio = noise (2, 64, 0.2f);
        AllocationCounter::active = true;
        rig.plugin.processBlock (audio, midi);
        AllocationCounter::active = false;
    }
    check (AllocationCounter::count == 0, "no memory allocation while amps change, found " + juce::String (AllocationCounter::count));
}

/** An amp that hears itself may start to whistle or crackle, at some positions of its knobs only. So it tries many of them,
    and every cabinet. */
void silenceChecks (const juce::String& amp)
{
    constexpr auto rate = 48000.0;
    constexpr int second = 48000;
    const auto prefix = AmpRig::slotID (0) + "_" + amp + "_";
    juce::Random random (7);

    for (int round = 0; round < 2; ++round)
    {
        for (const auto& cab : barulheira::cabTypes())
        {
            Rig rig ({}, rate, 2, 512, {});
            juce::StringArray knobs;

            for (auto* p : rig.plugin.getParameters())
            {
                const auto& ranged = dynamic_cast<juce::RangedAudioParameter&> (*p);
                const auto id = ranged.paramID;
                if (! id.startsWith (prefix) || id.endsWith ("_power"))
                    continue;

                constexpr std::array positions { 0.0f, 0.03f, 0.2f, 0.4f, 0.6f, 0.75f, 0.85f, 1.0f };
                auto position = positions[(size_t) random.nextInt ((int) positions.size())];
                if (ranged.getNormalisableRange().interval >= 1.0f && ranged.getNormalisableRange().end < 10.0f)
                    position = ranged.convertTo0to1 ((float) random.nextInt ((int) ranged.getNormalisableRange().end + 1));
                if (id.endsWith ("_intensity"))
                    position = 0.0f;                                    // a tremolo may be heard a little
                if (id == prefix + "volume" && amp == "banco_2c")
                    position = juce::jmin (position, 0.6f);             // hums above that, as in SPICE. See its doc

                if ((id == prefix + "bass3" || id == prefix + "master3") && amp == "banco_v")
                    position = juce::jmin (position, 0.4f);             // swings slowly above that, as in SPICE. See its doc

                if (id == prefix + "bass" && amp == "fenda_gemea")
                    position = juce::jmin (position, 0.75f);            // swings slowly above that with both volumes up, as in SPICE. See its doc

                if (id == prefix + "deep" && amp == "gasoleo_vh4" && cab.id == "a418_1x15")
                    position = juce::jmax (position, 0.6f);             // hums below 40 %, as in SPICE. See the doc of the cabinet

                p->setValueNotifyingHost (position);
                knobs.add (id.fromFirstOccurrenceOf (prefix, false, false) + " " + p->getCurrentValueAsText());
            }

            rig.plugin.setBoard ({ AmpRig::id }, Rig::ampAt (AmpRig::slotID (0) + "_" + amp, cab.id));
            rig.plugin.prepareToPlay (rate, 512);

            Buffer audio (2, 6 * second);
            audio.clear();
            const auto kick = noise (2, second / 4, 0.2f);
            for (int ch = 0; ch < 2; ++ch)
                audio.copyFrom (ch, 0, kick, ch, 0, kick.getNumSamples());

            rig.run (audio);
            const auto left = juce::Decibels::gainToDecibels (audio.getMagnitude (5 * second, second), -200.0f);
            check (left < -90.0f, amp + " gets silent, " + juce::String (left, 1) + " dB with " + cab.id + ", " + knobs.joinIntoString (", "));
        }
    }
}

/** A silent amp or pedal stops calculating. Nobody may hear that, nor when it goes on. */
void restChecks (const juce::String& amp, bool isPedal)
{
    constexpr auto rate = 48000.0;
    constexpr int second = 48000, again = 46 * second, moment = again - second, block = 512;

    Buffer silence (2, again + second);
    silence.clear();
    const auto music = chords();
    for (int ch = 0; ch < 2; ++ch)
        for (const auto start : { 0, again })
            silence.copyFrom (ch, start, music, ch, 0, second);

    // Far too quiet to be heard, but it keeps an amp awake.
    auto whisper = silence;
    const auto hiss = noise (2, again - second, 1.5e-8f);
    for (int ch = 0; ch < 2; ++ch)
        whisper.copyFrom (ch, second, hiss, ch, 0, hiss.getNumSamples());

    const auto play = [&] (const Buffer& input, const Settings& changes)
    {
        Rig rig (isPedal ? amp : "amp1_" + amp, rate, 2, block, {});
        auto audio = input;
        rig.run (audio, 0, moment);
        rig.apply (changes);
        rig.run (audio, moment, audio.getNumSamples());
        return audio;
    };

    // These have a tremolo, a chorus or something that turns, which goes on in silence.
    const auto rests = ! juce::StringArray { "fenda_dupla", "fenda_vibrante", "fenda_principe", "fenda_luxo", "fenda_palco", "fenda_rei", "prateado_1484", "supremo_6424", "orlando_jc_120", "lesma_147" }.contains (amp);
    const auto rested = play (silence, {}), awake = play (whisper, {});
    check (juce::exactlyEqual (rested.getMagnitude (moment, second - block), 0.0f) == rests, amp + (rests ? " rests in silence" : " never rests"));
    check (awake.getMagnitude (moment, second) > 0.0f, amp + " does not rest while there is a signal");

    const auto compare = [&] (const Buffer& one, const Buffer& other, const juce::String& what)
    {
        const auto difference = juce::Decibels::gainToDecibels (maxDifference (part (one, 0, again, second), part (other, 0, again, second)) / other.getMagnitude (again, second), -200.0);
        std::cout << amp << what << " differs by " << juce::String (difference, 1) << " dB from one that never rests" << std::endl;
        check (difference < -80.0, amp + what + " sounds as if it had never rested");
    };

    compare (rested, awake, "");

    if (amp == "marechal_800_2203")
    {
        const Settings brighter { { "treble", 90.0f } };
        compare (play (silence, brighter), play (whisper, brighter), " with a knob that moved meanwhile");
    }
}

void ampsCost (double)
{
    auto all = AmpRig::ofNewProject();
    const auto cost = [&all] (const juce::String& what, float mono, double limit)
    {
        Rig rig ({}, 48000.0, 2, 128, { { "mono", mono } });
        rig.plugin.setBoard ({ AmpRig::id }, all);
        rig.plugin.prepareToPlay (48000.0, 128);
        auto audio = chords();
        const auto start = juce::Time::getMillisecondCounterHiRes();
        rig.run (audio);
        reportCost (start, what, limit);
    };

    cost ("one amp with its cabinet", 0.0f, 25.0);
    all[1] = all[0];
    cost ("two amps side by side", 0.0f, 40.0);
    cost ("two amps in a row", 1.0f, 40.0);
    all[2] = all[0];
    cost ("three amps side by side", 0.0f, 60.0);

    Rig silent ({}, 48000.0, 2, 128, {});
    Buffer audio (2, 32 * 48000);
    audio.clear();
    silent.run (audio);
    const auto start = juce::Time::getMillisecondCounterHiRes();
    silent.run (audio, 0, 10 * 48000);
    reportCost (start, "one amp at rest with its cabinet", 3.0);
}
}

std::vector<TestGroup> ampTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };
    std::vector<TestGroup> groups { { "Cabinet", rates, cabinetChecks }, { "Convolver", {}, convolver }, { "Amps", rates, slotChecks }, { "Amp changes", {}, changes }, { "Amps cost", {}, ampsCost } };

    for (const auto& type : barulheira::ampTypes())
    {
        groups.push_back ({ type.id + " at rest", {}, [id = type.id] (double) { restChecks (id, false); } });
        groups.push_back ({ type.id + " silence", {}, [id = type.id] (double) { silenceChecks (id); } });
    }

    // The other pedals have oscillators, are no circuits, or take minutes to settle.
    for (const auto* id : { "abismo", "alicerce", "birra", "bisturi", "brasa", "bruto", "careta", "crista", "dezena", "enxame", "fado", "faisca", "grito", "quimera", "torto", "rasga",
                             "impulso", "catavento", "joia", "gravidade", "cola", "demais", "mofo", "couteiro", "empurrao", "dado", "quebra", "chefia", "triturador", "fagulha" })
        groups.push_back ({ juce::String (id) + " at rest", {}, [id] (double) { restChecks (id, true); } });

    return groups;
}
