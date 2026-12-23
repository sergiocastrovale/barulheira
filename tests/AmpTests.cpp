// Cabinets, and the three slots that hold them and the amps. Each amp by itself is in AmpCircuitTests.cpp.

#include "CircuitTesting.h"

#include "AmpRig.h"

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

void cabinetChecks (double rate)
{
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
            auto before = 1000.0;

            for (const auto position : { 0.0, 0.5, 1.0 })
            {
                const auto start = juce::Time::getMillisecondCounterHiRes();
                const auto impulse = makeImpulse (*cab.model, { type, position, 0.025 }, rate);
                const auto took = juce::Time::getMillisecondCounterHiRes() - start;
                checkNear (toDb (loudnessCorrection (impulse, rate)), 0.0, 0.5, cab.name + " is as loud as always, position " + juce::String (position) + at (rate));
                const auto bright = responseDb (impulse, rate, 3000.0) - responseDb (impulse, rate, 400.0);
                check (bright < before, cab.name + " gets darker towards the edge: " + juce::String (bright, 1) + " dB" + at (rate));
                before = bright;
                if (type == Microphone::dynamic && position > 0.9)
                    std::cout << cab.name << ": calculated in " << juce::String (took, 1) << " ms" << at (rate) << std::endl;
            }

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
    auto left = Rig::ampAt ("left_trovoada", cab), centre = Rig::ampAt ("centre_trovoada", cab), right = Rig::ampAt ("right_trovoada", cab);
    const auto onLeft = play (left, {}, input), onRight = play (right, {}, input), inMiddle = play (centre, {}, input);

    // Panning, and which channel each amp hears.
    check (onLeft.getMagnitude (1, 0, length) <= 0.0f && onLeft.getMagnitude (0, 0, length) > 0.01f, "the left amp only plays on the left" + at (rate));
    check (onRight.getMagnitude (0, 0, length) <= 0.0f && onRight.getMagnitude (1, 0, length) > 0.01f, "the right amp only plays on the right" + at (rate));
    check (maxDifference (part (onLeft, 0, 0, length), part (inMiddle, 0, 0, length)) < 2.0e-3 * inMiddle.getMagnitude (0, length), "the left amp hears the left input" + at (rate));
    check (maxDifference (part (onRight, 1, 0, length), part (inMiddle, 1, 0, length)) < 2.0e-3 * inMiddle.getMagnitude (0, length), "the right amp hears the right input" + at (rate));

    // All three are the sum of one each.
    auto three = left;
    three[AmpRig::centre] = centre[AmpRig::centre];
    three[AmpRig::right] = right[AmpRig::right];
    auto sum = inMiddle;
    sum.addFrom (0, 0, onLeft, 0, 0, length);
    sum.addFrom (1, 0, onRight, 1, 0, length);
    check (maxDifference (play (three, {}, input), sum) < 1.0e-5, "three amps are the sum of each alone" + at (rate));

    // The same amp in two slots has two sets of knobs.
    auto sides = left;
    sides[AmpRig::right] = right[AmpRig::right];
    const auto different = play (sides, { { "left_trovoada_gain", 10.0f }, { "right_trovoada_gain", 90.0f }, { "right_level", -6.0f } }, input);
    const auto leftAlone = play (left, { { "left_trovoada_gain", 10.0f } }, input), rightAlone = play (right, { { "right_trovoada_gain", 90.0f }, { "right_level", -6.0f } }, input);
    check (maxDifference (part (different, 0, 0, length), part (leftAlone, 0, 0, length)) < 1.0e-5 && maxDifference (part (different, 1, 0, length), part (rightAlone, 1, 0, length)) < 1.0e-5
               && maxDifference (part (leftAlone, 0, 0, length), part (onLeft, 0, 0, length)) > 0.01, "each slot has its own knobs" + at (rate));

    // Off is silent, but without any amp that is on, the signal passes unchanged.
    check (play (sides, { { "left_on", 0.0f } }, input).getMagnitude (0, 0, length) <= 0.0f, "an amp that is off is silent" + at (rate));
    Rig off ({}, rate, 2, 128, { { "mono", 0.0f }, { "centre_on", 0.0f } });
    off.plugin.setBoard ({ AmpRig::id }, centre);
    off.plugin.prepareToPlay (rate, 128);
    auto passed = input;
    off.run (passed);
    const auto late = off.plugin.getLatencySamples();
    check (maxDifference (part (passed, 0, late, length - late), part (input, 0, 0, length - late)) < 1.0e-6, "with every amp off the signal passes, delayed as reported" + at (rate));
    check (late < 0.0005 * rate, "amps delay by less than half a millisecond: " + juce::String (late) + at (rate));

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
    auto loaded = centre;
    juce::String why;
    loaded[AmpRig::centre].cab = barulheira::CabFile::cabID;
    loaded[AmpRig::centre].file = barulheira::CabFile::read (file, why);
    check (loaded[AmpRig::centre].file != nullptr, "reads an impulse response, " + why);
    auto bare = centre;
    bare[AmpRig::centre].cab.clear();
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
    loaded[AmpRig::centre].file = barulheira::CabFile::read (file, why);
    const auto low = sine (rate, 2, 0.4, 700.0, -50.0);
    const auto own = play (centre, {}, low), foreign = play (loaded, {}, low);
    checkNear (analyse (foreign, rate, 700.0, 0.2).levelDb, analyse (own, rate, 700.0, 0.2).levelDb, 0.5, "a file made at " + juce::String (other) + " Hz is as loud" + at (rate));
    file.deleteFile();

    // Filters
    const auto level = [&] (double hz, const Settings& s) { return analyse (play (bare, s, sine (rate, 2, 0.4, hz, -50.0)), rate, hz, 0.2).levelDb; };
    checkNear (level (100.0, { { "centre_lowcut", 200.0f } }) - level (100.0, {}), -12.3, 0.5, "low cut" + at (rate));
    checkNear (level (8000.0, { { "centre_highcut", 4000.0f } }) - level (8000.0, {}), -12.3, rate < 50000.0 ? 6.0 : 1.5, "high cut" + at (rate));
}

