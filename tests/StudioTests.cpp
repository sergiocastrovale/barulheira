// What only the app has: tempo, metronome, recordings and the track to play along with.

#include "AppTesting.h"

namespace
{
using barulheira::Part;
using barulheira::Studio;
using barulheira::Takes;
using barulheira::Tempo;
using barulheira::dsp::Metronome;
namespace files = barulheira::sound_files;

juce::String at (double rate)       { return " at " + juce::String (rate); }

constexpr double lastBit = 1.0 / (1 << 23);

/** Largest difference between a part of one and the start of another. */
double difference (const Buffer& a, int from, const Buffer& b, int count, int firstOfB = 0)
{
    auto worst = 0.0;
    for (int ch = 0; ch < juce::jmin (a.getNumChannels(), b.getNumChannels()); ++ch)
        for (int i = 0; i < count; ++i)
            worst = juce::jmax (worst, (double) std::abs (a.getSample (ch, from + i) - b.getSample (ch, firstOfB + i)));
    return worst;
}

//==============================================================================
void tempoChecks (double rate)
{
    const auto play = [rate] (int block, double bpm, int beats, double seconds)
    {
        AppRig rig ({}, rate, block, {});
        rig.plugin.tempo.set (bpm);
        rig.plugin.tempo.beatsPerBar = beats;
        rig.plugin.tempo.metronome = true;
        Buffer audio (2, (int) (seconds * rate));
        audio.clear();
        rig.run (audio);
        return audio;
    };

    const auto audio = play (512, 137.0, 3, 4.0);
    auto previous = -(int) rate;
    std::vector<int> starts;

    for (int i = 0; i < audio.getNumSamples(); ++i)
    {
        if (std::abs (audio.getSample (0, i)) > 0.0f)
        {
            if (i - previous > 0.1 * rate)
                starts.push_back (i);
            previous = i;
        }
    }

    check (starts.size() == 10, "ten clicks in four seconds at 137 BPM: " + juce::String (starts.size()) + at (rate));

    for (size_t i = 0; i < starts.size(); ++i)
    {
        // The first sample of a click is zero.
        checkNear (starts[i] - 1, std::ceil ((double) i * 60.0 / 137.0 * rate - 1.0e-6), 0.0, "click " + juce::String (i) + " is on its sample" + at (rate));

        auto crossings = 0;
        for (int k = starts[i]; k < starts[i] + (int) (0.010 * rate); ++k)
            crossings += audio.getSample (0, k) * audio.getSample (0, k + 1) < 0.0f ? 1 : 0;
        checkNear (crossings, 0.020 * (i % 3 == 0 ? Metronome::firstHz : Metronome::clickHz), 1.0, "the first of three beats is higher, click " + juce::String (i) + at (rate));
    }

    checkNear (juce::Decibels::gainToDecibels (audio.getMagnitude (0, audio.getNumSamples())), Tempo::initialDb, 1.0, "level of the clicks" + at (rate));

    for (const auto block : { 1, 77, 1024 })
        check (maxDifference (play (block, 137.0, 3, 1.0), play (512, 137.0, 3, 1.0)) <= 0.0, "same clicks with blocks of " + juce::String (block) + at (rate));

    // A DAW has its own metronome, and its own tempo.
    Rig daw ({}, rate, 2, 512, {});
    daw.plugin.tempo.metronome = true;
    Buffer silence (2, (int) rate);
    silence.clear();
    daw.plugin.setBoard ({});
    daw.run (silence);
    check (silence.getMagnitude (0, silence.getNumSamples()) < 1.0e-4f && daw.plugin.tempo.getPlayed() <= 0.0, "no clicks and no tempo of our own in a DAW" + at (rate));

    // The tempo reaches the pedals.
    AppRig rig ("saudade", rate, 512, { { "delay", 50.0f }, { "blend", 100.0f }, { "feedback", 0.0f }, { "sync", 1.0f } });
    rig.plugin.tempo.set (100.0);
    auto burst = Buffer (2, (int) rate);
    burst.clear();
    for (int i = 0; i < (int) (0.02 * rate); ++i)
        for (int ch = 0; ch < 2; ++ch)
            burst.setSample (ch, (int) (0.1 * rate) + i, 0.3f * (float) (std::sin (juce::MathConstants<double>::pi * i / (0.02 * rate)) * std::sin (juce::MathConstants<double>::twoPi * 700.0 * i / rate)));
    rig.run (burst);
    auto sum = 0.0, weighted = 0.0;
    for (int i = 0; i < burst.getNumSamples(); ++i)
    {
        const auto power = juce::square ((double) burst.getSample (0, i));
        sum += power;
        weighted += power * i / rate;
    }
    checkNear (1000.0 * (weighted / sum - 0.11) - 1000.0 * rig.plugin.getLatencySamples() / rate, 300.0, 1.5, "Saudade follows the tempo of the app, in ms" + at (rate));
}

void taps (double)
{
    Tempo tempo;
    check (! tempo.tap (1000.0) && juce::exactlyEqual (tempo.get(), Tempo::initial), "one tap is no tempo");
    check (tempo.tap (1600.0), "two taps are one");
    checkNear (tempo.get(), 100.0, 1.0e-9, "600 ms");
    for (const auto t : { 2210.0, 2790.0, 3400.0 })
        tempo.tap (t);
    checkNear (tempo.get(), 100.0, 1.0e-9, "uneven taps are averaged");
    for (int i = 1; i <= 4; ++i)
        tempo.tap (3400.0 + 500.0 * i);
    checkNear (tempo.get(), 120.0, 1.0e-9, "after four gaps the old ones are forgotten");
    check (! tempo.tap (9000.0) && juce::exactlyEqual (tempo.get(), 120.0), "a pause starts again");
    tempo.tap (9100.0);
    checkNear (tempo.get(), Tempo::fastest, 1.0e-9, "not faster than the limit");
}

//==============================================================================
/** A guitar in the first of two open inputs is heard on both sides, with stereo on too. */
void oneGuitar (double rate)
{
    auto input = noise (2, (int) (0.3 * rate), 0.2f);
    input.clear (1, 0, input.getNumSamples());

    for (const auto amps : { 0, 1, 2 })
    {
        for (const auto mono : { 0.0f, 1.0f })
        {
            AppRig rig ({}, rate, 256, { { "mono", mono }, { "amp1_pan", amps == 2 ? -100.0f : 0.0f }, { "amp2_pan", amps == 2 ? 100.0f : 0.0f } });
            barulheira::AmpRig::Choices choices;
            for (int slot = 0; slot < amps; ++slot)
                choices[(size_t) slot] = { "marechal_800_2203", "g12m_4x12", nullptr };
            rig.plugin.setBoard ({ barulheira::AmpRig::id }, choices);
            rig.plugin.prepareToPlay (rate, 256);
            auto audio = input;
            rig.run (audio);
            const auto left = audio.getRMSLevel (0, 0, audio.getNumSamples()), right = audio.getRMSLevel (1, 0, audio.getNumSamples());
            check (left > 0.001f && right > 0.9f * left && left > 0.9f * right, juce::String (mono > 0.0f ? "mono" : "stereo") + " plays on both sides with " + juce::String (amps) + " amps: " + juce::String (left, 4) + ", " + juce::String (right, 4) + at (rate));
        }
    }
}

void recording (double rate)
{
    constexpr int block = 256, before = 7, during = 200;

    for (const auto mono : { true, false })
    {
        AppRig rig ("pelo", rate, block, { { "mono", mono ? 1.0f : 0.0f }, { "sustain", 60.0f } });
        const auto input = noise (2, block * (before + during + 5), 0.2f);
        auto audio = input;
        rig.run (audio, 0, block * before);
        rig.plugin.record();
        check (rig.studio().isRecording(), "records: " + rig.studio().getMessage().text);
        rig.run (audio, block * before, block * (before + during));
        checkNear (rig.studio().getRecordedSeconds(), block * during / rate, 1.0e-9, "knows how long it is" + at (rate));
        rig.studio().stop();
        rig.run (audio, block * (before + during));
        rig.studio().wait();
        check (! rig.studio().isRecording() && ! rig.studio().isSaving() && ! rig.studio().getMessage().isError, "saves: " + rig.studio().getMessage().text);

        const auto dry = rig.file (Part::dry), chain = rig.file (Part::chain);
        const auto delay = rig.plugin.getLatencySamples();
        check (dry.getNumSamples() == block * during && chain.getNumSamples() == block * during, "no sample is lost" + at (rate));
        check (dry.getNumChannels() == 1 && chain.getNumChannels() == 2, "a guitar is saved with one channel");
        check (difference (audio, block * before, chain, block * during) <= lastBit, "the chain is what comes out" + at (rate));
        check (delay > 0 && difference (input, block * before - delay, dry, block * during) <= lastBit, "dry is what came in, in step with the chain" + at (rate));
        check (rig.studio().getTakes().find().size() == 1 && ! rig.studio().getTakes().find().front().has (Part::mix), "without a track there is no mix");
    }

    // Only one of them, and nothing at all
    for (const auto what : { Studio::Guitar::dry, Studio::Guitar::chain })
    {
        AppRig rig ({}, rate, block, {});
        rig.set ([what] (auto& s) { s.guitar = what; });
        auto audio = noise (2, block * 8, 0.2f);
        rig.plugin.record();
        rig.studio().stop();
        rig.studio().wait();
        check (rig.studio().getTakes().find().empty() && rig.folder.getNumberOfChildFiles (juce::File::findFiles) == 0 && rig.studio().getMessage().isError, "a recording of nothing leaves nothing");
        rig.plugin.record();
        rig.run (audio);
        rig.studio().stop();
        rig.studio().wait();
        const auto takes = rig.studio().getTakes().find();
        check (takes.size() == 1 && takes.front().has (Part::dry) == (what == Studio::Guitar::dry) && takes.front().has (Part::chain) == (what == Studio::Guitar::chain), "records only what is wanted");
    }

    // Another sound card in the middle
    AppRig rig ({}, rate, block, {});
    auto audio = noise (2, block * 8, 0.2f);
    rig.plugin.record();
    rig.run (audio);
    rig.plugin.prepareToPlay (rate, block);
    rig.run (audio);
    rig.studio().update();
    rig.studio().wait();
    check (! rig.studio().isRecording() && rig.studio().getMessage().isError && rig.file (Part::chain).getNumSamples() == block * 8, "a new sound card ends the recording, and what is there stays" + at (rate));
}

/** Somebody plays exactly to the track. Through the sound card, the guitar comes back late. */
void playingAlong (double rate)
{
    constexpr int block = 256, roundTrip = 777, length = 60000;
    const auto song = noise (2, length, 0.2f);

    for (const auto timing : { 0.0, 10.0 })
    {
        AppRig rig ("pelo", rate, block, { { "on", 0.0f }, { "mono", 0.0f } });
        rig.loadTrack (song, rate);
        rig.studio().roundTrip = roundTrip;
        rig.set ([timing] (auto& s) { s.timingMs = timing; s.trackDb = -6.0f; });

        Buffer silence (2, (int) (0.1 * rate));                         // the level of the track glides to its place
        silence.clear();
        rig.run (silence);

        const auto real = roundTrip + juce::roundToInt (0.001 * timing * rate);
        Buffer audio (2, length + 20 * block);
        audio.clear();
        for (int ch = 0; ch < 2; ++ch)
            audio.copyFrom (ch, real, song, ch, 0, length);

        rig.plugin.record();
        rig.run (audio);
        check (! rig.studio().isPlaying(), "the track stops at its end");
        rig.studio().stop();
        rig.studio().wait();

        const auto fade = (int) (0.006 * rate), count = length - fade;
        const auto dry = rig.file (Part::dry), chain = rig.file (Part::chain), mix = rig.file (Part::mix);
        check (difference (song, fade, dry, count, fade) <= 2.0 * lastBit, "the dry guitar is in step with the track" + at (rate));
        // The guitar is the first input, on both sides. The track keeps its two sides.
        auto guitar = song;
        guitar.copyFrom (1, 0, song, 0, 0, song.getNumSamples());
        check (difference (guitar, fade, chain, count, fade) <= 1.0e-4, "and so is the chain" + at (rate));

        const auto level = juce::Decibels::decibelsToGain (-6.0f);
        auto worst = 0.0;
        for (int ch = 0; ch < 2; ++ch)
            for (int i = fade; i < length; ++i)
                worst = juce::jmax (worst, (double) std::abs (mix.getSample (ch, i) - (guitar.getSample (ch, i) + level * song.getSample (ch, i))));
        check (worst < 1.0e-4, "the mix is both together, with the track at its level: " + juce::String (toDb (worst), 1) + " dB" + at (rate));
        check (mix.getNumSamples() == audio.getNumSamples() && chain.getNumSamples() == audio.getNumSamples() - real - rig.plugin.getLatencySamples(), "and as long as the recording" + at (rate));
    }

    // Both too loud together
    AppRig rig ({}, rate, block, { { "limiter", 1.0f } });
    const auto loud = sine (rate, 2, 0.5, 200.0, -3.0);
    rig.loadTrack (loud, rate);
    auto audio = loud;
    rig.plugin.record();
    rig.run (audio);
    rig.studio().stop();
    rig.studio().wait();
    const auto ceiling = juce::Decibels::decibelsToGain (barulheira::dsp::Limiter::ceilingDb) + 1.0e-5f;
    check (audio.getMagnitude (0, audio.getNumSamples()) <= ceiling, "guitar and track together stay below -1 dB" + at (rate));
    const auto mix = rig.file (Part::mix);
    check (mix.getMagnitude (0, mix.getNumSamples()) <= ceiling && mix.getMagnitude (0, mix.getNumSamples()) > 0.8f, "and in the mix too" + at (rate));

    // The click is only for the ears.
    AppRig clicks ({}, rate, block, {});
    clicks.plugin.tempo.metronome = true;
    Buffer silence (2, block * 100);
    silence.clear();
    clicks.plugin.record();
    clicks.run (silence);
    clicks.studio().stop();
    clicks.studio().wait();
    const auto chain = clicks.file (Part::chain);
    check (silence.getMagnitude (0, block * 100) > 0.1f && chain.getMagnitude (0, chain.getNumSamples()) <= 0.0f, "no click gets into a recording" + at (rate));
}

void trackChecks (double rate)
{
    constexpr int block = 256;
    const auto seconds = [rate] (double s) { return (int) std::ceil (s * rate); };
    const auto play = [&] (AppRig& rig, double length)
    {
        Buffer audio (2, seconds (length));
        audio.clear();
        rig.studio().play();
        rig.run (audio);
        return audio;
    };

    // Files of other sample rates
    for (const auto other : { 44100.0, 48000.0, 96000.0 })
    {
        AppRig rig ({}, rate, block, {});
        rig.loadTrack (sine (other, 2, 2.0, 1000.0, -12.0), other);
        checkNear (rig.studio().getTrack()->seconds, 2.0, 0.001, "length of a file with " + juce::String (other) + at (rate));
        const auto tone = analyse (play (rig, 1.5), rate, 1000.0, 1.0);
        checkNear (tone.levelDb, -12.0, 0.02, "level of a file with " + juce::String (other) + at (rate));
        check (tone.residualDb < -85.0, "nothing else in a file with " + juce::String (other) + ": " + juce::String (tone.residualDb, 1) + " dB" + at (rate));
    }

    {
        // 40 kHz cannot be heard, and must not turn into something that can.
        AppRig rig ({}, 48000.0, block, {});
        rig.loadTrack (sine (96000.0, 2, 1.0, 40000.0, -6.0), 96000.0);
        Buffer audio (2, 40000);
        audio.clear();
        rig.studio().play();
        rig.run (audio);
        check (toDb (audio.getMagnitude (4800, 30000)) < -80.0, "no aliasing from a file with a higher rate");
    }

    // A loop: exactly as long as it says, without a gap or a click
    {
        AppRig rig ({}, rate, block, {});
        const auto song = noise (2, seconds (2.0), 0.3f);
        rig.loadTrack (song, rate);
        rig.studio().setLoop ({ 0.5, 1.0 });
        const auto audio = play (rig, 3.0);
        const auto first = juce::roundToInt (0.5 * rate), length = first, fade = (int) (0.006 * rate);
        // The jump to the start of the loop is instant while nothing plays.
        check (difference (audio, fade, song, length - 2 * fade, first + fade) < lastBit, "starts at the start of the loop" + at (rate));
        check (difference (audio, length, audio, length - fade, 2 * length) <= 0.0 && difference (audio, length, song, length - 2 * fade, first) < lastBit, "every round is as long as the loop" + at (rate));
        check (rig.studio().isPlaying() && rig.studio().getPosition() >= 0.5 && rig.studio().getPosition() < 1.0, "and it goes on");

        rig.loadTrack (sine (rate, 2, 2.0, 200.0, -12.0), rate, "tone.wav");
        rig.studio().setLoop ({ 0.5, 1.0 });
        check (analyse (play (rig, 3.0), rate, 200.0, 2.5).residualDb < -70.0, "a tone goes round without a click" + at (rate));

        rig.studio().setLoop ({});
        rig.studio().seek (1.9);
        play (rig, 0.3);
        check (! rig.studio().isPlaying() && rig.studio().getPosition() <= 0.0, "without a loop it stops at the end and goes back" + at (rate));
    }

    // Slower, but not lower
    {
        AppRig rig ({}, rate, block, {});
        auto song = sine (rate, 2, 4.0, 440.0, -12.0);
        song.clear (0, seconds (2.0));
        rig.loadTrack (song, rate);
        rig.studio().setSpeed (0.5);
        rig.studio().wait();
        const auto audio = play (rig, 6.0);
        auto begins = 0;
        while (begins < audio.getNumSamples() - 1 && std::abs (audio.getSample (0, begins)) < 0.12f)
            ++begins;
        checkNear (begins / rate, 4.0, 0.06, "what came after 2 s comes after 4 s at half speed" + at (rate));
        const auto tone = analyse (audio, rate, 440.0, 1.0);
        checkNear (tone.levelDb, -12.0, 0.5, "level at half speed" + at (rate));
        check (tone.residualDb < -30.0, "the pitch stays: " + juce::String (tone.residualDb, 1) + " dB" + at (rate));
        checkNear (rig.studio().getPosition(), 3.0, 0.01, "the position counts in the time of the song" + at (rate));
        rig.studio().setSpeed (1.0);
        rig.studio().wait();
        Buffer rest (2, block * 40);
        rest.clear();
        rig.run (rest);
        checkNear (rig.studio().getPosition(), 3.0 + block * 40 / rate, 0.05, "and stays when the speed changes" + at (rate));
    }

    // Another sound card, after the file was deleted
    {
        const auto other = rate > 48000.0 ? 48000.0 : 96000.0;
        AppRig rig ({}, rate, block, {});
        rig.loadTrack (sine (rate, 2, 2.0, 1000.0, -12.0), rate);
        rig.folder.getChildFile ("song.wav").deleteFile();
        rig.plugin.prepareToPlay (other, block);
        rig.studio().update();
        rig.studio().wait();
        check (! rig.studio().getMessage().isError && ! rig.studio().isLoading(), "a track that is loaded needs no file" + at (rate));
        const auto revision = rig.studio().getRevision();
        rig.studio().update();
        check (rig.studio().getRevision() == revision && ! rig.studio().isLoading(), "and is not read again and again" + at (rate));
        Buffer audio (2, (int) (1.5 * other));
        audio.clear();
        rig.studio().play();
        rig.run (audio);
        checkNear (analyse (audio, other, 1000.0, 1.0).levelDb, -12.0, 0.02, "and sounds the same with another sample rate" + at (rate));
    }

    // Not a sound
    AppRig rig ({}, rate, block, {});
    const auto text = rig.folder.getChildFile ("text.wav");
    text.replaceWithText ("hello");
    rig.studio().load (text);
    rig.studio().wait();
    check (rig.studio().getTrack() == nullptr && rig.studio().getMessage().isError, "says that it cannot read a file");
}

/** A dry recording sounds as it did, and can go through other amps. */
void throughTheAmps (double rate)
{
    constexpr int block = 256, length = block * 160;
    AppRig rig ("fado", rate, block, { { "gain", 60.0f } });
    auto audio = sine (rate, 2, length / rate, 196.0, -14.0);
    rig.plugin.reset();
    rig.plugin.record();
    rig.run (audio);
    rig.studio().stop();
    rig.studio().wait();
    const auto before = rig.file (Part::chain);

    rig.studio().load (rig.studio().getTakes().find().front().file (Part::dry));
    rig.studio().wait();
    check (rig.studio().isThroughAmps(), "a dry recording goes through the amps");
    rig.set ([] (auto& s) { s.trackDb = -20.0f; });
    juce::Thread::sleep (20);                                           // the files are sorted by time

    auto live = noise (2, length, 0.1f);                                // somebody plays, which must not be heard
    rig.plugin.reset();
    rig.plugin.record();
    rig.run (live);
    rig.studio().stop();
    rig.studio().wait();
    const auto after = rig.file (Part::chain);
    const auto from = (int) (0.2 * rate);
    check (difference (before, from, after, after.getNumSamples() - from - block, from) < 0.003, "recorded again it is the same, in step: "
           + juce::String (toDb (difference (before, from, after, after.getNumSamples() - from - block, from)), 1) + " dB" + at (rate));
    check (! rig.studio().getTakes().find().front().has (Part::mix), "which makes no mix");

    rig.set ([] (auto& s) { s.dryThroughAmps = false; });
    check (! rig.studio().isThroughAmps(), "or it plays like any other track");
}

void audioThread (double rate)
{
    AppRig rig ({}, rate, 128, {});
    rig.loadTrack (noise (2, (int) rate, 0.1f), rate);
    rig.studio().setLoop ({ 0.1, 0.4 });
    rig.plugin.tempo.metronome = true;
    rig.plugin.record();
    auto audio = noise (2, (int) rate, 0.1f);

    AllocationCounter::count = 0;
    AllocationCounter::active = true;
    rig.run (audio);
    AllocationCounter::active = false;
    check (AllocationCounter::count == 0, "recording allocates no memory on the audio thread: " + juce::String (AllocationCounter::count));
    rig.studio().stop();
    rig.studio().wait();

    // What the waveform on the screen gets
    std::vector<Studio::Column> columns (4096);
    const auto count = rig.studio().pullColumns (columns.data(), (int) columns.size());
    checkNear (count, Studio::columnsPerSecond, 1.0, "columns in one second" + at (rate));
    check (columns[50].recorded && columns[50].chain.getLength() > 0.05f && columns[50].dry > 0.02f, "with something in them" + at (rate));
}

void studioChecks (double rate)
{
    oneGuitar (rate);
    recording (rate);
    playingAlong (rate);
    trackChecks (rate);
    throughTheAmps (rate);
    audioThread (rate);
}

void studioCost (double)
{
    AppRig rig ({}, 48000.0, 128, {});
    rig.loadTrack (noise (2, 48000 * 20, 0.1f), 48000.0);
    rig.plugin.tempo.metronome = true;
    auto audio = chords();
    const auto start = juce::Time::getMillisecondCounterHiRes();
    rig.studio().play();
    rig.run (audio);
    reportCost (start, "Studio with track and metronome", 2.0);
}

//==============================================================================
void soundFiles (double)
{
    const TemporaryFolder place;
    const auto save = [&place] (const Buffer& audio, double rate, const juce::String& name)
    {
        const auto file = place.folder.getChildFile (name);
        files::writeWav (file, rate, audio.getNumChannels())->writeFromAudioSampleBuffer (audio, 0, audio.getNumSamples());
        return file;
    };

    for (const auto rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
    {
        for (const auto channels : { 1, 2 })
        {
            const auto where = at (rate) + " with " + juce::String (channels) + " channels";
            auto audio = noise (channels, (int) (3.3 * rate), 0.02f);
            const auto tone = sine (rate, channels, 3.3, 500.0, -9.0);
            for (int ch = 0; ch < channels; ++ch)
                audio.addFrom (ch, 0, tone, ch, 0, audio.getNumSamples());

            const auto wav = save (audio, rate, "a.wav"), second = save (audio, rate, "b.wav");
            Buffer original, copy;
            auto found = 0.0;
            readWav (wav, original, found);

            juce::File flac, mp3;
            const auto first = files::convert (wav, files::Format::flac, flac, {});
            check (first.wasOk() && flac.getFileExtension() == ".flac" && ! wav.exists(), "FLAC replaces the WAV" + where + " " + first.getErrorMessage());
            check (readWav (flac, copy, found, &files::formats()) && juce::exactlyEqual (found, rate) && copy.getNumSamples() == original.getNumSamples() && copy.getNumChannels() == channels
                       && maxDifference (copy, original) <= 0.0, "FLAC loses nothing" + where);

            const auto next = files::convert (second, files::Format::mp3, mp3, {});
            check (next.wasOk() && mp3.getFileExtension() == ".mp3" && ! second.exists(), "MP3 replaces the WAV" + where + " " + next.getErrorMessage());
            juce::MemoryBlock bytes;
            mp3.loadFileAsData (bytes);
            const auto byte = [&bytes] (size_t i) { return (int) (juce::uint8) bytes[i]; };
            check (bytes.getSize() > 4 && byte (0) == 0xff && (byte (1) & 0xfe) == 0xfa && byte (2) >> 4 == 14, "MPEG 1 layer 3 with 320 kbit/s" + where);
            checkNear (8.0 * (double) bytes.getSize() / 3.3, 320000.0, 10000.0, "bits per second" + where);
            check (readWav (mp3, copy, found, &files::formats()) && juce::exactlyEqual (found, juce::roundToInt (rate) % 44100 == 0 ? 44100.0 : 48000.0) && copy.getNumChannels() == channels, "can be read" + where);
            checkNear (analyse (copy, found, 500.0, 2.0).levelDb, -9.0, 0.1, "level of the MP3" + where);
            flac.deleteFile();
            mp3.deleteFile();
        }
    }

    // When something goes wrong the WAV stays, and nothing else.
    const auto wav = save (noise (2, 200000, 0.1f), 48000.0, "keep.wav");
    juce::File converted;
    for (const auto format : { files::Format::flac, files::Format::mp3 })
        check (files::convert (wav, format, converted, [] { return true; }).failed() && converted == wav && place.folder.getNumberOfChildFiles (juce::File::findFiles) == 1, "giving up leaves the WAV alone");

    const auto taken = place.folder.getChildFile ("keep.mp3");
    taken.replaceWithText ("something else");
    check (files::convert (wav, files::Format::mp3, converted, {}).failed() && wav.exists() && taken.loadFileAsString() == "something else", "never writes over another file");
    check (files::convert (wav, files::Format::wav, converted, {}).wasOk() && converted == wav && wav.exists(), "WAV is no conversion");
}

void takesChecks (double)
{
    const TemporaryFolder place, elsewhere;
    const auto note = elsewhere.folder.getChildFile ("note.txt");
    Takes takes (note);
    check (takes.getFolder() == Takes::defaultFolder() && takes.getFolder().getFileName() == "Barulheira", "a folder in Music at first");
    takes.setFolder (place.folder);
    check (Takes (note).getFolder() == place.folder, "remembers the folder");
    check (takes.nextName ("Clean/Loud?") == "Take 001 CleanLoud", "a name that every disk takes: " + takes.nextName ("Clean/Loud?"));

    const auto make = [] (const juce::File& file, double seconds, int age)
    {
        files::writeWav (file, 48000.0, 1)->writeFromAudioSampleBuffer (noise (1, (int) (seconds * 48000.0), 0.1f), 0, (int) (seconds * 48000.0));
        file.setLastModificationTime (juce::Time::getCurrentTime() - juce::RelativeTime::seconds (age));
    };

    make (takes.fileFor ("Take 004 A", Part::dry), 1.0, 100);
    make (takes.fileFor ("Take 004 A", Part::chain), 1.0, 100);
    make (takes.fileFor ("Take 009 B", Part::mix), 2.0, 50);
    make (place.folder.getChildFile ("Song.wav"), 0.5, 200);
    place.folder.getChildFile ("notes.txt").replaceWithText ("x");

    auto found = takes.find();
    check (found.size() == 3 && found[0].name == "Take 009 B" && found[1].name == "Take 004 A" && found[2].name == "Song", "one for each recording, the latest first");
    check (found[1].has (Part::dry) && found[1].has (Part::chain) && ! found[1].has (Part::mix) && found[2].has (Part::other) && found[0].file (Part::mix) == takes.fileFor ("Take 009 B", Part::mix), "with its files");
    checkNear (found[0].seconds, 2.0, 1.0e-6, "and its length");
    check (takes.nextName ("C") == "Take 010 C", "counts on");

    check (takes.rename (found[1], "Solo").wasOk() && takes.fileFor ("Solo", Part::dry).exists() && takes.fileFor ("Solo", Part::chain).exists(), "all files of a recording get the new name");
    found = takes.find();
    check (takes.rename (found[0], "solo").failed() && takes.rename (found[0], "  ").failed() && takes.fileFor ("Take 009 B", Part::mix).exists(), "names are not taken twice");
    check (takes.rename (found[2], "Tune").wasOk() && place.folder.getChildFile ("Tune.wav").exists(), "other files too");
}

void remembered (double)
{
    AppRig rig ({}, 48000.0, 256, {});
    rig.plugin.tempo.set (93.5);
    rig.plugin.tempo.beatsPerBar = 7;
    rig.plugin.tempo.levelDb = -20.0f;
    rig.plugin.tempo.metronome = true;
    rig.set ([] (auto& s) { s.guitar = Studio::Guitar::dry; s.mix = false; s.format = files::Format::mp3; s.timingMs = -12.5; s.trackDb = -9.0f; s.dryThroughAmps = false; });
    rig.plugin.setLive (true);
    juce::MemoryBlock state;
    rig.plugin.getStateInformation (state);

    AppRig next ({}, 48000.0, 256, {});
    next.plugin.setStateInformation (state.getData(), (int) state.getSize());
    const auto& s = next.studio().getSettings();
    check (juce::exactlyEqual (next.plugin.tempo.get(), 93.5) && next.plugin.tempo.beatsPerBar == 7 && next.plugin.tempo.levelDb <= -20.0f && ! next.plugin.tempo.metronome, "the app remembers the tempo, and is silent at first");
    check (s.guitar == Studio::Guitar::dry && ! s.mix && s.format == files::Format::mp3 && juce::exactlyEqual (s.timingMs, -12.5) && juce::exactlyEqual (s.trackDb, -9.0f) && ! s.dryThroughAmps, "and how it records");
    check (next.plugin.isLive(), "and the view");

    next.plugin.presets.load (*next.plugin.presets.find ("Heavy/Djent Machine"));
    check (juce::exactlyEqual (next.plugin.tempo.get(), 93.5) && next.plugin.isLive(), "a preset changes none of it");

    for (const auto* broken : { "", "x", "[1]", R"({"guitar":77,"format":-3,"timing":1e9,"level":"x"})" })
    {
        const auto read = Studio::Settings::fromText (broken);
        check ((int) read.guitar <= 2 && (int) read.format >= 0 && read.timingMs <= Studio::Settings::mostTimingMs && read.trackDb <= Studio::Settings::loudestDb, "survives broken settings");
    }

    // In a DAW there is none of it.
    Rig daw ({}, 48000.0, 2, 256, {});
    daw.plugin.record();
    check (! daw.plugin.isApp() && ! daw.plugin.studio.isRecording(), "a DAW does the recording itself");
    daw.plugin.getStateInformation (state);
    check (! state.toString().contains ("beatsPerBar"), "and its projects know nothing about it");
}
}

std::vector<TestGroup> studioTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };
    return { { "Tempo", rates, tempoChecks }, { "Studio", rates, studioChecks }, { "Studio cost", {}, studioCost }, { "Sound files", {}, soundFiles },
             { "Takes", {}, [] (double r) { takesChecks (r); taps (r); remembered (r); } } };
}
