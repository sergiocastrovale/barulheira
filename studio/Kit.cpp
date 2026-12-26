#include "Kit.h"

namespace barulheira
{
namespace
{
Kit::Files files = nullptr;
}

void Kit::setFiles (Files f)            { files = f; }
bool Kit::exists()                      { return files != nullptr; }

juce::String Kit::readText (const char* name)
{
    auto bytes = 0;
    const auto* data = files != nullptr ? files (name, bytes) : nullptr;
    return data != nullptr ? juce::String::fromUTF8 (data, bytes) : juce::String();
}

juce::String Kit::nameOf (Drum drum)
{
    static const juce::StringArray names { "kick", "snare", "hat", "open", "tom1", "tom2", "tom3", "tom4", "crash1", "crash2", "ride", "bell", "china" };
    return names[(int) drum];
}

std::shared_ptr<const Kit> Kit::load (double sampleRate, const sound_files::Stop& stop)
{
    auto kit = std::make_shared<Kit>();
    kit->sampleRate = sampleRate;
    const auto lines = juce::StringArray::fromLines (readText ("kit_txt"));

    for (int d = 0; d < drumCount; ++d)
    {
        const auto name = nameOf ((Drum) d);
        auto& sound = kit->sounds[(size_t) d];
        auto bytes = 0;
        const auto* data = files != nullptr ? files ((name + "_flac").toRawUTF8(), bytes) : nullptr;

        if (data == nullptr)
            return nullptr;

        juce::FlacAudioFormat flac;
        const std::unique_ptr<juce::AudioFormatReader> reader (flac.createReaderFor (new juce::MemoryInputStream (data, (size_t) bytes, false), true));

        if (reader == nullptr || reader->numChannels != 2)
            return nullptr;

        for (const auto& line : lines)
        {
            const auto words = juce::StringArray::fromTokens (line, " ", {});

            if (words[0] != name || words.size() != 5)
                continue;

            if (stop != nullptr && stop())
                return nullptr;

            const auto layer = (size_t) words[1].getIntValue();
            const auto level = words[4].getFloatValue();
            juce::AudioBuffer<float> hit (2, words[3].getIntValue());
            reader->read (&hit, 0, hit.getNumSamples(), words[2].getIntValue(), true, true);

            if (! juce::exactlyEqual (reader->sampleRate, sampleRate))
                hit = sound_files::resample (hit, reader->sampleRate, sampleRate, stop);

            sound.layers.resize (juce::jmax (sound.layers.size(), layer));
            sound.layers[layer - 1].samples.push_back ({ (int) sound.audio.size(), hit.getNumSamples(), juce::Decibels::decibelsToGain (level) / 32767.0f });
            sound.layers[layer - 1].level += level;

            for (int i = 0; i < hit.getNumSamples(); ++i)
                for (int ch = 0; ch < 2; ++ch)
                    sound.audio.push_back ((juce::int16) juce::jlimit (-32767, 32767, juce::roundToInt (32767.0f * hit.getSample (ch, i))));
        }

        if (sound.layers.empty())
            return nullptr;

        for (auto& layer : sound.layers)
            layer.level /= (float) layer.samples.size();
    }

    return kit;
}

Kit::Hit Kit::get (Drum drum, float strength, juce::uint32 any) const
{
    const auto& sound = sounds[(size_t) drum];
    const auto& layers = sound.layers;

    // The strength asks for a level, and the hits that were closest to it are made as loud as that.
    const auto wanted = juce::jmap (juce::jlimit (0.0f, 1.0f, strength), layers.front().level, layers.back().level);
    const auto* best = &layers.front();
    for (const auto& layer : layers)
        if (std::abs (layer.level - wanted) < std::abs (best->level - wanted))
            best = &layer;

    const auto& sample = best->samples[any % best->samples.size()];
    return { sound.audio.data() + sample.start, sample.length, sample.gain * juce::Decibels::decibelsToGain (wanted - best->level) };
}
}
