#include "Studio.h"

namespace barulheira
{
namespace
{
constexpr double fadeSeconds = 0.005;               // when the track starts, stops, jumps or repeats
constexpr double bufferSeconds = 4.0;               // that the disk may be late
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
    settings = s;
    trackGain = juce::Decibels::decibelsToGain (settings.trackDb, Settings::quietestDb);
    through = isThroughAmps();
    changed();
}

//==============================================================================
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

    if (takes.getFolder().getBytesFreeOnVolume() < leastFreeBytes)
        return say ("The disk is almost full.", true);

    writing.startThread (juce::Thread::Priority::high);

    auto next = std::make_unique<Recording>();
    const auto name = recordingName = takes.nextName (preset);
    const auto withMix = settings.mix && track != nullptr && ! isThroughAmps();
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

    next->delay = delay;
    next->delayWithTrack = juce::jmax (0, delay + roundTrip + juce::roundToInt (0.001 * settings.timingMs * sampleRate));
    next->keepChain = has (settings.guitar, Guitar::chain);

    if (has (settings.guitar, Guitar::dry))
        next->dry = open (next->dryFile, takes.fileFor (name, Part::dry), dryIsSingle ? 1 : channels);

    if (next->keepChain || withMix)
        next->chain = open (next->chainFile, next->keepChain ? takes.fileFor (name, Part::chain) : juce::File::createTempFile (".wav"), channels);

    if (withMix)
    {
        next->track = open (next->trackFile, juce::File::createTempFile (".wav"), channels);
        next->mixFile = takes.fileFor (name, Part::mix);
    }

    if (! ok)
    {
        for (auto* writer : { &next->dry, &next->chain, &next->track })
            *writer = nullptr;

        for (const auto& file : { next->dryFile, next->chainFile, next->trackFile })
            if (file != juce::File())
                file.deleteFile();

        return say ("Cannot write into " + takes.getFolder().getFullPathName() + ".", true);
    }

    interrupted = false;
    say (inputIsOff ? "Recording, but the input is off. Switch it on below." : "Recording", inputIsOff);

    const juce::SpinLock::ScopedLockType lock (takeLock);
    take = std::move (next);
}

void Studio::stop()
{
    playing = false;

    if (isRecording())
        stopRecording ({ "Saved", false });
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
    say (reason.isError ? reason.text : juce::String ("Saving..."), reason.isError);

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
                say (nothing ? juce::String ("Nothing was recorded.") : reason.text, nothing);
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

    playing = false;
    setLoop ({});
    speed = 1.0;
    readTrack (file, playAtOnce);
}

void Studio::readTrack (const juce::File& file, bool playAtOnce)
{
    const auto order = ++wanted;
    const auto sampleRate = rate > 0.0 ? rate.load() : 48000.0;
    ++loading;
    changed();

    sounding.addJob ([this, file, playAtOnce, order, sampleRate]
    {
        const auto stopped = [this, order] { return quitting || wanted != order; };
        auto audio = std::make_shared<juce::AudioBuffer<float>>();
        const auto result = sound_files::read (file, sampleRate, longestTrackSeconds, *audio, stopped);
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
            makeSound();

            if (playAtOnce)
            {
                jump = 0.0;
                play();
            }
        });
    });
}

/** Gives the track to the audio thread at the wanted speed. */
void Studio::makeSound()
{
    const auto order = ++wanted;
    auto next = std::make_shared<Sound>();
    next->sampleRate = sourceRate;
    next->speed = speed;
    next->track = trackNumber;

    if (speed >= 1.0)
    {
        next->audio = source;
        return hand (next);
    }

    ++loading;
    changed();

    sounding.addJob ([this, order, next, from = source]
    {
        next->audio = std::make_shared<juce::AudioBuffer<float>> (sound_files::slowDown (*from, next->sampleRate, next->speed, [this, order] { return quitting || wanted != order; }));

        later ([this, order, next]
        {
            --loading;
            changed();
            if (wanted == order)
                hand (next);
        });
    });
}

void Studio::hand (std::shared_ptr<const Sound> next)
{
    const juce::SpinLock::ScopedLockType lock (soundLock);
    incoming.swap (next);
    waiting = true;
}

void Studio::unload()
{
    if (isRecording())
        return say ("Stop recording first.", true);

    ++wanted;
    playing = false;
    track = nullptr;
    source = nullptr;
    speed = 1.0;
    setLoop ({});
    through = false;
    hand (nullptr);
    changed();
}

void Studio::play()
{
    if (track != nullptr)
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
    played = Loop { (float) loop.getStart(), (float) loop.getEnd() };

    if (! loop.isEmpty() && ! loop.contains (getPosition()))
        seek (loop.getStart());

    changed();
}

void Studio::setSpeed (double wantedSpeed)
{
    const auto next = juce::jlimit (slowest, 1.0, wantedSpeed);

    if (source == nullptr || juce::exactlyEqual (std::exchange (speed, next), next))
        return;

    if (isRecording())
        return say ("The new speed is for the next recording.");

    makeSound();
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

    // The sound that is no longer played.
    std::shared_ptr<const Sound> old;
    if (! waiting)
    {
        const juce::SpinLock::ScopedLockType lock (soundLock);
        if (! waiting)
            old.swap (incoming);
    }

    if (isRecording())
    {
        if (take->tooSlow)
            stopRecording ({ "The disk was too slow, so the recording stopped. What is there is complete.", true });
        else if (interrupted)
            stopRecording ({ "The sound card changed, so the recording stopped.", true });
        else if (++ticks % 40 == 0 && takes.getFolder().getBytesFreeOnVolume() < leastFreeBytes)
            stopRecording ({ "The disk is almost full, so the recording stopped.", true });
    }

    // Another sound card can have another rate.
    if (track != nullptr && ! isLoading() && rate > 0.0 && ! juce::exactlyEqual (sourceRate, rate.load()))
        readTrack (juce::File (track->file), false);
}

