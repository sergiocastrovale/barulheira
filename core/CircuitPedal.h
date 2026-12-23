#pragma once

#include "Pedal.h"
#include "dsp/Section.h"

namespace barulheira
{
/** A pedal that is its circuit and nothing else: volts in, volts out.

    Circuit needs a type Controls and prepare(), reset(), setControls() and process(). The pedal
    names its knobs and turns their positions into Controls. The circuit runs at about 384 kHz, or
    at the rate it asks for with a constant named wantedRate.
*/
template <typename Circuit>
class CircuitPedal : public Pedal
{
public:
    static constexpr double fullScaleVolts = 1.0;   // what 0 dBFS means to the circuit

protected:
    CircuitPedal (ParameterState& state, const juce::String& pedalID, std::initializer_list<const char*> knobIDs) : Pedal (state, pedalID)
    {
        for (const auto* control : knobIDs)
            knobs.push_back ({ &raw (control), {} });
    }

    virtual typename Circuit::Controls getControls() const = 0;

    /** Changes whenever a switch does. */
    virtual int getSwitches() const                             { return 0; }

    /** Position of a knob from 0 to 1, in the order given to the constructor. */
    double knob (size_t index) const                            { return knobs[index].position.getCurrentValue(); }

private:
    static constexpr double wantedRate()
    {
        if constexpr (requires { Circuit::wantedRate; })
            return Circuit::wantedRate;
        else
            return 384000.0;
    }

    static constexpr int controlInterval = 128;     // oversampled samples between knob updates

    struct KnobState
    {
        const std::atomic<float>* percent;
        juce::SmoothedValue<float> position;        // at the oversampled rate
    };

    void prepareEffect() override
    {
        size_t doublings = 0;
        while (sampleRate * (double) (1 << doublings) < 0.9 * wantedRate())
            ++doublings;

        oversampling = std::make_unique<juce::dsp::Oversampling<float>> ((size_t) channels, doublings,
                                                                         juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
        oversampling->initProcessing ((size_t) maximumBlock);
        setEffectLatency (juce::roundToInt (oversampling->getLatencyInSamples()));

        const auto rate = sampleRate * (double) oversampling->getOversamplingFactor();
        for (auto& k : knobs)
            k.position.reset (rate, 0.030);

        jumpToKnobs();
        circuit.prepare (rate, getControls());
    }

    void resetEffect() override
    {
        jumpToKnobs();
        circuit.reset (getControls());
        oversampling->reset();
        untilControl = 0;
    }

    void jumpToKnobs()
    {
        for (auto& k : knobs)
            k.position.setCurrentAndTargetValue (*k.percent * 0.01f);

        switches = getSwitches();
    }

    void updateControls()
    {
        const auto before = std::exchange (switches, getSwitches());
        auto changed = before != switches;

        for (auto& k : knobs)
        {
            changed = changed || k.position.isSmoothing();
            k.position.skip (controlInterval);
        }

        if (changed)
            circuit.setControls (getControls());
    }

    void processEffect (juce::AudioBuffer<float>& buffer) override
    {
        using dsp::circuit::Pair;

        for (auto& k : knobs)
            k.position.setTargetValue (*k.percent * 0.01f);

        juce::dsp::AudioBlock<float> block (buffer);
        auto fast = oversampling->processSamplesUp (block);
        auto* left = fast.getChannelPointer (0);
        auto* right = fast.getChannelPointer (fast.getNumChannels() - 1);       // the same one in mono

        for (size_t i = 0; i < fast.getNumSamples(); ++i)
        {
            if (untilControl-- == 0)
            {
                untilControl = controlInterval - 1;
                updateControls();
            }

            std::array<double, Pair::size> volts { left[i] * fullScaleVolts, right[i] * fullScaleVolts };
            circuit.process (Pair::load (volts.data())).store (volts.data());
            left[i]  = (float) (volts[0] / fullScaleVolts);
            right[i] = (float) (volts[1] / fullScaleVolts);
        }

        oversampling->processSamplesDown (block);
    }

    Circuit circuit;
    std::vector<KnobState> knobs;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;
    int untilControl = 0, switches = 0;
};
}
