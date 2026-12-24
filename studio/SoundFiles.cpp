#include "SoundFiles.h"
#include "dsp/Limiter.h"

#include <lame.h>
#include <signalsmith-stretch/signalsmith-stretch.h>

namespace barulheira::sound_files
{
namespace
{
constexpr int chunk = 1 << 16;

juce::String quoted (const juce::File& file)            { return "\"" + file.getFileName() + "\""; }
bool isStopped (const Stop& stop)                       { return stop != nullptr && stop(); }

std::unique_ptr<juce::AudioFormatWriter> makeWriter (juce::AudioFormat& format, const juce::File& file, double sampleRate, int channels)
{
    file.deleteFile();
    std::unique_ptr<juce::OutputStream> stream = file.createOutputStream();

    if (stream == nullptr)
        return nullptr;

    return format.createWriterFor (stream, juce::AudioFormatWriterOptions().withSampleRate (sampleRate).withNumChannels (channels).withBitsPerSample (bits));
}

juce::Result writeFlac (juce::AudioFormatReader& source, const juce::File& target, const Stop& stop)
{
    juce::FlacAudioFormat flac;
    const auto writer = makeWriter (flac, target, source.sampleRate, (int) source.numChannels);

    if (writer == nullptr)
        return juce::Result::fail ("Cannot write " + quoted (target) + ".");

    for (juce::int64 at = 0; at < source.lengthInSamples; at += chunk)
    {
        if (isStopped (stop))
            return juce::Result::fail ("Stopped.");

        if (! writer->writeFromAudioReader (source, at, juce::jmin ((juce::int64) chunk, source.lengthInSamples - at)))
            return juce::Result::fail ("Cannot write " + quoted (target) + ". Is the disk full?");
    }

    return juce::Result::ok();
}

/** Always 320 kbit/s. MP3 has no sample rate above 48 kHz, so those become 44.1 or 48 kHz. */
juce::Result writeMp3 (juce::AudioFormatReader& source, const juce::File& target, const Stop& stop)
{
    target.deleteFile();
    const std::unique_ptr<juce::FileOutputStream> stream (target.createOutputStream());
    const std::unique_ptr<lame_global_flags, int (*) (lame_global_flags*)> lame (lame_init(), lame_close);

    if (stream == nullptr || lame == nullptr)
        return juce::Result::fail ("Cannot write " + quoted (target) + ".");

    const auto rate = juce::roundToInt (source.sampleRate), channels = juce::jmin (2, (int) source.numChannels);
    lame_set_in_samplerate (lame.get(), rate);
    lame_set_out_samplerate (lame.get(), rate == 32000 || rate == 44100 || rate == 48000 ? rate : rate % 44100 == 0 ? 44100 : 48000);
    lame_set_num_channels (lame.get(), channels);
    lame_set_mode (lame.get(), channels == 1 ? MONO : JOINT_STEREO);
    lame_set_VBR (lame.get(), vbr_off);
    lame_set_brate (lame.get(), 320);
    lame_set_quality (lame.get(), 2);
    lame_set_bWriteVbrTag (lame.get(), 1);          // tells players where the sound really starts and ends

    if (lame_init_params (lame.get()) < 0)
        return juce::Result::fail ("MP3 cannot hold this sound.");

    juce::AudioBuffer<float> audio (2, chunk);
    std::vector<unsigned char> bytes ((size_t) (chunk * 5 / 4 * 4 + 7200));

    const auto save = [&] (int count) { return count >= 0 && stream->write (bytes.data(), (size_t) count); };
    const auto full = juce::Result::fail ("Cannot write " + quoted (target) + ". Is the disk full?");

    for (juce::int64 at = 0; at < source.lengthInSamples; at += chunk)
    {
        if (isStopped (stop))
            return juce::Result::fail ("Stopped.");

        const auto count = (int) juce::jmin ((juce::int64) chunk, source.lengthInSamples - at);
        source.read (&audio, 0, count, at, true, true);

        if (! save (lame_encode_buffer_ieee_float (lame.get(), audio.getReadPointer (0), audio.getReadPointer (1), count, bytes.data(), (int) bytes.size())))
            return full;
    }

    if (! save (lame_encode_flush (lame.get(), bytes.data(), (int) bytes.size())))
        return full;

    const auto tag = lame_get_lametag_frame (lame.get(), bytes.data(), bytes.size());
    if (tag > 0 && tag <= bytes.size() && (! stream->setPosition (0) || ! stream->write (bytes.data(), tag)))
        return full;

    stream->flush();
    return stream->getStatus().wasOk() ? juce::Result::ok() : full;
}

/** Whether a converted file holds all of the sound: every sample, or after MP3 the same length and loudness. */
bool isComplete (juce::AudioFormatReader& source, const juce::File& file, bool exactly, const Stop& stop)
{
    const std::unique_ptr<juce::AudioFormatReader> copy (formats().createReaderFor (file));

    if (copy == nullptr || copy->numChannels != source.numChannels)
        return false;

    juce::AudioBuffer<float> audio ((int) source.numChannels, chunk);
    const auto energyOf = [&audio, &stop] (juce::AudioFormatReader& reader)
    {
        auto energy = 0.0;

        for (juce::int64 at = 0; at < reader.lengthInSamples && ! isStopped (stop); at += chunk)
        {
            const auto count = (int) juce::jmin ((juce::int64) chunk, reader.lengthInSamples - at);
            if (! reader.read (&audio, 0, count, at, true, true))
                return -1.0;

            for (int ch = 0; ch < audio.getNumChannels(); ++ch)
                for (int i = 0; i < count; ++i)
                    energy += juce::square ((double) audio.getSample (ch, i));
        }

        return energy / reader.sampleRate;
    };

    if (! exactly)
    {
        const auto before = energyOf (source), after = energyOf (*copy);
        const auto seconds = source.lengthInSamples / source.sampleRate, copied = copy->lengthInSamples / copy->sampleRate;
        // Very quiet sound is mostly noise that MP3 leaves out.
        return copied > seconds - 0.03 && copied < seconds + 0.2 && after >= 0.0 && (before < 1.0e-6 * seconds || (after > 0.7 * before && after < 1.4 * before));
    }

    if (copy->lengthInSamples != source.lengthInSamples || ! juce::exactlyEqual (copy->sampleRate, source.sampleRate))
        return false;

    juce::AudioBuffer<float> other ((int) source.numChannels, chunk);

    for (juce::int64 at = 0; at < source.lengthInSamples; at += chunk)
    {
        const auto count = (int) juce::jmin ((juce::int64) chunk, source.lengthInSamples - at);
        if (isStopped (stop) || ! source.read (&audio, 0, count, at, true, true) || ! copy->read (&other, 0, count, at, true, true))
            return false;

        for (int ch = 0; ch < audio.getNumChannels(); ++ch)
            if (! std::equal (audio.getReadPointer (ch), audio.getReadPointer (ch) + count, other.getReadPointer (ch)))
                return false;
    }

    return true;
}
}

//==============================================================================
juce::AudioFormatManager& formats()
{
    static juce::AudioFormatManager manager;
    static const auto once = []
    {
        manager.registerFormat (new juce::WavAudioFormat(), true);
        manager.registerFormat (new juce::AiffAudioFormat(), false);
        manager.registerFormat (new juce::FlacAudioFormat(), false);
        manager.registerFormat (new juce::OggVorbisAudioFormat(), false);
        manager.registerFormat (new juce::OpusAudioFormat(), false);
        manager.registerFormat (new juce::MP3AudioFormat(), false);

        // Last, for what the others cannot read: the first that can read a file gets it, and Apple's loses the end of some MP3 files.
       #if JUCE_MAC
        manager.registerFormat (new juce::CoreAudioFormat(), false);
       #elif JUCE_WINDOWS
        manager.registerFormat (new juce::WindowsMediaAudioFormat(), false);
       #endif

        return true;
    }();
    juce::ignoreUnused (once);
    return manager;
}

juce::String endingOf (Format format)
{
    return format == Format::wav ? ".wav" : format == Format::flac ? ".flac" : ".mp3";
}

std::unique_ptr<juce::AudioFormatWriter> writeWav (const juce::File& file, double sampleRate, int channels)
{
    juce::WavAudioFormat wav;
    return makeWriter (wav, file, sampleRate, channels);
}

//==============================================================================
juce::Result read (const juce::File& file, double sampleRate, double longestSeconds, juce::AudioBuffer<float>& audio, const Stop& stop)
{
    const std::unique_ptr<juce::AudioFormatReader> reader (formats().createReaderFor (file));

    if (reader == nullptr || reader->lengthInSamples < 1 || reader->sampleRate < 8000.0 || reader->sampleRate > 400000.0)
        return juce::Result::fail (quoted (file) + " is not a sound file that Barulheira can read.");

    if (reader->lengthInSamples > longestSeconds * reader->sampleRate)
        return juce::Result::fail (quoted (file) + " is longer than " + juce::String (juce::roundToInt (longestSeconds / 60.0)) + " minutes.");

    const auto length = (int) reader->lengthInSamples;
    juce::AudioBuffer<float> found (2, length);

    for (int at = 0; at < length; at += chunk)
    {
        if (isStopped (stop))
            return juce::Result::fail ("Stopped.");

        reader->read (&found, at, juce::jmin (chunk, length - at), at, true, true);
    }

    for (int ch = 0; ch < 2; ++ch)
        for (auto* x = found.getWritePointer (ch), *end = x + length; x != end; ++x)
            if (! std::isfinite (*x))
                *x = 0.0f;

    audio = juce::exactlyEqual (sampleRate, reader->sampleRate) ? std::move (found) : resample (found, reader->sampleRate, sampleRate, stop);
    return isStopped (stop) ? juce::Result::fail ("Stopped.") : juce::Result::ok();
}

juce::AudioBuffer<float> resample (const juce::AudioBuffer<float>& source, double from, double to, const Stop& stop)
{
    // Every new sample is a sum of its neighbours, weighted by a sinc under a Kaiser window. For a lower rate the sinc
    // gets wider, which takes out what that rate cannot hold.
    constexpr int crossings = 32, steps = 512;
    const auto width = juce::jmax (1.0, from / to), ratio = from / to;
    const auto reach = crossings * width;

    static const auto table = []
    {
        std::vector<float> values ((size_t) (crossings * steps + 2), 0.0f);
        const auto bessel = [] (double x)
        {
            auto sum = 1.0, term = 1.0;
            for (int k = 1; k < 40; ++k)
                sum += term *= juce::square (0.5 * x / k);
            return sum;
        };

        for (int i = 0; i <= crossings * steps; ++i)
        {
            const auto x = (double) i / steps, angle = juce::MathConstants<double>::pi * x * 0.95;      // ends a little below half the rate
            const auto window = bessel (9.0 * std::sqrt (juce::jmax (0.0, 1.0 - juce::square (x / crossings)))) / bessel (9.0);
            values[(size_t) i] = (float) (0.95 * window * (i == 0 ? 1.0 : std::sin (angle) / angle));
        }

        return values;
    }();

    const auto length = source.getNumSamples(), channels = source.getNumChannels();
    juce::AudioBuffer<float> result (channels, juce::jmax (1, (int) std::ceil (length / ratio)));
    std::vector<float> weights ((size_t) (2.0 * reach + 2.0));

    for (int i = 0; i < result.getNumSamples(); ++i)
    {
        if (i % chunk == 0 && isStopped (stop))
            break;

        const auto place = i * ratio;
        const auto first = juce::jmax (0, (int) std::ceil (place - reach)), last = juce::jmin (length - 1, (int) std::floor (place + reach));

        for (int k = first; k <= last; ++k)
        {
            const auto distance = std::abs (k - place) / width * steps;
            const auto at = juce::jmin ((size_t) distance, table.size() - 2);
            weights[(size_t) (k - first)] = (float) ((table[at] + (float) (distance - (double) at) * (table[at + 1] - table[at])) / width);
        }

        for (int ch = 0; ch < channels; ++ch)
        {
            const auto* x = source.getReadPointer (ch, first);
            auto sum = 0.0f;
            for (int k = 0; k <= last - first; ++k)
                sum += weights[(size_t) k] * x[k];
            result.setSample (ch, i, sum);
        }
    }

    return result;
}

juce::AudioBuffer<float> slowDown (const juce::AudioBuffer<float>& source, double sampleRate, double speed, const Stop& stop)
{
    signalsmith::stretch::SignalsmithStretch<float> stretch (1);
    stretch.presetDefault (source.getNumChannels(), (float) sampleRate);

    const auto channels = source.getNumChannels(), wanted = (int) std::ceil (source.getNumSamples() / speed);
    const auto start = stretch.outputSeekLength ((float) speed);        // it looks that far ahead

    // Silence behind the end, for the last look ahead.
    juce::AudioBuffer<float> padded (channels, source.getNumSamples() + 2 * start);
    padded.clear();
    for (int ch = 0; ch < channels; ++ch)
        padded.copyFrom (ch, 0, source, ch, 0, source.getNumSamples());

    juce::AudioBuffer<float> result (channels, wanted);
    std::vector<const float*> in ((size_t) channels);
    std::vector<float*> out ((size_t) channels);
    stretch.outputSeek (padded.getArrayOfReadPointers(), start);

    for (int done = 0; done < wanted && ! isStopped (stop); done += chunk)
    {
        const auto count = juce::jmin (chunk, wanted - done);
        const auto from = start + juce::roundToInt (done * speed), to = juce::jmin (padded.getNumSamples(), start + juce::roundToInt ((done + count) * speed));

        for (int ch = 0; ch < channels; ++ch)
        {
            in[(size_t) ch] = padded.getReadPointer (ch, from);
            out[(size_t) ch] = result.getWritePointer (ch, done);
        }

        stretch.process (in.data(), to - from, out.data(), count);
    }

    return result;
}

std::vector<juce::Range<float>> overview (const juce::AudioBuffer<float>& audio, int parts)
{
    std::vector<juce::Range<float>> result ((size_t) parts);
    const auto length = (juce::int64) audio.getNumSamples();

    for (int i = 0; i < parts; ++i)
    {
        const auto from = (int) (length * i / parts), to = (int) (length * (i + 1) / parts);

        for (int ch = 0; ch < audio.getNumChannels() && to > from; ++ch)
        {
            const auto range = audio.findMinMax (ch, from, to - from);
            result[(size_t) i] = ch == 0 ? range : result[(size_t) i].getUnionWith (range);
        }
    }

    return result;
}

//==============================================================================
juce::Result mix (const juce::File& guitar, const juce::File& track, const juce::File& target, const Stop& stop)
{
    const std::unique_ptr<juce::AudioFormatReader> first (formats().createReaderFor (guitar)), second (formats().createReaderFor (track));

    if (first == nullptr || second == nullptr || ! juce::exactlyEqual (first->sampleRate, second->sampleRate))
        return juce::Result::fail ("Cannot read the recording to mix it.");

    const auto channels = (int) juce::jmax (first->numChannels, second->numChannels);
    const auto length = juce::jmax (first->lengthInSamples, second->lengthInSamples);
    auto writer = writeWav (target, first->sampleRate, channels);
    const auto full = juce::Result::fail ("Cannot write " + quoted (target) + ". Is the disk full?");

    if (writer == nullptr)
        return full;

    dsp::Limiter limiter;
    limiter.prepare (first->sampleRate);
    limiter.set (true);
    juce::AudioBuffer<float> sum (channels, chunk), other (channels, chunk);

    for (juce::int64 at = 0; at < length; at += chunk)
    {
        const auto count = (int) juce::jmin ((juce::int64) chunk, length - at);

        // Behind the end of a file the reader gives silence. With both flags set, a file with one channel goes to both sides.
        if (first->read (&sum, 0, count, at, true, true) && second->read (&other, 0, count, at, true, true) && ! isStopped (stop))
        {
            for (int ch = 0; ch < channels; ++ch)
                sum.addFrom (ch, 0, other, ch, 0, count);

            for (int i = 0; i < count; ++i)
            {
                auto peak = 0.0f;
                for (int ch = 0; ch < channels; ++ch)
                    peak = juce::jmax (peak, std::abs (sum.getSample (ch, i)));

                const auto gain = limiter.next (peak);
                for (int ch = 0; ch < channels; ++ch)
                    sum.getWritePointer (ch)[i] *= gain;
            }

            if (writer->writeFromAudioSampleBuffer (sum, 0, count))
                continue;
        }

        writer = nullptr;
        target.deleteFile();
        return full;
    }

    return juce::Result::ok();
}

juce::Result convert (const juce::File& wav, Format format, juce::File& converted, const Stop& stop)
{
    converted = wav;

    if (format == Format::wav)
        return juce::Result::ok();

    std::unique_ptr<juce::AudioFormatReader> source (formats().createReaderFor (wav));
    if (source == nullptr)
        return juce::Result::fail ("Cannot read " + quoted (wav) + ".");

    const auto target = wav.withFileExtension (endingOf (format));
    if (target.exists())
        return juce::Result::fail (quoted (target) + " exists already.");

    auto result = format == Format::flac ? writeFlac (*source, target, stop) : writeMp3 (*source, target, stop);

    if (result.wasOk() && ! isComplete (*source, target, format == Format::flac, stop))
        result = juce::Result::fail (isStopped (stop) ? juce::String ("Stopped.") : quoted (target) + " was not written completely.");

    source = nullptr;       // Windows deletes no open file

    if (result.failed())
    {
        target.deleteFile();
        return result;
    }

    converted = target;
    target.setLastModificationTime (wav.getLastModificationTime());     // still the same recording
    return wav.deleteFile() ? juce::Result::ok() : juce::Result::fail ("Cannot delete " + quoted (wav) + ". The converted file is beside it.");
}
}