void Studio::finish()
{
    playing = false;

    if (isRecording())
        stopRecording ({ "Saved", false });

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
    fadeStep = (float) (1.0 / (fadeSeconds * sampleRate));
    fade = 0.0f;
    gain.reset (sampleRate, 0.030);
    gain.setCurrentAndTargetValue (trackGain);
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
    const auto seconds = sound != nullptr ? (double) at * sound->speed / sound->sampleRate : 0.0;
    sound.swap (incoming);
    waiting = false;
    at = sound != nullptr && sound->track == before ? (juce::int64) (seconds * sound->sampleRate / sound->speed) : 0;
}

/** Writes the next part of the track. sounds tells whether there is any. */
void Studio::playInto (juce::AudioBuffer<float>& target, int length)
{
    sounds = false;
    const auto channels = target.getNumChannels() - 1;
    auto* const faded = target.getWritePointer (channels);
    const auto part = played.load();
    gain.setTargetValue (goesThrough ? 1.0f : trackGain.load());        // a dry recording has to go in as loud as it was

    for (int i = 0; i < length; ++i)
    {
        auto mustChange = waiting || jump >= 0.0 || goesThrough != through;

        if (fade <= 0.0f && mustChange)
        {
            takeSound();
            goesThrough = through;

            if (sound != nullptr)
                if (const auto seconds = jump.exchange (-1.0); seconds >= 0.0)
                    at = (juce::int64) (seconds * sound->sampleRate / sound->speed);

            if (sound == nullptr)
                jump = -1.0;

            mustChange = waiting;           // only if the message thread is busy with the sound right now
        }

        const auto usable = sound != nullptr && juce::exactlyEqual (sound->sampleRate, rate.load (std::memory_order_relaxed));
        const auto goes = playing && usable && ! mustChange;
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
        const auto toSamples = sound->sampleRate / sound->speed;
        const auto from = (juce::int64) (part.from * toSamples), to = juce::jmin (end, (juce::int64) (part.to * toSamples));
        const auto repeats = to > from;
        const auto overlap = juce::jmin ((juce::int64) (fadeSeconds * sound->sampleRate), (to - from) / 4);

        // The last moment before the end of the loop fades into what comes before its start, so there is no click and no gap.
        const auto left = to - at;
        const auto blend = repeats && left > 0 && left <= overlap ? 1.0f - (float) left / (float) overlap : 0.0f;
        const auto earlier = at - (to - from);

        const auto sampleOf = [&] (int ch)
        {
            const auto x = audio.getSample (ch, (int) at);
            return blend > 0.0f ? x + blend * ((earlier >= 0 ? audio.getSample (ch, (int) earlier) : 0.0f) - x) : x;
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
            at = from;
        }
        else if (at >= end)
        {
            at = 0;
            fade = 0.0f;
            playing = false;
        }
    }

    if (sound != nullptr)
        position = (double) at * sound->speed / sound->sampleRate;
}

bool Studio::begin (juce::AudioBuffer<float>& guitar, bool clicks)
{
    auto starts = false;
    {
        const juce::SpinLock::ScopedTryLockType lock (takeLock);

        if (lock.isLocked() && take != nullptr && ! take->begun)
        {
            take->begun = starts = true;

            if (sound != nullptr || waiting)
                playing = true;

            // Whoever plays to a track or to clicks hears them late, and arrives late.
            const auto isTrack = playing.load();
            take->skip = isTrack && through ? take->delay : isTrack || clicks ? take->delayWithTrack : 0;
        }
    }

    const auto length = guitar.getNumSamples();
    playInto (block, length);

    if (sounds && goesThrough)
    {
        // The guitar stays silent meanwhile. Only the first and the last moment have both.
        const auto* faded = block.getReadPointer (block.getNumChannels() - 1);

        for (int ch = 0; ch < guitar.getNumChannels(); ++ch)
            for (int i = 0; i < length; ++i)
                guitar.setSample (ch, i, guitar.getSample (ch, i) * (1.0f - faded[i]) + block.getSample (ch, i));
    }

    return starts;
}

bool Studio::end (juce::AudioBuffer<float>& chain, const juce::AudioBuffer<float>& dry)
{
    const auto length = chain.getNumSamples(), channels = juce::jmin (2, chain.getNumChannels());
    const auto adds = sounds && ! goesThrough;
    auto isRecorded = false;
    {
        const juce::SpinLock::ScopedTryLockType lock (takeLock);

        if (lock.isLocked() && take != nullptr && take->begun && ! take->tooSlow && ! interrupted)
        {
            isRecorded = true;
            const auto left = juce::jmin (take->skip, length), count = length - left;
            take->skip -= left;

            const auto write = [&] (auto& writer, const juce::AudioBuffer<float>& from, int first, int samples)
            {
                const float* data[] { from.getReadPointer (0, first), from.getReadPointer (channels - 1, first) };
                if (writer != nullptr && samples > 0 && ! writer->write (data, samples))
                    take->tooSlow = true;
            };

            write (take->dry, dry, left, count);
            write (take->chain, chain, left, count);
            write (take->track, block, 0, length);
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
