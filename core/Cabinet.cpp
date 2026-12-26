#include "Cabinet.h"
#include "studio/SoundFiles.h"

#include <juce_audio_formats/juce_audio_formats.h>

namespace barulheira
{
const CabType* findCabType (const juce::String& id)
{
    for (const auto& type : cabTypes())
        if (type.id == id)
            return &type;

    return nullptr;
}

//==============================================================================
std::shared_ptr<const CabFile> CabFile::read (const juce::File& source, juce::String& why)
{
    juce::AudioFormatManager formats;
    formats.registerBasicFormats();
    const std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (source));

    if (reader == nullptr || reader->lengthInSamples < 1 || reader->sampleRate < 8000.0 || reader->sampleRate > 400000.0)
    {
        why = "\"" + source.getFileName() + "\" is not a sound file that Barulheira can read.";
        return nullptr;
    }

    auto result = std::make_shared<CabFile>();
    result->path = source.getFullPathName();
    result->sampleRate = reader->sampleRate;

    juce::AudioBuffer<float> audio (1, (int) juce::jmin (reader->lengthInSamples, (juce::int64) (longestSeconds * reader->sampleRate)));
    reader->read (&audio, 0, audio.getNumSamples(), 0, true, false);
    result->samples.assign (audio.getReadPointer (0), audio.getReadPointer (0) + audio.getNumSamples());

    for (auto& x : result->samples)
        if (! std::isfinite (x))
            x = 0.0f;

    result->gain = dsp::loudnessCorrection (result->samples, result->sampleRate);

    if (juce::exactlyEqual (result->gain, 0.0))
    {
        why = "\"" + source.getFileName() + "\" is silent.";
        return nullptr;
    }

    return result;
}

juce::String CabFile::toText() const
{
    juce::MemoryOutputStream out;

    for (const auto x : samples)
        out.writeFloat (x);

    return juce::String (sampleRate) + "," + juce::Base64::toBase64 (out.getData(), out.getDataSize());
}

std::shared_ptr<const CabFile> CabFile::fromText (const juce::String& text, const juce::String& path)
{
    juce::MemoryOutputStream data;
    auto result = std::make_shared<CabFile>();
    result->path = path;
    result->sampleRate = text.upToFirstOccurrenceOf (",", false, false).getDoubleValue();

    if (! juce::Base64::convertFromBase64 (data, text.fromFirstOccurrenceOf (",", false, false)) || result->sampleRate < 8000.0 || result->sampleRate > 400000.0)
        return nullptr;

    juce::MemoryInputStream in (data.getData(), data.getDataSize(), false);
    result->samples.resize (juce::jmin (data.getDataSize() / sizeof (float), (size_t) (longestSeconds * result->sampleRate)));

    for (auto& x : result->samples)
        if (x = in.readFloat(); ! std::isfinite (x))
            x = 0.0f;

    result->gain = dsp::loudnessCorrection (result->samples, result->sampleRate);
    return result->samples.empty() ? nullptr : result;
}

//==============================================================================
Cabinet::MicParameters::MicParameters (ParameterState& params, const juce::String& slot, const juce::String& number)
    : type (*params.getRawParameterValue (slot + "_mic" + number)), position (*params.getRawParameterValue (slot + "_position" + number)),
      distance (*params.getRawParameterValue (slot + "_distance" + number))
{
}

Cabinet::Cabinet (ParameterState& params, const juce::String& slot)
    : mics { MicParameters { params, slot, {} }, MicParameters { params, slot, "2" } },
      blend (*params.getRawParameterValue (slot + "_blend")), lowCut (*params.getRawParameterValue (slot + "_lowcut")),
      highCut (*params.getRawParameterValue (slot + "_highcut"))
{
    low.setType (juce::dsp::StateVariableTPTFilterType::highpass);
    high.setType (juce::dsp::StateVariableTPTFilterType::lowpass);
}

void Cabinet::set (const juce::String& cabID, std::shared_ptr<const CabFile> cabFile)
{
    cab = cabID;
    file = std::move (cabFile);
    refresh();
}

Cabinet::Settings Cabinet::getSettings() const
{
    const auto* type = findCabType (cab);

    // Only a cabinet with a model has a microphone.
    if (type == nullptr || type->model == nullptr)
        return { cab, file };

    Settings result { cab, nullptr, { mics[0], mics[1] }, blend };

    // Turning the knobs of a microphone that is not heard changes nothing.
    if (result.blend <= 0.0f)
        result.mics[1] = {};
    if (result.blend >= 100.0f)
        result.mics[0] = {};

    return result;
}

const std::vector<float>& Cabinet::listen (const CabType& type, const Mic& mic, Take& take) const
{
    if (take.impulse.empty() || take.cab != type.id || ! juce::exactlyEqual (take.rate, spec.sampleRate) || ! (take.mic == mic))
        take = { type.id, spec.sampleRate, mic, dsp::makeImpulse (*type.model, { (dsp::Microphone::Type) juce::roundToInt (mic.type), 0.01 * mic.position, 0.01 * mic.distance }, spec.sampleRate) };

    return take.impulse;
}

