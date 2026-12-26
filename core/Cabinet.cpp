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
    if (take.impulse.empty() || take.cab != type.id || ! juce::exactlyEqual (take.rate, sampleRate) || ! (take.mic == mic))
        take = { type.id, sampleRate, mic, dsp::makeImpulse (*type.model, { (dsp::Microphone::Type) juce::roundToInt (mic.type), 0.01 * mic.position, 0.01 * mic.distance }, sampleRate) };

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
        if (! juce::exactlyEqual (s.file->sampleRate, sampleRate))
        {
            juce::AudioBuffer<float> response (1, (int) impulse.size());
            response.copyFrom (0, 0, impulse.data(), (int) impulse.size());
            response = sound_files::resample (response, s.file->sampleRate, sampleRate, {});
            impulse.assign (response.getReadPointer (0), response.getReadPointer (0) + response.getNumSamples());
            gain = dsp::loudnessCorrection (impulse, sampleRate);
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

            gain = dsp::loudnessCorrection (impulse, sampleRate);
        }
    }

    juce::AudioBuffer<float> result (1, (int) impulse.size());
    result.copyFrom (0, 0, impulse.data(), (int) impulse.size(), (float) gain);
    return result;
}

void Cabinet::prepare (double newSampleRate, int maximumBlock, int channels)
{
    sampleRate = newSampleRate;
    made = getSettings();
    waiting = false;

    const juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32) maximumBlock, (juce::uint32) channels };

    // In this order the impulse response is ready for the very first block.
    convolution.loadImpulseResponse (makeImpulse (made), sampleRate, juce::dsp::Convolution::Stereo::no, juce::dsp::Convolution::Trim::no, juce::dsp::Convolution::Normalise::no);
    convolution.prepare (spec);

    low.prepare (spec);
    high.prepare (spec);
    lowHertz.reset (sampleRate, 0.050);
    highHertz.reset (sampleRate, 0.050);
    reset();
}

void Cabinet::refresh()
{
    if (sampleRate <= 0.0)
        return;

    if (const auto wanted = getSettings(); ! (wanted == made))
    {
        auto impulse = makeImpulse (wanted);
        made = wanted;

        const juce::SpinLock::ScopedLockType lock (handOver);
        std::swap (next, impulse);
        waiting = true;
    }
}

void Cabinet::reset()
{
    convolution.reset();
    low.reset();
    high.reset();
    lowHertz.setCurrentAndTargetValue (lowCut);
    highHertz.setCurrentAndTargetValue (highCut);
}

void Cabinet::process (juce::AudioBuffer<float>& audio)
{
    if (waiting)
    {
        const juce::SpinLock::ScopedTryLockType lock (handOver);

        if (lock.isLocked())
        {
            waiting = false;
            convolution.loadImpulseResponse (std::move (next), sampleRate, juce::dsp::Convolution::Stereo::no, juce::dsp::Convolution::Trim::no, juce::dsp::Convolution::Normalise::no);
        }
    }

    juce::dsp::AudioBlock<float> all (audio);
    convolution.process (juce::dsp::ProcessContextReplacing<float> (all));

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
            high.setCutoffFrequency (juce::jmin (to, 0.45f * (float) sampleRate));
            high.process (context);
        }
    }
}
}
