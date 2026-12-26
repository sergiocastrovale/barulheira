#pragma once

#include <juce_dsp/juce_dsp.h>

namespace barulheira::dsp
{
/** Plays audio through an impulse response, without a delay. It has no thread and needs no lock: made on one thread, it can
    be handed to another. That is why it is not juce::dsp::Convolution, which sends messages through a queue for one writer.

    The impulse response is cut into parts. A part of the input is transformed once, and then used with one part of the
    impulse response after the other while it gets older. The part that is not complete yet is transformed again at every
    call, as if silence came next.
*/
class Convolver
{
public:
    /** Allocates. All channels go through the same impulse response. usualBlock only matters for the speed. */
    Convolver (const std::vector<float>& impulse, int channels, int usualBlock)
        : part (partFor ((int) impulse.size(), usualBlock)), count (juce::jmax (1, ((int) impulse.size() + part - 1) / part)),
          fft (juce::roundToInt (std::log2 (2 * part))), response (count, bins), work ((size_t) (4 * part)), sum ((size_t) (2 * bins))
    {
        for (int i = 0; i < count; ++i)
        {
            juce::FloatVectorOperations::clear (work.data(), (int) work.size());
            const auto start = i * part, length = juce::jmin (part, (int) impulse.size() - start);
            if (length > 0)
                juce::FloatVectorOperations::copy (work.data(), impulse.data() + start, length);
            transform (response[i]);
        }

        for (int ch = 0; ch < channels; ++ch)
            states.push_back (std::make_unique<Channel> (count, part));
    }

    void reset()
    {
        for (auto& state : states)
            state->reset();
    }

    void process (float* const* audio, int channels, int length)
    {
        jassert (channels <= (int) states.size());

        for (int ch = 0; ch < channels; ++ch)
            for (int start = 0; start < length;)
                start += processPart (*states[(size_t) ch], audio[ch] + start, length - start);
    }

private:
    /** Long ones make the transforms slow, which come at every call, and short ones make too many parts. */
    static int partFor (int impulseLength, int usualBlock)
    {
        return juce::jlimit (64, 512, juce::nextPowerOfTwo (juce::jmax (usualBlock, impulseLength / 384)));
    }

    /** Spectra behind each other: first all real parts of one, then its imaginary parts. */
    struct Spectra
    {
        Spectra (int number, int bins) : size (2 * bins), values ((size_t) (number * size)) {}

        float* operator[] (int index)               { return values.data() + index * size; }
        const float* operator[] (int index) const   { return values.data() + index * size; }

        const int size;
        std::vector<float> values;
    };

    struct Channel
    {
        Channel (int number, int part) : heard (number, part + 1), older (1, part + 1), input ((size_t) (2 * part)) {}

        void reset()
        {
            for (auto* values : { &heard.values, &older.values, &input })
                juce::FloatVectorOperations::clear (values->data(), (int) values->size());
            newest = filled = 0;
        }

        Spectra heard;                  // the parts of the input, as many as the impulse response has
        Spectra older;                  // what all complete ones add to the output now
        std::vector<float> input;       // the part before, and the one that fills up
        int newest = 0, filled = 0;
    };

    int processPart (Channel& c, float* audio, int length)
    {
        const auto now = juce::jmin (length, part - c.filled);
        juce::FloatVectorOperations::copy (c.input.data() + part + c.filled, audio, now);

        juce::FloatVectorOperations::copy (work.data(), c.input.data(), 2 * part);
        transform (c.heard[c.newest]);

        juce::FloatVectorOperations::copy (sum.data(), c.older[0], 2 * bins);
        addProduct (sum.data(), c.heard[c.newest], response[0]);

        for (int i = 0; i < bins; ++i)
        {
            work[(size_t) (2 * i)] = sum[(size_t) i];
            work[(size_t) (2 * i + 1)] = sum[(size_t) (bins + i)];
        }

        fft.performRealOnlyInverseTransform (work.data());
        juce::FloatVectorOperations::copy (audio, work.data() + part + c.filled, now);
        c.filled += now;

        if (c.filled == part)
            startPart (c);

        return now;
    }

    void startPart (Channel& c)
    {
        juce::FloatVectorOperations::copy (c.input.data(), c.input.data() + part, part);
        juce::FloatVectorOperations::clear (c.input.data() + part, part);
        c.filled = 0;
        c.newest = (c.newest + 1) % count;
        juce::FloatVectorOperations::clear (c.older[0], 2 * bins);

        for (int age = 1; age < count; ++age)
            addProduct (c.older[0], c.heard[(c.newest + count - age) % count], response[age]);
    }

    /** From work, which it overwrites. */
    void transform (float* target)
    {
        fft.performRealOnlyForwardTransform (work.data(), true);

        for (int i = 0; i < bins; ++i)
        {
            target[i] = work[(size_t) (2 * i)];
            target[bins + i] = work[(size_t) (2 * i + 1)];
        }
    }

    void addProduct (float* total, const float* a, const float* b) const
    {
        juce::FloatVectorOperations::addWithMultiply (total, a, b, bins);
        juce::FloatVectorOperations::subtractWithMultiply (total, a + bins, b + bins, bins);
        juce::FloatVectorOperations::addWithMultiply (total + bins, a, b + bins, bins);
        juce::FloatVectorOperations::addWithMultiply (total + bins, a + bins, b, bins);
    }

    const int part, bins = part + 1, count;     // a transform is two parts long, so that nothing at its end comes back at its start
    juce::dsp::FFT fft;
    Spectra response;
    std::vector<float> work, sum;
    std::vector<std::unique_ptr<Channel>> states;
};
}