juce::AudioBuffer<float> Cabinet::makeImpulse (const Settings& s)
{
    std::vector<float> impulse { 1.0f };
    auto gain = 1.0;

    if (s.cab == CabFile::cabID && s.file != nullptr)
    {
        impulse = s.file->samples;
        gain = s.file->gain;

        // JUCE would draw straight lines between the samples, which takes away treble.
        if (! juce::exactlyEqual (s.file->sampleRate, spec.sampleRate))
        {
            juce::AudioBuffer<float> response (1, (int) impulse.size());
            response.copyFrom (0, 0, impulse.data(), (int) impulse.size());
            response = sound_files::resample (response, s.file->sampleRate, spec.sampleRate, {});
            impulse.assign (response.getReadPointer (0), response.getReadPointer (0) + response.getNumSamples());
            gain = dsp::loudnessCorrection (impulse, spec.sampleRate);
        }
    }
    else if (const auto* type = findCabType (s.cab); type != nullptr && type->model != nullptr)
    {
        const auto share = 0.01f * s.blend;

        if (share <= 0.0f || share >= 1.0f)
        {
            const auto only = share > 0.0f ? 1u : 0u;
            impulse = listen (*type, s.mics[only], takes[only]);
        }
        else
        {
            const auto &first = listen (*type, s.mics[0], takes[0]), &second = listen (*type, s.mics[1], takes[1]);
            impulse.resize (juce::jmin (first.size(), second.size()));

            for (size_t i = 0; i < impulse.size(); ++i)
                impulse[i] = (1.0f - share) * first[i] + share * second[i];

            gain = dsp::loudnessCorrection (impulse, spec.sampleRate);
        }
    }

    juce::AudioBuffer<float> result (1, (int) impulse.size());
    result.copyFrom (0, 0, impulse.data(), (int) impulse.size(), (float) gain);
    return result;
}

/** In this order it is ready at once. JUCE could also change the impulse response of one that is in use, but takes its time for that. */
std::unique_ptr<juce::dsp::Convolution> Cabinet::makeConvolution (const Settings& s)
{
    auto result = std::make_unique<juce::dsp::Convolution> (*queue);
    result->loadImpulseResponse (makeImpulse (s), spec.sampleRate, juce::dsp::Convolution::Stereo::no, juce::dsp::Convolution::Trim::no, juce::dsp::Convolution::Normalise::no);
    result->prepare (spec);
    return result;
}

void Cabinet::prepare (double sampleRate, int maximumBlock, int channels)
{
    spec = { sampleRate, (juce::uint32) maximumBlock, (juce::uint32) channels };
    made = getSettings();
    waiting = false;
    convolution = makeConvolution (made);
    for (auto* unused : { &before, &next, &finished })
        unused->reset();

    old.setSize (channels, maximumBlock);
    fade.reset (sampleRate, fadeSeconds);

    low.prepare (spec);
    high.prepare (spec);
    lowHertz.reset (sampleRate, 0.050);
    highHertz.reset (sampleRate, 0.050);
    reset();
}

void Cabinet::refresh()
{
    if (spec.sampleRate <= 0.0)
        return;

    std::unique_ptr<juce::dsp::Convolution> unused, wanted;

    if (const auto settings = getSettings(); ! (settings == made))
    {
        wanted = makeConvolution (settings);
        made = settings;
    }

    const juce::SpinLock::ScopedLockType lock (handOver);
    std::swap (finished, unused);

    if (wanted != nullptr)
    {
        std::swap (next, wanted);
        waiting = true;
    }
}

/** Takes the next one, and gives back the one that has faded out. */
void Cabinet::change()
{
    if (! waiting && (before == nullptr || fade.isSmoothing()))
        return;

    const juce::SpinLock::ScopedTryLockType lock (handOver);

    if (! lock.isLocked())
        return;

    if (! fade.isSmoothing() && finished == nullptr)
        std::swap (before, finished);

    if (waiting && before == nullptr)
    {
        std::swap (before, convolution);
        std::swap (convolution, next);
        waiting = false;
        fade.setCurrentAndTargetValue (0.0f);
        fade.setTargetValue (1.0f);
    }
}

void Cabinet::reset()
{
    if (convolution != nullptr)
        convolution->reset();

    fade.setCurrentAndTargetValue (1.0f);
    low.reset();
    high.reset();
    lowHertz.setCurrentAndTargetValue (lowCut);
    highHertz.setCurrentAndTargetValue (highCut);
}

void Cabinet::process (juce::AudioBuffer<float>& audio)
{
    change();
    juce::dsp::AudioBlock<float> all (audio);

    if (fade.isSmoothing())
    {
        const auto length = audio.getNumSamples(), channels = audio.getNumChannels();
        jassert (length <= old.getNumSamples());
        for (int ch = 0; ch < channels; ++ch)
            old.copyFrom (ch, 0, audio, ch, 0, length);

        auto part = juce::dsp::AudioBlock<float> (old).getSubsetChannelBlock (0, (size_t) channels).getSubBlock (0, (size_t) length);
        before->process (juce::dsp::ProcessContextReplacing<float> (part));
        convolution->process (juce::dsp::ProcessContextReplacing<float> (all));

        for (int i = 0; i < length; ++i)
        {
            const auto share = fade.getNextValue();
            for (int ch = 0; ch < channels; ++ch)
                audio.setSample (ch, i, old.getSample (ch, i) + share * (audio.getSample (ch, i) - old.getSample (ch, i)));
        }
    }
    else
    {
        convolution->process (juce::dsp::ProcessContextReplacing<float> (all));
    }

    lowHertz.setTargetValue (lowCut);
    highHertz.setTargetValue (highCut);

    for (size_t start = 0; start < all.getNumSamples(); start += 32)
    {
        auto part = all.getSubBlock (start, juce::jmin ((size_t) 32, all.getNumSamples() - start));
        const juce::dsp::ProcessContextReplacing<float> context (part);
        const auto from = lowHertz.skip ((int) part.getNumSamples()), to = highHertz.skip ((int) part.getNumSamples());

        if (from > lowestCut)
        {
            low.setCutoffFrequency (from);
            low.process (context);
        }

        if (to < highestCut)
        {
            high.setCutoffFrequency (juce::jmin (to, 0.45f * (float) spec.sampleRate));
            high.process (context);
        }
    }
}
}
