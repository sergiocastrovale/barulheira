#pragma once

#include "Amp.h"
#include "Pedal.h"
#include "dsp/Section.h"

namespace barulheira
{
/** How often the sample rate has to be doubled to reach about the wanted one. */
inline size_t oversamplingSteps (double sampleRate, double wantedRate)
{
    size_t doublings = 0;
    while (sampleRate * (double) (1 << doublings) < 0.9 * wantedRate)
        ++doublings;

    return doublings;
}

inline std::unique_ptr<juce::dsp::Oversampling<float>> makeOversampling (double sampleRate, double wantedRate, int channels)
{
    return std::make_unique<juce::dsp::Oversampling<float>> ((size_t) channels, oversamplingSteps (sampleRate, wantedRate),
                                                             juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true, true);
}

/** The delay, in samples, of a circuit that wants this rate. */
inline int oversamplingLatency (double sampleRate, double wantedRate)
{
    return juce::roundToInt (makeOversampling (sampleRate, wantedRate, 1)->getLatencyInSamples());
}

/** A pedal or an amp that is its circuit and nothing else: volts in, volts out.

    Circuit needs a type Controls and prepare(), reset(), setControls() and process(). The stage
    names its knobs and turns their positions into Controls. The circuit runs at about 384 kHz, or
    at the rate it asks for with a constant named wantedRate.

    An amp without a signal would cost as much as one that plays. So once it has been silent for a
    while, it stops until something comes in or a knob moves. By then its voltages have settled, so
    it goes on as if it had never stopped. Not so with a tremolo or a chorus, which would come back at
    another point of its swing: a circuit with a constant named neverRests always goes on.
*/
template <typename Circuit, typename Base>
class CircuitStage : public Base
{
public:
    static constexpr double fullScaleVolts = 1.0;   // what 0 dBFS means to the circuit

    /** Volts that come out as 0 dBFS. The same as at the input, unless the circuit has a constant with that name. */
    static constexpr double fullScaleOutput()
    {
        if constexpr (requires { Circuit::fullScaleOutput; })
            return Circuit::fullScaleOutput;
        else
            return fullScaleVolts;
    }

protected:
    CircuitStage (ParameterState& state, const juce::String& idOfStage, std::initializer_list<const char*> knobIDs) : Base (state, idOfStage)
    {
        for (const auto* control : knobIDs)
            knobs.push_back ({ &this->raw (control), {} });
    }

    virtual typename Circuit::Controls getControls() const = 0;

    /** Changes whenever a switch does. */
    virtual int getSwitches() const                             { return 0; }

    /** Called after each block, on the audio thread. For what the front shows of the circuit, like a meter. */
    virtual void observe (Circuit&)                             {}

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

    static constexpr bool canRest = std::is_base_of_v<Amp, Base> && ! requires { Circuit::neverRests; };    // pedals cost little
    static constexpr float silentInput = 1.0e-8f, silentOutput = 1.0e-7f;
    static constexpr double secondsUntilRest = 30.0;                    // some amps need that long until nothing in them moves any more

    static constexpr int longestCycle = 240;                            // springs are calculated every few samples, mostly in cycles of 20, and have to stay in step

    static constexpr int controlInterval = 128;     // oversampled samples between knob updates

    struct KnobState
    {
        const std::atomic<float>* percent;
        juce::SmoothedValue<float> position;        // at the oversampled rate
    };

    void prepareEffect() override
    {
        oversampling = makeOversampling (this->sampleRate, wantedRate(), this->channels);
        oversampling->initProcessing ((size_t) this->maximumBlock);
        this->setEffectLatency (juce::roundToInt (oversampling->getLatencyInSamples()));

        const auto rate = this->sampleRate * (double) oversampling->getOversamplingFactor();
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
        silentSamples = missed = 0;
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

    bool isMoving() const
    {
        return switches != getSwitches() || std::any_of (knobs.begin(), knobs.end(), [] (const KnobState& k) { return k.position.isSmoothing(); });
    }

    void processEffect (juce::AudioBuffer<float>& buffer) override
    {
        for (auto& k : knobs)
            k.position.setTargetValue (*k.percent * 0.01f);

        if constexpr (canRest)
        {
            const auto length = buffer.getNumSamples();

            if (isMoving() || buffer.getMagnitude (0, length) > silentInput)
            {
                silentSamples = 0;
            }
            else if (silentSamples > secondsUntilRest * this->sampleRate)
            {
                missed = (missed + length * (int) oversampling->getOversamplingFactor()) % longestCycle;
                return buffer.clear();
            }

            for (; missed > 0; --missed)
                circuit.process (dsp::circuit::Pair (0.0));

            processCircuit (buffer);
            silentSamples = buffer.getMagnitude (0, length) > silentOutput ? 0 : silentSamples + length;
        }
        else
        {
            processCircuit (buffer);
        }
    }

    void processCircuit (juce::AudioBuffer<float>& buffer)
    {
        using dsp::circuit::Pair;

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
            left[i]  = (float) (volts[0] / fullScaleOutput());
            right[i] = (float) (volts[1] / fullScaleOutput());
        }

        oversampling->processSamplesDown (block);
        observe (circuit);
    }

    Circuit circuit;
    std::vector<KnobState> knobs;
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;
    int untilControl = 0, switches = 0, silentSamples = 0, missed = 0;
};

template <typename Circuit>
using CircuitPedal = CircuitStage<Circuit, Pedal>;

template <typename Circuit>
using CircuitAmp = CircuitStage<Circuit, Amp>;
}
