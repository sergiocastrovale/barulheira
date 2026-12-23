#pragma once

#include <juce_dsp/juce_dsp.h>

#include <array>

namespace barulheira::dsp
{
/** Bass shelf, mid bell and treble shelf. Each band at 0 dB is an exact pass-through. */
class ToneStack
{
public:
    static constexpr int    maxChannels = 2;
    static constexpr double bassHz = 100.0, midHz = 650.0, trebleHz = 3500.0;
    static constexpr double shelfQ = 0.7071, midQ = 0.7;

    enum Band { bass, mid, treble, numBands };

    void prepare (double newSampleRate, std::array<float, numBands> gainsDb)
    {
        sampleRate = newSampleRate;

        for (auto& gain : gains)
            gain.reset (sampleRate, 0.030);

        reset (gainsDb);
    }

    /** Forgets the past and jumps to these gains. */
    void reset (std::array<float, numBands> gainsDb)
    {
        for (size_t b = 0; b < numBands; ++b)
        {
            gains[b].setCurrentAndTargetValue (gainsDb[b]);
            updateBand (b);
        }

        for (auto& band : states)
            band.fill ({});

        untilUpdate = 0;
    }

    void setGains (std::array<float, numBands> gainsDb)
    {
        for (size_t b = 0; b < numBands; ++b)
            gains[b].setTargetValue (gainsDb[b]);
    }

    void process (float* const* channels, int numChannels, int numSamples)
    {
        for (int i = 0; i < numSamples; ++i)
        {
            if (untilUpdate == 0)
            {
                for (size_t b = 0; b < numBands; ++b)
                {
                    if (gains[b].isSmoothing())
                    {
                        gains[b].skip (updateInterval);
                        updateBand (b);
                    }
                }

                untilUpdate = updateInterval;
            }

            --untilUpdate;

            for (int ch = 0; ch < juce::jmin (numChannels, maxChannels); ++ch)
            {
                auto x = (double) channels[ch][i];

                for (size_t b = 0; b < numBands; ++b)
                {
                    const auto& c = coefficients[b];
                    auto& s = states[b][(size_t) ch];
                    const auto y = c.b0 * x + s.z1;
                    s.z1 = c.b1 * x - c.a1 * y + s.z2;
                    s.z2 = c.b2 * x - c.a2 * y;
                    x = y;
                }

                channels[ch][i] = (float) x;
            }
        }
    }

private:
    static constexpr int updateInterval = 16;

    struct Coefficients { double b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0; };
    struct State        { double z1 = 0, z2 = 0; };

    void updateBand (size_t b)
    {
        using Maker = juce::dsp::IIR::ArrayCoefficients<double>;

        const auto gain = std::pow (10.0, (double) gains[b].getCurrentValue() / 20.0);
        const auto c = b == bass ? Maker::makeLowShelf   (sampleRate, bassHz,   shelfQ, gain)
                     : b == mid  ? Maker::makePeakFilter (sampleRate, midHz,    midQ,   gain)
                                 : Maker::makeHighShelf  (sampleRate, trebleHz, shelfQ, gain);

        coefficients[b] = { c[0] / c[3], c[1] / c[3], c[2] / c[3], c[4] / c[3], c[5] / c[3] };
    }

    double sampleRate = 44100.0;
    std::array<juce::SmoothedValue<float>, numBands> gains;
    std::array<Coefficients, numBands> coefficients;
    std::array<std::array<State, maxChannels>, numBands> states;
    int untilUpdate = 0;
};
}
