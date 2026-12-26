#include "Studio.h"

namespace barulheira
{
namespace
{
constexpr double fadeSeconds = 0.005;               // when the track starts, stops, jumps or repeats
constexpr double marginSeconds = 0.3;               // around a part that is slowed down alone
constexpr double tinyBeat = 1.0e-9;
constexpr int exportedBars = 8;                     // of a groove
constexpr juce::int64 leastFreeBytes = 200 << 20;

bool has (Studio::Guitar guitar, Studio::Guitar part)   { return guitar == Studio::Guitar::both || guitar == part; }
}

juce::String Studio::Settings::toText() const
{
    auto* object = new juce::DynamicObject();
    const juce::var all (object);
    object->setProperty ("guitar", (int) guitar);
    object->setProperty ("mix", mix);
    object->setProperty ("format", (int) format);
    object->setProperty ("timing", timingMs);
    object->setProperty ("level", trackDb);
    object->setProperty ("through", dryThroughAmps);
    object->setProperty ("backing", (int) backing);
    object->setProperty ("countIn", countIn);
    object->setProperty ("trainer", trainer.toVar());
    object->setProperty ("drumsLevel", drumsDb);
    object->setProperty ("drums", drums.toVar());
    return juce::JSON::toString (all, true);
}

Studio::Settings Studio::Settings::fromText (const juce::String& text)
{
    Settings s;
    const auto all = juce::JSON::parse (text);

    if (! all.isObject())
        return s;

    s.guitar = (Guitar) juce::jlimit (0, 2, (int) all.getProperty ("guitar", (int) s.guitar));
    s.mix = all.getProperty ("mix", s.mix);
    s.format = (sound_files::Format) juce::jlimit (0, 2, (int) all.getProperty ("format", (int) s.format));
    s.timingMs = juce::jlimit (-mostTimingMs, mostTimingMs, (double) all.getProperty ("timing", s.timingMs));
    s.trackDb = juce::jlimit (quietestDb, loudestDb, (float) all.getProperty ("level", s.trackDb));
    s.dryThroughAmps = all.getProperty ("through", s.dryThroughAmps);
    s.backing = (Backing) juce::jlimit (0, 1, (int) all.getProperty ("backing", (int) s.backing));
    s.countIn = juce::jlimit (0, longestCountIn, (int) all.getProperty ("countIn", s.countIn));
    s.trainer = Trainer::fromVar (all.getProperty ("trainer", {}));
    s.drumsDb = juce::jlimit (quietestDb, loudestDb, (float) all.getProperty ("drumsLevel", s.drumsDb));
    s.drums = DrumSong::fromVar (all.getProperty ("drums", {}));
    return s;
}

//==============================================================================
Studio::Studio (juce::File folderNote) : takes (std::move (folderNote))
{
}

Studio::~Studio()
{
    stopTimer();
    finish();
}

void Studio::later (std::function<void()> action)
{
    const juce::ScopedLock lock (resultLock);
    results.push_back (std::move (action));
}

void Studio::say (const juce::String& text, bool isError)
{
    message = { text, isError };
    changed();
}

void Studio::setSettings (const Settings& s)
{
    const auto before = std::exchange (settings, s);

    // What is recorded now goes on as it began.
    if (isRecording())
        settings.backing = before.backing;

    trackGain = juce::Decibels::decibelsToGain (settings.trackDb, Settings::quietestDb);
    drumGain = juce::Decibels::decibelsToGain (settings.drumsDb, Settings::quietestDb);

    if (! (settings.drums == before.drums))
        drums.set (settings.drums);

    if (settings.backing != before.backing)
    {
        counting = playing = false;
        withDrums = settings.backing == Backing::drums;
    }

    through = isThroughAmps();

    if (settings.backing != before.backing || ! (settings.trainer == before.trainer))
        startTrainer (settings.trainer.on && (! before.trainer.on || ! juce::exactlyEqual (settings.trainer.fromSpeed, before.trainer.fromSpeed)));

    changed();
}

/** After its settings or what there is to play have changed. fromStart: with its first speed. */
void Studio::startTrainer (bool fromStart)
{
    const auto& trainer = settings.trainer;
    roundsPerStep = trainsSpeed() ? trainer.rounds : 0;
    barsPerStep = trainsTempo() ? trainer.bars : 0;
    tempoStep = trainer.tempoStep;
    tempoGoal = trainer.toTempo;
    round = 0;
    setRange();

    if (source == nullptr)
        return;

    if (trainsSpeed() && fromStart && ! isRecording())
    {
        speed = trainer.fromSpeed;
        makeSound();
    }
    else
    {
        checkSound();
    }
}

/** Tells the audio thread what to repeat. */
void Studio::setRange()
{
    const auto range = loop.isEmpty() && trainsSpeed() ? juce::Range<double> (0.0, track->seconds) : loop;
    played = Loop { (float) range.getStart(), (float) range.getEnd() };
}

//==============================================================================
/** The parts of a mix are in the temporary folder until it is done, and that can be another disk. */
bool Studio::isDiskFull() const
{
    return juce::jmin (takes.getFolder().getBytesFreeOnVolume(), juce::File::getSpecialLocation (juce::File::tempDirectory).getBytesFreeOnVolume()) < leastFreeBytes;
}

void Studio::record (const juce::String& preset, int delay, bool dryIsSingle)
{
    const auto sampleRate = rate.load();
    const auto channels = outputs.load();

    if (isRecording())
        return;

    if (sampleRate <= 0.0 || channels < 1)
        return say ("No sound card is open. Choose one in the audio settings.", true);

    if (! takes.getFolder().createDirectory())
        return say ("Cannot make the folder " + takes.getFolder().getFullPathName() + ".", true);

    if (isDiskFull())
        return say ("The disk is almost full.", true);

    writing.startThread (juce::Thread::Priority::high);

    auto fresh = std::make_unique<Recording>();
    const auto name = recordingName = takes.nextName (preset);
    const auto withMix = settings.mix && hasBacking() && ! isThroughAmps();
    auto ok = true;

    const auto open = [&] (juce::File& file, const juce::File& target, int count)
    {
        file = target;
        auto writer = sound_files::writeWav (file, sampleRate, count);
        ok = ok && writer != nullptr;

        if (writer == nullptr)
            return std::unique_ptr<juce::AudioFormatWriter::ThreadedWriter>();

        auto threaded = std::make_unique<juce::AudioFormatWriter::ThreadedWriter> (writer.release(), writing, (int) (bufferSeconds * sampleRate));
        threaded->setFlushInterval ((int) (5.0 * sampleRate));          // after a crash the file is good up to there
        return threaded;
    };

    fresh->delay = delay;
    fresh->delayWithTrack = juce::jmax (0, delay + roundTrip + juce::roundToInt (0.001 * settings.timingMs * sampleRate));
    fresh->keepChain = has (settings.guitar, Guitar::chain);

    if (has (settings.guitar, Guitar::dry))
        fresh->dry = open (fresh->dryFile, takes.fileFor (name, Part::dry), dryIsSingle ? 1 : channels);

    if (fresh->keepChain || withMix)
        fresh->chain = open (fresh->chainFile, fresh->keepChain ? takes.fileFor (name, Part::chain) : juce::File::createTempFile (".wav"), channels);

    if (withMix)
    {
        fresh->track = open (fresh->trackFile, juce::File::createTempFile (".wav"), channels);
        fresh->mixFile = takes.fileFor (name, Part::mix);
    }

    if (! ok)
    {
        for (auto* writer : { &fresh->dry, &fresh->chain, &fresh->track })
            *writer = nullptr;

        for (const auto& file : { fresh->dryFile, fresh->chainFile, fresh->trackFile })
            if (file != juce::File())
                file.deleteFile();

        return say ("Cannot write into " + takes.getFolder().getFullPathName() + ".", true);
    }

    interrupted = false;
    say (inputIsOff ? "Recording, but the input is off. Switch it on below." : "Recording", inputIsOff);

    if (settings.countIn > 0 && ! playing)
        startCounting();

    const juce::SpinLock::ScopedLockType lock (takeLock);
    take = std::move (fresh);
}

void Studio::stop()
{
    const auto wasCounting = counting.exchange (false);
    playing = false;
    countLeft = 0;

    if (isRecording())
        stopRecording ({ wasCounting ? "" : "Saved", false });
}

void Studio::startCounting()
{
    countBars = settings.countIn;
    counting = true;
}

double Studio::getRecordedSeconds() const
{
    return take != nullptr && rate > 0.0 ? take->samples / rate.load() : 0.0;
}

void Studio::stopRecording (const Message& reason)
{
    std::shared_ptr<Recording> done;
    {
        const juce::SpinLock::ScopedLockType lock (takeLock);
        done = std::move (take);
    }

    ++saving;
    say (reason.isError || reason.text.isEmpty() ? reason.text : juce::String ("Saving..."), reason.isError);

    if (std::exchange (speedWaits, false))
        makeSound();

    files.addJob ([this, done, reason, format = settings.format]
    {
        // Closes the files once everything is in them.
        done->dry = nullptr;
        done->chain = nullptr;
        done->track = nullptr;

        auto result = juce::Result::ok();
        juce::Array<juce::File> kept;

        if (done->samples > 0)
        {
            if (done->mixFile != juce::File())
            {
                result = sound_files::mix (done->chainFile, done->trackFile, done->mixFile, {});
                if (result.wasOk())
                    kept.add (done->mixFile);
            }

            if (done->dryFile != juce::File())
                kept.add (done->dryFile);
            if (done->keepChain)
                kept.add (done->chainFile);
        }

        for (const auto& file : { done->dryFile, done->chainFile, done->trackFile })
            if (file != juce::File() && ! kept.contains (file))
                file.deleteFile();

        later ([this] { changed(); });          // shows them before they are converted

        for (const auto& file : kept)
        {
            juce::File converted;
            if (const auto now = sound_files::convert (file, format, converted, [this] { return quitting.load(); }); now.failed() && result.wasOk())
                result = now;
        }

        later ([this, result, reason, nothing = kept.isEmpty()]
        {
            --saving;

            if (result.failed())
                say (result.getErrorMessage(), true);
            else if (! reason.isError && ! isRecording())
                say (nothing && reason.text.isNotEmpty() ? juce::String ("Nothing was recorded.") : reason.text, nothing && reason.text.isNotEmpty());
            else
                changed();
        });
    });
}

void Studio::convert (const Take& chosen, sound_files::Format format)
{
    juce::Array<juce::File> wavs;
    for (const auto& file : chosen.files)
        if (file.hasFileExtension ("wav"))
            wavs.add (file);

    if (wavs.isEmpty() || format == sound_files::Format::wav)
        return;

    ++saving;
    say ("Converting...");

    files.addJob ([this, wavs, format]
    {
        auto result = juce::Result::ok();

        for (const auto& file : wavs)
        {
            juce::File converted;
            if (const auto now = sound_files::convert (file, format, converted, [this] { return quitting.load(); }); now.failed() && result.wasOk())
                result = now;
        }

        later ([this, result]
        {
            --saving;
            say (result.wasOk() ? juce::String ("Converted") : result.getErrorMessage(), result.failed());
        });
    });
}

//==============================================================================
void Studio::load (const juce::File& file, bool playAtOnce)
{
    if (isRecording())
        return say ("Stop recording first.", true);

    if (usesDrums())
    {
        auto changedSettings = settings;
        changedSettings.backing = Backing::track;
        setSettings (changedSettings);
    }

    counting = playing = false;
    setLoop ({});
    speed = 1.0;
    readTrack (file, playAtOnce);
}

void Studio::readTrack (const juce::File& file, bool playAtOnce, std::shared_ptr<const juce::AudioBuffer<float>> known)
{
    const auto order = ++wanted;
    const auto sampleRate = rate > 0.0 ? rate.load() : 48000.0;
    ++loading;
    changed();

    sounding.addJob ([this, file, playAtOnce, order, sampleRate, known = std::move (known), knownRate = sourceRate]
    {
        const auto stopped = [this, order] { return quitting || wanted != order; };
        auto audio = std::make_shared<juce::AudioBuffer<float>>();
        auto result = sound_files::read (file, sampleRate, longestTrackSeconds, *audio, stopped);

        if (result.failed() && known != nullptr)
        {
            *audio = sound_files::resample (*known, knownRate, sampleRate, stopped);
            result = juce::Result::ok();
        }

        auto shape = result.wasOk() ? sound_files::overview (*audio, overviewParts) : std::vector<juce::Range<float>>();

        later ([this, file, playAtOnce, order, sampleRate, audio, result, shape = std::move (shape)]
        {
            --loading;
            changed();

            if (wanted != order)
                return;

            if (result.failed())
                return say (result.getErrorMessage(), true);

            const auto isNew = track == nullptr || track->file != file;
            track = std::make_unique<Track> (Track { file, file.getFileNameWithoutExtension(), audio->getNumSamples() / sampleRate, Takes::partOf (file) == Part::dry, shape });
            source = audio;
            sourceRate = sampleRate;
            trackNumber += isNew ? 1 : 0;
            through = isThroughAmps();
            say ({});

            if (isNew && trainsSpeed())
                speed = settings.trainer.fromSpeed;

            made = {};
            makeSound();
            startTrainer (false);

            if (playAtOnce)
            {
                jump = 0.0;
                play (false);
            }
        });
    });
}

/** What has to be there at the present speed. With the trainer only the loop, which is quicker to calculate. */
juce::Range<double> Studio::partToPlay() const
{
    return trainsSpeed() && ! loop.isEmpty() ? loop : juce::Range<double> (0.0, track->seconds);
}

/** After the loop or the trainer changed. */
void Studio::checkSound()
{
    if (source == nullptr || track == nullptr)
        return;

    if (made.contains (partToPlay()))
        makeNextSound();
    else
        makeSound();
}

/** Gives the track to the audio thread at the wanted speed. */
void Studio::makeSound()
{
    const auto order = ++wanted;
    const auto isWhole = speed >= 1.0;
    made = isWhole ? juce::Range<double> (0.0, track->seconds) : partToPlay();

    if (! isWhole)
        ++loading;

    changed();
    slowDown (speed, made, [this, order] { return quitting || wanted != order; }, [this, order, isWhole] (auto ready)
    {
        if (! isWhole)
            --loading;

        changed();
        if (wanted == order)
            hand (ready);
    });
    makeNextSound();
}

/** Has the next speed of the trainer ready before the end of the round. */
void Studio::makeNextSound()
{
    const auto order = ++wantedNext;
    nextNumber = 0;
    handNext (nullptr);

    if (! trainsSpeed() || speed >= settings.trainer.toSpeed)
        return;

    nextSpeed = settings.trainer.nextSpeed (speed);
    nextNumber = slowDown (nextSpeed, partToPlay(), [this, order] { return quitting || wantedNext != order; }, [this, order] (auto ready)
    {
        if (wantedNext == order)
            handNext (ready);
    });
}

/** Gives back the number of the sound that comes. At full speed it comes at once, or else when a thread is done with it. */
int Studio::slowDown (double wantedSpeed, juce::Range<double> part, std::function<bool()> stopped, std::function<void (std::shared_ptr<const Sound>)> done)
{
    auto result = std::make_shared<Sound>();
    result->sampleRate = sourceRate;
    result->speed = wantedSpeed;
    result->track = trackNumber;
    result->number = ++soundNumber;

    if (wantedSpeed >= 1.0)
    {
        result->audio = source;
        done (result);
        return result->number;
    }

    sounding.addJob ([this, result, part, stopped, done, from = source]
    {
        const auto length = from->getNumSamples(), channels = from->getNumChannels();
        const auto first = juce::jlimit (0, length, (int) ((part.getStart() - marginSeconds) * result->sampleRate)), last = juce::jlimit (first, length, (int) std::ceil ((part.getEnd() + marginSeconds) * result->sampleRate));
        result->isWhole = first == 0 && last == length;
        result->start = first / result->sampleRate;

        juce::AudioBuffer<float> piece;
        if (! result->isWhole)
        {
            piece.setSize (channels, last - first);
            for (int ch = 0; ch < channels; ++ch)
                piece.copyFrom (ch, 0, *from, ch, first, last - first);
        }

        result->audio = std::make_shared<juce::AudioBuffer<float>> (sound_files::slowDown (result->isWhole ? *from : piece, result->sampleRate, result->speed, stopped));
        later ([done, result] { done (result); });
    });

    return result->number;
}

void Studio::hand (std::shared_ptr<const Sound> ready)
{
    const juce::SpinLock::ScopedLockType lock (soundLock);
    incoming.swap (ready);
    waiting = true;
}

void Studio::handNext (std::shared_ptr<const Sound> ready)
{
    const juce::SpinLock::ScopedLockType lock (soundLock);
    incomingNext.swap (ready);
    nextWaits = true;
}

void Studio::unload()
{
    if (isRecording())
        return say ("Stop recording first.", true);

    ++wanted;
    ++wantedNext;
    if (! usesDrums())
        counting = playing = false;
    track = nullptr;
    source = nullptr;
    speed = 1.0;
    setLoop ({});
    through = false;
    hand (nullptr);
    handNext (nullptr);
    nextNumber = 0;
    startTrainer (false);
    changed();
}

void Studio::play (bool withCountIn)
{
    if (! hasBacking() || playing || counting)
        return;

    if (withCountIn && settings.countIn > 0)
        startCounting();
    else
        playing = true;
}

void Studio::seek (double seconds)
{
    if (track != nullptr)
        jump = juce::jlimit (0.0, track->seconds, seconds);
}

void Studio::setLoop (juce::Range<double> part)
{
    if (track != nullptr)
        part = part.getIntersectionWith ({ 0.0, track->seconds });

    loop = part.getLength() >= 0.1 ? part : juce::Range<double>();
    round = 0;
    setRange();
    checkSound();

    if (! loop.isEmpty() && ! loop.contains (getPosition()))
        seek (loop.getStart());

    changed();
}

void Studio::setSpeed (double wantedSpeed)
{
    const auto next = juce::jlimit (slowest, 1.0, wantedSpeed);

    if (source == nullptr || juce::exactlyEqual (std::exchange (speed, next), next))
        return;

    round = 0;

    if (isRecording())
    {
        speedWaits = true;
        return say ("The new speed is for the next recording.");
    }

    makeSound();
}

//==============================================================================
void Studio::loadKit()
{
    if (loadingKit || ! Kit::exists() || rate <= 0.0)
        return;

    loadingKit = true;
    ++loading;
    changed();

    sounding.addJob ([this, sampleRate = rate.load()]
    {
        auto loaded = Kit::load (sampleRate, [this] { return quitting.load(); });

        later ([this, sampleRate, loaded]
        {
            loadingKit = false;
            --loading;
            kit = loaded;
            kitRate = sampleRate;
            drums.setKit (kit);
            changed();
        });
    });
}

void Studio::exportDrums (double beatsPerMinute)
{
    if (kit == nullptr)
        return;

    const auto& song = settings.drums;
    const auto name = "Drums " + (song.usesParts && ! song.parts.empty() ? juce::String ("song") : song.groove.replaceCharacter ('/', ' ')) + " " + juce::String (juce::roundToInt (beatsPerMinute)) + " BPM";
    const auto file = takes.getFolder().getNonexistentChildFile (juce::File::createLegalFileName (name), ".wav", false);

    if (! takes.getFolder().createDirectory())
        return say ("Cannot make the folder " + takes.getFolder().getFullPathName() + ".", true);

    ++saving;
    say ("Writing the drums...");

    files.addJob ([this, song, file, beatsPerMinute, used = kit, sampleRate = kitRate]
    {
        const auto audio = Drums::render (song, used, sampleRate, beatsPerMinute, exportedBars);
        auto writer = sound_files::writeWav (file, sampleRate, audio.getNumChannels());
        const auto ok = writer != nullptr && writer->writeFromAudioSampleBuffer (audio, 0, audio.getNumSamples());
        writer = nullptr;

        if (! ok)
            file.deleteFile();

        later ([this, ok, file]
        {
            --saving;
            say (ok ? "The drums are in the list as \"" + file.getFileNameWithoutExtension() + "\"" : "Cannot write into " + takes.getFolder().getFullPathName() + ".", ! ok);
        });
    });
}

//==============================================================================
void Studio::update()
{
    std::vector<std::function<void()>> now;
    {
        const juce::ScopedLock lock (resultLock);
        now.swap (results);
    }

    for (const auto& result : now)
        result();

    // The sounds that are no longer played.
    std::shared_ptr<const Sound> old, oldNext;
    if (! waiting || ! nextWaits)
    {
        const juce::SpinLock::ScopedLockType lock (soundLock);
        if (! waiting)
            old.swap (incoming);
        if (! nextWaits)
            oldNext.swap (incomingNext);
    }

    drums.update();

    // The trainer went on to the next speed.
    if (nextNumber > 0 && heard == nextNumber)
    {
        speed = nextSpeed;
        made = speed >= 1.0 ? juce::Range<double> (0.0, track->seconds) : partToPlay();
        makeNextSound();
        changed();
    }

    if (usesDrums() && ! juce::exactlyEqual (kitRate, rate.load()))
        loadKit();

    if (isRecording())
    {
        if (take->tooSlow)
            stopRecording ({ "The disk was too slow, so the recording stopped. What is there is complete.", true });
        else if (interrupted)
            stopRecording ({ "The sound card changed, so the recording stopped.", true });
        else if (++ticks % 40 == 0 && isDiskFull())
            stopRecording ({ "The disk is almost full, so the recording stopped.", true });
    }

    // Another sound card can have another rate.
    if (track != nullptr && ! isLoading() && rate > 0.0 && ! juce::exactlyEqual (sourceRate, rate.load()))
        readTrack (juce::File (track->file), false, source);
}

void Studio::finish()
{
    stop();
    quitting = true;
    wait();
    writing.stopThread (5000);
    quitting = false;
}

void Studio::wait()
{
    while (files.getNumJobs() > 0 || sounding.getNumJobs() > 0)
        juce::Thread::sleep (2);

    update();

    if (files.getNumJobs() > 0 || sounding.getNumJobs() > 0)
        wait();
}

//==============================================================================
void Studio::prepare (double sampleRate, int maximumBlock, int channels)
{
    // Nothing is playing now. A recording cannot go on with another sound card.
    interrupted = true;
    rate = sampleRate;
    outputs = channels;
    block.setSize (channels + 1, maximumBlock);
    drumBlock.setSize (channels, maximumBlock);
    fadeStep = (float) (1.0 / (fadeSeconds * sampleRate));
    fade = 0.0f;
    gain.reset (sampleRate, 0.030);
    gain.setCurrentAndTargetValue (trackGain);
    gainOfDrums.reset (sampleRate, 0.030);
    gainOfDrums.setCurrentAndTargetValue (drumGain);
    drums.prepare (sampleRate);
    if (std::exchange (drumsRun, false))
        playing = false;
    drumFade = 0.0f;
    counting = false;
    countLeft = 0;
    countTarget = trainedFrom = 0.0;
    column = {};
    columnSamples = 0;
    columnPhase = 0.0;

    if (! isTimerRunning() && juce::MessageManager::getInstanceWithoutCreating() != nullptr)
        startTimerHz (20);
}

/** Changes to the next sound, while nothing is heard. */
void Studio::takeSound()
{
    const juce::SpinLock::ScopedTryLockType lock (soundLock);

    if (! lock.isLocked() || ! waiting)
        return;

    const auto before = sound != nullptr ? sound->track : -1;
    const auto seconds = sound != nullptr ? sound->start + (double) at / sound->samplesPerSecond() : 0.0;
    sound.swap (incoming);
    waiting = false;
    at = sound != nullptr && sound->track == before ? sound->sampleAt (seconds) : 0;
    heard = sound != nullptr ? sound->number : 0;
}

/** Writes the next part of the track. sounds tells whether there is any. first: silence before this sample. */
void Studio::playInto (juce::AudioBuffer<float>& target, int length, int first)
{
    sounds = false;
    const auto channels = target.getNumChannels() - 1;
    auto* const faded = target.getWritePointer (channels);
    const auto part = played.load();
    gain.setTargetValue (goesThrough ? 1.0f : trackGain.load());        // a dry recording has to go in as loud as it was

    if (nextWaits && ! blends)
    {
        const juce::SpinLock::ScopedTryLockType lock (soundLock);

        if (lock.isLocked())
        {
            faster.swap (incomingNext);
            nextWaits = false;
            fasterIsNew = faster != nullptr;
        }
    }

    for (int i = 0; i < length; ++i)
    {
        auto mustChange = waiting || jump >= 0.0 || goesThrough != through;

        if (fade <= 0.0f && mustChange)
        {
            takeSound();
            goesThrough = through;

            if (sound != nullptr)
            {
                if (const auto seconds = jump.exchange (-1.0); seconds >= 0.0)
                {
                    at = sound->sampleAt (seconds);
                    round = 0;
                }
            }
            else
            {
                jump = -1.0;
            }

            mustChange = waiting;           // only if the message thread is busy with the sound right now
        }

        // Outside of a part, it waits for the sound of the whole track.
        const auto usable = sound != nullptr && juce::exactlyEqual (sound->sampleRate, rate.load (std::memory_order_relaxed))
                         && (sound->isWhole || (at >= 0 && at < sound->audio->getNumSamples()));
        const auto goes = playing && usable && ! mustChange && ! withDrums && i >= first;
        fade = juce::jlimit (0.0f, 1.0f, fade + (goes ? fadeStep : -fadeStep));
        const auto level = gain.getNextValue();
        faded[i] = fade;

        if (fade <= 0.0f || ! usable)
        {
            for (int ch = 0; ch < channels; ++ch)
                target.setSample (ch, i, 0.0f);
            continue;
        }

        sounds = true;
        const auto& audio = *sound->audio;
        const auto end = (juce::int64) audio.getNumSamples();
        const auto from = sound->sampleAt (part.from), to = juce::jmin (end, sound->sampleAt (part.to));
        const auto repeats = to > from;
        const auto overlap = juce::jmin ((juce::int64) (fadeSeconds * sound->sampleRate), (to - from) / 4);

        // The last moment before the end of the loop fades into what comes before its start, so there is no click and no gap.
        // With the trainer, that can be the start at the next speed.
        const auto left = to - at;
        const auto isEnding = repeats && left > 0 && left <= overlap;

        if (std::exchange (blends, isEnding) != isEnding && isEnding)
            steps = roundsPerStep > 0 && round + 1 >= roundsPerStep && ! records && fasterIsNew && faster->track == sound->track && faster->covers (part.from, part.to);

        const auto blend = isEnding ? 1.0f - (float) left / (float) overlap : 0.0f;
        const auto& other = isEnding && steps ? *faster : *sound;
        const auto start = other.sampleAt (part.from), earlier = start - left;

        const auto sampleOf = [&] (int ch)
        {
            const auto x = audio.getSample (ch, (int) at);
            return blend > 0.0f ? x + blend * ((earlier >= 0 ? other.audio->getSample (ch, (int) earlier) : 0.0f) - x) : x;
        };

        if (at < end)
        {
            const auto l = sampleOf (0), r = sampleOf (1);
            target.setSample (0, i, fade * level * (channels == 1 ? 0.5f * (l + r) : l));
            if (channels > 1)
                target.setSample (1, i, fade * level * r);
        }

        ++at;

        if (repeats && at == to)
        {
            at = start;
            blends = false;
            ++round;

            if (std::exchange (steps, false))
            {
                sound.swap (faster);
                fasterIsNew = false;
                heard = sound->number;
                round = 0;
            }
        }
        else if (at >= end && sound->isWhole)
        {
            at = 0;
            fade = 0.0f;
            playing = false;
        }
    }

    if (sound != nullptr)
        position = juce::jmax (0.0, sound->start + (double) at / sound->samplesPerSecond());
}

/** Adds the drums. */
void Studio::playDrums (juce::AudioBuffer<float>& target, int length, int first, bool starts, double beatsPerMinute)
{
    if (starts)
    {
        drums.start();
        drumsRun = true;
        drumFade = 1.0f;
        gainOfDrums.setCurrentAndTargetValue (drumGain);
    }

    drumsSound = drumsRun;

    if (! drumsRun)
        return;

    const auto channels = drumBlock.getNumChannels();
    juce::AudioBuffer<float> part (drumBlock.getArrayOfWritePointers(), channels, 0, length - first);
    part.clear();

    if (! drums.process (part.getArrayOfWritePointers(), channels, length - first, beatsPerMinute))
        playing = false;

    gainOfDrums.setTargetValue (drumGain);
    const auto goes = playing && withDrums;

    for (int i = 0; i < length - first; ++i)
    {
        drumFade = juce::jlimit (0.0f, 1.0f, drumFade + (goes ? fadeStep : -fadeStep));
        const auto level = drumFade * gainOfDrums.getNextValue();
        for (int ch = 0; ch < channels; ++ch)
            target.addSample (ch, first + i, level * part.getSample (ch, i));
    }

    if (drumFade <= 0.0f)
    {
        drums.hush();
        drumsRun = false;
    }
}

Studio::Orders Studio::begin (juce::AudioBuffer<float>& guitar, const Clock& clock)
{
    Orders orders;
    const auto length = guitar.getNumSamples();
    const auto usesKit = withDrums.load(), counts = counting.load(), drumsGoOn = usesKit && drumsRun && playing;
    auto starts = -1;                       // the sample with which something begins
    auto left = 0;

    if (counts)
    {
        auto beat = clock.beat;

        if (countTarget <= 0.0)
        {
            countBeats = usesKit ? drums.getFirstBeats() : clock.beatsPerBar;
            countTarget = countBars * countBeats;
            beat = 0.0;
            orders.restarts = true;
        }

        const auto samples = std::ceil ((countTarget - tinyBeat - beat) * 60.0 * rate / clock.beatsPerMinute);
        left = (int) std::ceil (countTarget - beat - tinyBeat);
        orders.counted = (int) juce::jlimit (0.0, (double) length, samples);

        if (samples < length)
        {
            left = 0;
            trainedFrom = countTarget;
            countTarget = 0.0;

            if (counting.exchange (false))              // or somebody stopped it right now
                starts = orders.counted;
        }
    }
    else
    {
        countTarget = 0.0;
    }

    auto plays = starts >= 0;
    {
        const juce::SpinLock::ScopedTryLockType lock (takeLock);

        if (lock.isLocked())
        {
            const auto isNew = take != nullptr && ! take->begun;

            if (isNew && ! counts)
            {
                // Drums that play already go on, and the recording begins with a bar.
                const auto toBar = drumsGoOn ? drums.getSamplesToBar (clock.beatsPerMinute) : 0;

                if (toBar < length)
                    starts = toBar;
                else
                    left = (int) std::ceil (toBar * clock.beatsPerMinute / (60.0 * rate));

                orders.restarts = ! drumsGoOn;
                plays = plays || starts >= 0;
            }

            if (isNew && starts >= 0)
            {
                take->begun = true;
                take->first = starts;

                const auto isBacked = usesKit ? drums.hasKit() : sound != nullptr || waiting || playing;

                // Whoever plays to a track or to clicks hears them late, and arrives late.
                take->skip = starts + (isBacked && through ? take->delay : isBacked || clock.clicks || counts ? take->delayWithTrack : 0);
            }

            records = take != nullptr && take->begun;
        }
    }

    if (plays && (usesKit ? drums.hasKit() : sound != nullptr || waiting))
        playing = true;

    const auto startsKit = usesKit && playing && ! drumsGoOn && ! counting && drums.hasKit();

    if (startsKit && starts < 0)
    {
        starts = 0;
        orders.restarts = true;
    }

    if (orders.restarts && ! counts)
        trainedFrom = 0.0;

    countLeft = left;
    const auto first = drumsGoOn ? 0 : juce::jmax (0, starts);
    playInto (block, length, first);
    playDrums (block, length, first, startsKit, clock.beatsPerMinute);

    if (sounds && goesThrough)
    {
        // The guitar stays silent meanwhile. Only the first and the last moment have both.
        const auto* faded = block.getReadPointer (block.getNumChannels() - 1);

        for (int ch = 0; ch < guitar.getNumChannels(); ++ch)
            for (int i = 0; i < length; ++i)
                guitar.setSample (ch, i, guitar.getSample (ch, i) * (1.0f - faded[i]) + block.getSample (ch, i));
    }

    return orders;
}

double Studio::train (double beat, double beatsPerMinute, int beatsPerBar)
{
    const auto bars = barsPerStep.load();

    if (bars == 0)
        return beatsPerMinute;

    const auto done = std::floor ((beat - trainedFrom + tinyBeat) / beatsPerBar);

    if (records || countTarget > 0.0 || done >= bars)
        trainedFrom += done * beatsPerBar;

    if (records || countTarget > 0.0)
        return beatsPerMinute;

    round = done >= bars ? 0 : juce::jmax (0, (int) done);
    return done >= bars && beatsPerMinute < tempoGoal ? Trainer::next (beatsPerMinute, tempoStep, tempoGoal) : beatsPerMinute;
}

bool Studio::end (juce::AudioBuffer<float>& chain, const juce::AudioBuffer<float>& dry)
{
    const auto length = chain.getNumSamples(), channels = juce::jmin (2, chain.getNumChannels());
    const auto adds = drumsSound || (sounds && ! goesThrough);
    auto isRecorded = false;
    {
        const juce::SpinLock::ScopedTryLockType lock (takeLock);

        if (lock.isLocked() && take != nullptr && take->begun && ! take->tooSlow && ! interrupted)
        {
            isRecorded = true;
            const auto left = juce::jmin (take->skip, length), count = length - left, from = std::exchange (take->first, 0);
            take->skip -= left;

            const auto write = [&] (auto& writer, const juce::AudioBuffer<float>& audio, int start, int samples)
            {
                const float* data[] { audio.getReadPointer (0, start), audio.getReadPointer (channels - 1, start) };
                if (writer != nullptr && samples > 0 && ! take->tooSlow && ! writer->write (data, samples))
                    take->tooSlow = true;
            };

            write (take->dry, dry, left, count);
            write (take->chain, chain, left, count);
            write (take->track, block, from, length - from);
            take->samples += count;
        }
    }

    column.recorded = isRecorded;
    addColumns (chain, dry);

    if (adds)
        for (int ch = 0; ch < channels; ++ch)
            chain.addFrom (ch, 0, block, ch, 0, length);

    return adds;
}

void Studio::addColumns (const juce::AudioBuffer<float>& chain, const juce::AudioBuffer<float>& dry)
{
    const auto step = columnsPerSecond / rate.load();

    for (int i = 0; i < chain.getNumSamples(); ++i)
    {
        for (int ch = 0; ch < chain.getNumChannels(); ++ch)
        {
            const auto x = chain.getSample (ch, i);
            column.chain = columnSamples == 0 && ch == 0 ? juce::Range<float> (x, x) : column.chain.getUnionWith (x);
            column.dry = juce::jmax (columnSamples == 0 && ch == 0 ? 0.0f : column.dry, std::abs (dry.getSample (ch, i)));
        }

        ++columnSamples;
        columnPhase += step;

        if (columnPhase >= 1.0)
        {
            columnPhase -= 1.0;
            columnSamples = 0;
            const auto scope = columnFifo.write (1);
            if (scope.blockSize1 > 0)
                columns[(size_t) scope.startIndex1] = column;
        }
    }
}

int Studio::pullColumns (Column* destination, int maximum)
{
    const auto scope = columnFifo.read (juce::jmin (maximum, columnFifo.getNumReady()));
    std::copy_n (columns.begin() + scope.startIndex1, scope.blockSize1, destination);
    std::copy_n (columns.begin() + scope.startIndex2, scope.blockSize2, destination + scope.blockSize1);
    return scope.blockSize1 + scope.blockSize2;
}
}
