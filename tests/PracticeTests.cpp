// What helps to practise, only in the app: count-in, trainer and drums.

#include "AppTesting.h"

#include <set>

namespace
{
using barulheira::Drums;
using barulheira::DrumSong;
using barulheira::Groove;
using barulheira::Kit;
using barulheira::Part;
using barulheira::Studio;
using barulheira::Trainer;

constexpr double lastBit = 1.0 / (1 << 23);

juce::String at (double rate)       { return " at " + juce::String (rate); }

double difference (const Buffer& a, int from, const Buffer& b, int count, int firstOfB = 0)
{
    auto worst = 0.0;
    for (int ch = 0; ch < juce::jmin (a.getNumChannels(), b.getNumChannels()); ++ch)
        for (int i = 0; i < count; ++i)
            worst = juce::jmax (worst, (double) std::abs (a.getSample (ch, from + i) - b.getSample (ch, firstOfB + i)));
    return worst;
}

Buffer silence (double rate, double seconds)
{
    Buffer b (2, (int) (seconds * rate));
    b.clear();
    return b;
}

/** Where sounds begin after some silence. */
std::vector<int> onsets (const Buffer& audio, double rate, double gap = 0.1)
{
    std::vector<int> found;
    auto previous = -(int) rate;

    for (int i = 0; i < audio.getNumSamples(); ++i)
    {
        if (std::abs (audio.getSample (0, i)) > 0.0f)
        {
            if (i - previous > gap * rate)
                found.push_back (i);
            previous = i;
        }
    }

    return found;
}

int sampleOfBeat (double beat, double bpm, double rate)     { return (int) std::ceil (beat * 60.0 / bpm * rate - 1.0e-6); }

//==============================================================================
void countIn (double rate)
{
    constexpr double bpm = 137.0;
    constexpr int roundTrip = 333;

    for (const auto block : { 77, 256, 1024 })
    {
        for (const auto bars : { 1, 2 })
        {
            const auto where = " with blocks of " + juce::String (block) + " and " + juce::String (bars) + " bars" + at (rate);
            AppRig rig ("pelo", rate, block, { { "on", 0.0f }, { "mono", 0.0f } });
            rig.plugin.tempo.set (bpm);
            rig.studio().roundTrip = roundTrip;
            rig.set ([bars] (auto& s) { s.countIn = bars; });

            const auto start = sampleOfBeat (4.0 * bars, bpm, rate);
            const auto input = noise (2, start + (int) (0.7 * rate), 0.1f);
            auto audio = input;
            rig.plugin.record();
            check (rig.studio().isRecording() && rig.studio().isCounting(), "counts first" + where);
            rig.run (audio, 0, block);
            check (rig.studio().getCount() == 4 * bars && rig.studio().getRecordedSeconds() <= 0.0, "shows how many beats are left" + where);
            rig.run (audio, block);
            check (! rig.studio().isCounting() && rig.studio().getCount() == 0, "and is done" + where);
            rig.studio().stop();
            rig.studio().wait();

            const auto dry = rig.file (Part::dry), chain = rig.file (Part::chain);
            check (dry.getNumSamples() > (int) (0.5 * rate) && difference (input, start + roundTrip, dry, dry.getNumSamples()) <= lastBit, "the recording starts with the first beat, for somebody who hears it" + where);
            check (difference (dry, 0, chain, chain.getNumSamples()) <= 1.0e-4, "without clicks" + where);
        }
    }

    // The clicks, also while the metronome is off
    AppRig rig ({}, rate, 256, {});
    const auto song = noise (2, (int) rate, 0.2f);
    rig.loadTrack (song, rate);
    rig.plugin.tempo.set (bpm);
    rig.plugin.tempo.beatsPerBar = 3;
    rig.set ([] (auto& s) { s.countIn = 1; });
    const auto start = sampleOfBeat (3.0, bpm, rate), fade = (int) (0.006 * rate);
    auto audio = silence (rate, 2.0);
    rig.studio().play();
    check (! rig.studio().isPlaying() && rig.studio().isCounting(), "a track is counted in too" + at (rate));
    rig.run (audio);
    check (difference (audio, start + fade, song, (int) (0.6 * rate), fade) <= 2.0 * lastBit, "and starts exactly with the bar" + at (rate));
    const auto clicks = onsets (audio, rate);
    check (clicks.size() >= 4 && clicks[1] - 1 == sampleOfBeat (1.0, bpm, rate) && clicks[2] - 1 == sampleOfBeat (2.0, bpm, rate), "three clicks" + at (rate));
    check (audio.getMagnitude (start - (int) (0.2 * rate), (int) (0.19 * rate)) <= 0.0f, "nothing just before" + at (rate));

    // Changing one's mind
    rig.studio().stop();
    rig.studio().seek (0.0);
    audio.clear();
    rig.run (audio, 0, 2560);
    rig.plugin.record();
    rig.run (audio, 2560, 25600);
    rig.studio().stop();
    audio.clear();
    rig.run (audio);
    rig.studio().wait();
    check (! rig.studio().isCounting() && ! rig.studio().isPlaying() && ! rig.studio().isRecording() && rig.studio().getTakes().find().size() == 1 && ! rig.studio().getMessage().isError, "stop ends the count, and leaves nothing" + at (rate));
    check (audio.getMagnitude (256, audio.getNumSamples() - 256) <= 0.0f, "silence then" + at (rate));

    // While it plays there is nothing to count.
    rig.set ([] (auto& s) { s.countIn = 0; });
    rig.studio().play();
    rig.run (audio, 0, 2560);
    rig.set ([] (auto& s) { s.countIn = 2; });
    rig.plugin.record();
    rig.run (audio, 2560, 5120);
    check (! rig.studio().isCounting() && rig.studio().getRecordedSeconds() > 0.0, "a recording into a playing track starts at once" + at (rate));
}

//==============================================================================
void songTrainer (double rate)
{
    constexpr int block = 256;
    constexpr double from = 0.5, to = 1.0, level = 0.25;
    AppRig rig ({}, rate, block, {});
    rig.loadTrack (sine (rate, 2, 2.0, 200.0, -12.04), rate);
    rig.studio().setLoop ({ from, to });
    rig.set ([] (auto& s) { s.trainer.on = true; s.trainer.fromSpeed = 0.5; s.trainer.toSpeed = 1.0; s.trainer.speedStep = 0.25; s.trainer.rounds = 2; });
    rig.studio().wait();
    check (rig.studio().trainsSpeed() && juce::exactlyEqual (rig.studio().getSpeed(), 0.5), "starts with its first speed" + at (rate));

    std::vector<double> rounds;         // their lengths
    auto last = 0.0, length = 0.0;
    std::vector<float> all;
    const auto play = [&] (double seconds, bool waits)
    {
        for (int blocks = (int) (seconds * rate / block); --blocks >= 0;)
        {
            Buffer audio (2, block);
            audio.clear();
            rig.run (audio);
            all.insert (all.end(), audio.getReadPointer (0), audio.getReadPointer (0) + block);
            length += block / rate;

            if (const auto now = rig.studio().getPosition(); now < std::exchange (last, now))
            {
                rounds.push_back (length);
                length = 0.0;
            }

            if (waits && blocks % 20 == 0)
                rig.studio().wait();
        }
    };

    // Before it starts, the loop is where it was.
    rig.studio().seek (from);
    rig.studio().play();
    play (5.2, true);
    const double expected[] { 1.0, 1.0, 0.5 / 0.75, 0.5 / 0.75, 0.5, 0.5 };
    check (rounds.size() >= 6, "goes round: " + juce::String (rounds.size()) + at (rate));
    for (size_t i = 0; i < juce::jmin (rounds.size(), std::size (expected)); ++i)
        checkNear (rounds[i], expected[i], 2.0 * block / rate, "round " + juce::String (i + 1) + " in seconds" + at (rate));
    check (juce::exactlyEqual (rig.studio().getSpeed(), 1.0) && rig.studio().isPlaying(), "ends at full speed, and goes on" + at (rate));

    // Not a gap and not a click, also where the speed changes
    auto steepest = 0.0, quietest = 1.0;
    const auto window = (int) (0.010 * rate);
    for (size_t i = (size_t) (0.02 * rate); i + (size_t) window < all.size(); ++i)
        steepest = juce::jmax (steepest, (double) std::abs (all[i + 1] - all[i]));
    for (size_t i = (size_t) (0.02 * rate); i + (size_t) window < all.size(); i += (size_t) window / 2)
        quietest = juce::jmin (quietest, (double) *std::max_element (all.begin() + (long) i, all.begin() + (long) i + window));
    check (steepest < 1.3 * level * (juce::MathConstants<double>::twoPi * 200.0 + 2.0 / 0.005) / rate, "no click: " + juce::String (steepest, 4) + at (rate));
    check (quietest > 0.3 * level, "no gap: " + juce::String (quietest, 4) + at (rate));

    // If the next speed is not ready, the same one goes on.
    rig.studio().stop();
    rig.studio().setSpeed (0.5);
    rig.studio().wait();
    rig.studio().seek (from);
    play (0.1, false);
    juce::Thread::sleep (300);          // it is ready now, but nobody has handed it over
    rig.studio().setSpeed (0.6);
    rig.studio().wait();
    rounds.clear();
    rig.studio().play();

    // A recording keeps its speed. Less than the 4 seconds that it can hold back, because the disk gets no time here.
    rig.plugin.record();
    const auto speed = rig.studio().getSpeed();
    play (3.8, true);
    check (rounds.size() >= 4 && juce::exactlyEqual (rig.studio().getSpeed(), speed), "a recording keeps its speed: " + juce::String (rounds.size()) + " rounds, " + juce::String (speed) + " and then " + juce::String (rig.studio().getSpeed())
                                                                                      + ", " + rig.studio().getMessage().text + at (rate));
    rig.studio().stop();
    rig.studio().wait();

    // Without the loop it needs the whole song again, and repeats all of it.
    rig.studio().setLoop ({});
    rig.studio().wait();
    rig.studio().seek (1.5);
    rig.studio().play();
    rounds.clear();
    play (1.5, true);
    check (rounds.size() == 1 && rig.studio().isPlaying(), "without a loop it repeats the song" + at (rate));

    rig.set ([] (auto& s) { s.trainer.on = false; });
    rig.studio().wait();
    rig.studio().seek (1.9);
    play (1.0, true);
    check (! rig.studio().isPlaying() && ! rig.studio().trainsSpeed(), "without the trainer it stops at the end" + at (rate));
}

void tempoTrainer (double rate)
{
    constexpr int block = 256;
    AppRig rig ({}, rate, block, {});
    rig.set ([] (auto& s) { s.trainer.on = true; s.trainer.fromTempo = 240.0; s.trainer.toTempo = 290.0; s.trainer.tempoStep = 30.0; s.trainer.bars = 2; });
    rig.plugin.setMetronome (true);
    checkNear (rig.plugin.tempo.get(), 240.0, 0.0, "the metronome starts with the first tempo");
    auto audio = silence (rate, 6.0);
    rig.run (audio);
    const auto clicks = onsets (audio, rate);
    check (clicks.size() > 24, "clicks" + at (rate));

    for (size_t i = 1; i < juce::jmin (clicks.size(), (size_t) 24); ++i)
        checkNear ((clicks[i] - clicks[i - 1]) / rate, 60.0 / (i <= 8 ? 240.0 : i <= 16 ? 270.0 : 290.0), (block + 2) / rate, "beat " + juce::String (i) + " climbs every two bars" + at (rate));

    checkNear (rig.plugin.tempo.get(), 290.0, 0.0, "up to its goal");
}

//==============================================================================
std::shared_ptr<const Kit> kitAt (double rate)
{
    static std::map<double, std::shared_ptr<const Kit>> kits;
    auto& kit = kits[rate];
    if (kit == nullptr)
        kit = Kit::load (rate, {});
    return kit;
}

DrumSong songOf (std::vector<DrumSong::Part> parts)
{
    DrumSong song;
    song.usesParts = true;
    song.parts = std::move (parts);
    return song;
}

void grooves (double)
{
    juce::String problem;
    const auto all = Groove::parse (Kit::readText ("grooves_txt"), problem);
    check (problem.isEmpty(), "studio/grooves.txt: " + problem);

    std::map<juce::String, int> styles;
    std::set<juce::String> paths;
    for (const auto& groove : all)
    {
        ++styles[groove.style];
        paths.insert (groove.path());
        check (groove.fastest > groove.slowest && groove.slowest >= 30, "a tempo for " + groove.path());
        for (const auto& way : groove.ways)
            for (const auto& bar : way)
                check (! bar.empty() && std::is_sorted (bar.begin(), bar.end(), [] (const auto& a, const auto& b) { return a.beat < b.beat; }) && bar.back().beat < groove.beats, "bars of " + groove.path());
    }
    check (styles.size() == 12 && paths.size() == 36 && std::all_of (styles.begin(), styles.end(), [] (const auto& s) { return s.second == 3; }), "12 styles with 3 grooves each");

    for (const auto* broken : { "== Rock | A | 4 | 4", "== Rock | X | 4 | 4 | 90-100\nA\nkick X...", "== Rock | X | 4 | 4 | 90-100\nA\ngong X... X... X... X...", "kick X...", "== Rock | X | 4 | 4 | 90-100\nA\nkick X... X... X... X..q" })
    {
        Groove::parse (broken, problem);
        check (problem.isNotEmpty(), "says what is wrong with " + juce::String (broken));
    }

    for (const auto* broken : { "", "x", "[1]", R"({"way":7,"parts":[1,{"bars":-3,"way":9},{"bars":1e9}],"groove":[]})" })
    {
        const auto song = DrumSong::fromVar (juce::JSON::parse (broken));
        check (song.way <= 1 && std::all_of (song.parts.begin(), song.parts.end(), [] (const auto& p) { return p.bars >= 1 && p.bars <= DrumSong::mostBars && p.way <= 1; }), "survives broken songs");
    }

    auto song = songOf ({ { "Intro", "Rock/Straight", 0, 4, true }, { "Verse", "Blues/Texas", 1, 8, false } });
    song.fillEvery = 4;
    check (DrumSong::fromVar (juce::JSON::parse (juce::JSON::toString (song.toVar()))) == song, "a song can be saved");
}

void drumChecks (double rate)
{
    const auto kit = kitAt (rate);
    check (kit != nullptr, "there is a kit");
    if (kit == nullptr)
        return;

    // Bars start on their samples, and parts and fills come where they should.
    const auto song = songOf ({ { "Intro", "Rock/Straight", 0, 2, true }, { "Verse", "Three four/Waltz", 1, 3, false }, { "Chorus", "Blues/Shuffle", 0, 2, true } });
    constexpr double bpm = 187.0;
    Drums drums;
    drums.prepare (rate);
    drums.set (song);
    drums.setKit (kit);

    struct Bar { int sample, part, bar; bool fill; bool operator== (const Bar&) const = default; };
    const auto listen = [&] (double seconds)
    {
        std::vector<Bar> bars;
        auto audio = silence (rate, seconds);
        drums.start();

        for (int i = 0; i < audio.getNumSamples(); ++i)
        {
            float* data[] { audio.getWritePointer (0, i), audio.getWritePointer (1, i) };
            const auto before = drums.getBar() + 100 * drums.getPart();
            const auto goesOn = drums.process (data, 2, 1, bpm);

            if (i == 0 || drums.getBar() + 100 * drums.getPart() != before)
                bars.push_back ({ i, drums.getPart(), drums.getBar(), drums.isInFill() });
            if (! goesOn)
                break;
        }
        return bars;
    };

    const auto beat = [rate] (double beats) { return sampleOfBeat (beats, bpm, rate); };
    const std::vector<Bar> expected { { beat (0), 0, 0, false }, { beat (4), 0, 1, true }, { beat (8), 1, 0, false }, { beat (11), 1, 1, false }, { beat (14), 1, 2, false }, { beat (17), 2, 0, false }, { beat (21), 2, 1, true } };
    const auto heard = listen (60.0 / bpm * 25.0 + 0.1);
    check (heard == expected, "every bar on its sample, with its fill" + at (rate));

    // The same with every size of block, and it ends by itself.
    const auto whole = Drums::render (song, kit, rate, bpm, 0);
    for (const auto block : { 1, 100, 4096 })
    {
        drums.prepare (rate);
        auto audio = whole;
        audio.clear();
        drums.start();
        auto goesOn = true;
        for (int i = 0; i < audio.getNumSamples() && goesOn; i += block)
        {
            float* data[] { audio.getWritePointer (0, i), audio.getWritePointer (1, i) };
            goesOn = drums.process (data, 2, juce::jmin (block, audio.getNumSamples() - i), bpm);
        }
        check (maxDifference (audio, whole) <= 0.0 && ! goesOn, "blocks of " + juce::String (block) + " sound the same" + at (rate));
        if (block == 1 && rate > 50000.0)
            break;
    }
    check (whole.getMagnitude (0, whole.getNumSamples()) > 0.2f && whole.getMagnitude (whole.getNumSamples() - 100, 100) < 1.0e-3f, "and ring out" + at (rate));

    // Jumps, repeats and fills by hand
    drums.prepare (rate);
    drums.jumpTo (2);
    drums.repeat (2);
    auto bars = listen (60.0 / bpm * 15.5);
    check (bars.size() == 4 && std::all_of (bars.begin(), bars.end(), [] (const Bar& b) { return b.part == 2; }), "starts with the wanted part, and repeats it" + at (rate));
    drums.repeat (-1);
    drums.jumpTo (0);
    drums.playFill();
    bars = listen (60.0 / bpm * 4.5);
    check (bars.size() == 2 && bars[0].part == 0 && bars[0].fill && ! drums.isFillComing(), "a fill comes when it is wanted" + at (rate));

    // One groove without an end
    DrumSong groove;
    groove.groove = "Funk/Pocket";
    groove.fillEvery = 2;
    drums.prepare (rate);
    drums.set (groove);
    bars = listen (60.0 / bpm * 20.5);
    check (bars.size() == 6 && ! bars[0].fill && bars[1].fill && bars[3].fill && ! bars[4].fill, "one groove goes on, with a fill now and then" + at (rate));
}

void withDrums (double rate)
{
    constexpr double bpm = 151.0;
    constexpr int block = 256, roundTrip = 500;
    AppRig rig ("pelo", rate, block, { { "on", 0.0f }, { "mono", 0.0f } });
    rig.plugin.tempo.set (bpm);
    rig.studio().roundTrip = roundTrip;
    const auto song = songOf ({ { "A", "Rock/Straight", 0, 1, true }, { "B", "Metal/Gallop", 1, 1, false } });
    rig.set ([&song] (auto& s) { s.backing = Studio::Backing::drums; s.drums = song; s.countIn = 1; s.drumsDb = -6.0f; });
    auto none = silence (rate, 0.1);
    rig.run (none);
    rig.studio().wait();
    check (rig.studio().hasBacking(), "the drums are ready" + at (rate));

    const auto start = sampleOfBeat (4.0, bpm, rate);
    const auto level = juce::Decibels::decibelsToGain (-6.0f);
    const auto exported = Drums::render (song, kitAt (rate), rate, bpm, 0);
    auto expected = exported;
    expected.applyGain (level);
    auto audio = silence (rate, 12.0 * 60.0 / bpm + 6.0);
    const auto input = noise (2, audio.getNumSamples(), 0.05f);
    auto played = input;
    rig.plugin.record();
    rig.run (played);
    check (! rig.studio().isPlaying(), "the drums stop after the last part" + at (rate));
    rig.studio().stop();
    rig.studio().wait();

    const auto dry = rig.file (Part::dry), chain = rig.file (Part::chain), mix = rig.file (Part::mix);
    const auto count = juce::jmin (expected.getNumSamples(), mix.getNumSamples()) - 10 * block;
    check (difference (input, start + roundTrip, dry, dry.getNumSamples()) <= lastBit, "the dry guitar has no drums in it" + at (rate));
    check (difference (dry, 0, chain, chain.getNumSamples()) <= 1.0e-4, "and neither has the chain" + at (rate));

    auto worst = 0.0;
    for (int ch = 0; ch < 2; ++ch)
        for (int i = 0; i < juce::jmin (count, chain.getNumSamples()); ++i)
            worst = juce::jmax (worst, (double) std::abs (mix.getSample (ch, i) - chain.getSample (ch, i) - expected.getSample (ch, i)));
    check (worst < 1.0e-4, "the mix has both, exactly in step: " + juce::String (toDb (worst), 1) + " dB" + at (rate));

    // What is heard is what is exported.
    rig.set ([] (auto& s) { s.countIn = 0; });
    none.clear();
    rig.run (none);
    rig.studio().play();
    rig.run (audio);
    const auto apart = difference (audio, 0, expected, juce::jmin (audio.getNumSamples(), expected.getNumSamples()));
    check (apart <= 1.0e-6, "the first beat comes at once: " + juce::String (toDb (apart), 1) + " dB" + at (rate));
    rig.studio().exportDrums (bpm);
    rig.studio().wait();
    Buffer file;
    auto fileRate = 0.0;
    check (readWav (rig.folder.getChildFile ("Drums song 151 BPM.wav"), file, fileRate) && maxDifference (file, exported) <= lastBit, "the drums can be exported" + at (rate));

    // Into the middle: the recording begins with the next bar.
    audio.clear();
    rig.studio().play();
    rig.run (audio, 0, block * 20);
    rig.plugin.record();
    const auto before = rig.studio().getRecordedSeconds();
    rig.run (audio, block * 20, block * 21);
    check (before <= 0.0 && rig.studio().getRecordedSeconds() <= 0.0 && rig.studio().getCount() > 0, "waits for the bar" + at (rate));
    rig.run (audio, block * 21, start + block * 50);
    rig.studio().stop();
    rig.run (audio, start + block * 50, start + block * 54);
    rig.studio().wait();
    const auto late = rig.file (Part::mix);
    const auto off = difference (late, 0, expected, block * 40, start);
    check (off <= 1.0e-4, "and begins exactly there: " + juce::String (toDb (off), 1) + " dB" + at (rate));

    // Silence after stop
    audio.clear();
    rig.run (audio, 0, block * 20);
    check (audio.getMagnitude (0, block * 20) <= 0.0f, "stop is stop" + at (rate));

    // The metronome counts the beats of the groove.
    rig.set ([] (auto& s) { s.drums.usesParts = false; s.drums.groove = "Three four/Waltz"; s.drumsDb = -40.0f; });
    none.clear();
    rig.run (none);
    rig.plugin.setMetronome (true);
    rig.studio().play();
    audio.clear();
    rig.run (audio);
    const auto clicks = onsets (audio, rate);
    check (clicks.size() > 7, "clicks" + at (rate));
    for (size_t i = 0; i < juce::jmin (clicks.size(), (size_t) 7); ++i)
    {
        auto crossings = 0;
        for (int k = clicks[i]; k < clicks[i] + (int) (0.010 * rate); ++k)
            crossings += audio.getSample (0, k) * audio.getSample (0, k + 1) < 0.0f ? 1 : 0;
        checkNear (crossings, i % 3 == 0 ? 30.0 : 20.0, 1.0, "the metronome follows the groove, click " + juce::String (i) + at (rate));
    }

    // Another sound card: the drums of the old sample rate would be too fast or too slow.
    rig.plugin.setMetronome (false);
    rig.set ([&song] (auto& s) { s.drums = song; s.drumsDb = -6.0f; });
    const auto other = rate > 48000.0 ? 48000.0 : 96000.0;
    rig.plugin.prepareToPlay (other, block);
    check (! rig.studio().hasBacking(), "no drums before those for the new sample rate are there" + at (rate));
    rig.studio().play();
    auto wrong = silence (other, 1.0);
    rig.run (wrong);
    check (wrong.getMagnitude (0, wrong.getNumSamples()) <= 0.0f, "and nothing plays at the wrong speed" + at (rate));
    rig.studio().stop();
    rig.studio().update();
    rig.studio().wait();
    check (rig.studio().hasBacking(), "then they come" + at (rate));
    auto right = Drums::render (song, kitAt (other), other, bpm, 0);
    right.applyGain (level);
    wrong.clear();
    rig.run (wrong, 0, block * 20);
    wrong.clear();
    rig.studio().play();
    rig.run (wrong);
    check (difference (wrong, 0, right, wrong.getNumSamples()) <= 1.0e-6, "at the right speed" + at (rate));
    rig.studio().stop();
    rig.plugin.prepareToPlay (rate, block);
    rig.studio().update();
    rig.studio().wait();
    rig.studio().play();

    AllocationCounter::count = 0;
    AllocationCounter::active = true;
    rig.run (audio);
    AllocationCounter::active = false;
    check (AllocationCounter::count == 0, "drums allocate no memory on the audio thread: " + juce::String (AllocationCounter::count));
}

void practice (double rate)
{
    countIn (rate);
    songTrainer (rate);
    tempoTrainer (rate);
}

void drummer (double rate)
{
    drumChecks (rate);
    withDrums (rate);
}

void drumCost (double)
{
    AppRig rig ({}, 48000.0, 128, {});
    rig.plugin.tempo.set (180.0);
    rig.set ([] (auto& s) { s.backing = Studio::Backing::drums; s.drums.groove = "Metal/Double kick"; });
    Buffer none (2, 1024);
    none.clear();
    rig.run (none);
    rig.studio().wait();
    auto audio = chords();
    rig.studio().play();
    const auto start = juce::Time::getMillisecondCounterHiRes();
    rig.run (audio);
    reportCost (start, "Drums with everything", 3.0);

    const auto loading = juce::Time::getMillisecondCounterHiRes();
    const auto kit = Kit::load (96000.0, {});
    const auto took = juce::Time::getMillisecondCounterHiRes() - loading;
    std::cout << "loading the kit at 96 kHz: " << took << " ms" << std::endl;
    check (kit != nullptr && took < 6000.0, "the kit is there soon");
}

/** How loud every groove is. Not a check of taste, only of mistakes. */
void levels (double)
{
    const auto kit = kitAt (48000.0);
    for (const auto& groove : Groove::all())
    {
        for (int way = 0; way < 2; ++way)
        {
            DrumSong song;
            song.groove = groove.path();
            song.way = way;
            const auto audio = Drums::render (song, kit, 48000.0, 0.5 * (groove.slowest + groove.fastest), 4);
            const auto peak = toDb (audio.getMagnitude (0, audio.getNumSamples())), loud = toDb (audio.getRMSLevel (0, 0, audio.getNumSamples() - 5 * 48000));
            check (peak < 3.0 && peak > -12.0 && loud > -36.0 && loud < -14.0, groove.path() + (way == 0 ? " A" : " B") + ": peak " + juce::String (peak, 1) + " dB, " + juce::String (loud, 1) + " dB");
            std::cout << groove.path() << (way == 0 ? " A" : " B") << "  peak " << juce::String (peak, 1) << "  rms " << juce::String (loud, 1) << std::endl;
        }
    }
}
}

std::vector<TestGroup> practiceTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };
    return { { "Practice", rates, practice }, { "Drums", rates, drummer }, { "Drum grooves", {}, [] (double r) { grooves (r); levels (r); } }, { "Drums cost", {}, drumCost } };
}