//==============================================================================
/** Amps, cabinets and microphones that change while everything plays. */
void changes (double)
{
    constexpr auto rate = 48000.0;
    const auto cab = juce::String ("v30_4x12");
    const auto one = Rig::ampAt ("centre_trovoada", cab), none = Rig::ampAt ("centre_trovoada"), empty = AmpRig::Choices();
    auto two = one;
    two[AmpRig::left] = Rig::ampAt ("left_trovoada", cab)[AmpRig::left];

    // The timer of the rig does not run here, so the test does its work.
    Rig rig ({}, rate, 2, 64, { { "mono", 0.0f }, { "centre_trovoada_gain", 20.0f }, { "left_trovoada_gain", 20.0f }, { "centre_trovoada_master", 20.0f }, { "left_trovoada_master", 20.0f } });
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
        { "taking it out again", [&] { rig.plugin.setAmps (one); } },
        { "no cabinet", [&] { rig.plugin.setAmps (none); } },
        { "a cabinet", [&] { rig.plugin.setAmps (one); } },
        { "moving the microphone", [&] { rig.apply ({ { "centre_position", 90.0f }, { "centre_mic", 1.0f } }); amps.refresh(); } },
        { "switching off", [&] { rig.apply ({ { "centre_on", 0.0f } }); } },
        { "switching on", [&] { rig.apply ({ { "centre_on", 1.0f } }); } },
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
    rig.plugin.setAmp (AmpRig::right, "trovoada");
    check (rig.plugin.getBoard().getOrder() == juce::StringArray { "pelo", "amps", "neblina" }, "the first amp goes in front of modulation, echo and reverb");
    check (amps.get()[AmpRig::right].cab == cab, "it brings its cabinet");
    rig.plugin.setCab (AmpRig::right, {});
    check (amps.get()[AmpRig::right].cab.isEmpty(), "no cabinet is a choice");
    check (rig.plugin.loadCabFile (AmpRig::right, juce::File (TEST_FOLDER).getChildFile ("parameter_ids.txt")).failed(), "refuses a file that is no sound");
    check (rig.plugin.loadCabFile (AmpRig::right, juce::File (TEST_FOLDER).getChildFile ("spice/trovoada_clean.wav")).wasOk(), "loads a sound file");

    // A project keeps the amps and the sound of the file.
    juce::MemoryBlock state;
    rig.plugin.getStateInformation (state);
    barulheira::Plugin again (noPresets());
    again.setStateInformation (state.getData(), (int) state.getSize());
    check (again.getAmps().get() == amps.get() && again.getBoard().getOrder() == rig.plugin.getBoard().getOrder(), "a project keeps its amps");
    check (again.getAmps().get()[AmpRig::right].file != nullptr && again.getAmps().get()[AmpRig::right].file->samples == amps.get()[AmpRig::right].file->samples, "and the sound of a file");

    // One from before there were amps has none, and stays like that.
    juce::MemoryBlock old;
    juce::AudioProcessor::copyXmlToBinary (*juce::parseXML ("<Barulheira board='pelo,aperto'/>"), old);
    again.setStateInformation (old.getData(), (int) old.getSize());
    check (again.getAmps().isEmpty() && again.getBoard().getOrder() == juce::StringArray { "pelo", "aperto" }, "an old project has no amps");
    juce::MemoryBlock odd;
    juce::AudioProcessor::copyXmlToBinary (*juce::parseXML ("<Barulheira board='amps,pelo' centre_amp='flying_v' left_amp='trovoada' left_cab='shoebox'/>"), odd);
    again.setStateInformation (odd.getData(), (int) odd.getSize());
    check (again.getAmps().get()[AmpRig::centre].amp.isEmpty() && again.getAmps().get()[AmpRig::left].amp == "trovoada" && again.getAmps().get()[AmpRig::left].cab.isEmpty(), "unknown amps and cabinets count as nothing");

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

void ampsCost (double)
{
    auto all = AmpRig::ofNewProject();
    const auto cost = [&all] (const juce::String& what, double limit)
    {
        Rig rig ({}, 48000.0, 2, 128, { { "mono", 0.0f } });
        rig.plugin.setBoard ({ AmpRig::id }, all);
        rig.plugin.prepareToPlay (48000.0, 128);
        auto audio = chords();
        const auto start = juce::Time::getMillisecondCounterHiRes();
        rig.run (audio);
        reportCost (start, what, limit);
    };

    cost ("one amp with its cabinet", 20.0);
    all[AmpRig::left] = all[AmpRig::right] = all[AmpRig::centre];
    cost ("three amps with cabinets", 60.0);
}
}

std::vector<TestGroup> ampTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };
    return { { "Cabinet", rates, cabinetChecks }, { "Amps", rates, slotChecks }, { "Amp changes", {}, changes }, { "Amps cost", {}, ampsCost } };
}
