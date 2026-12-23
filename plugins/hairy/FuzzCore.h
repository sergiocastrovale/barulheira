#pragma once

#include "dsp/Circuit.h"

namespace barulheira
{
/** The complete four-transistor fuzz, solved part by part.

    Values follow the "Tall Font Green Russian" schematic traced by Kit Rae (bigmuffpage.com),
    which Electro-Harmonix names as the circuit inside the Sovtek Deluxe. Part numbers in the
    comments are his. tests/spice/hairy.py describes the same circuit for SPICE.
*/
class FuzzCore
{
public:
    FuzzCore()
    {
        using N = Network;
        constexpr auto in = N::left, out = N::right, n1 = N::firstInner, n2 = n1 + 1, n3 = n1 + 2;

        input.resistor (in, n1, 39.0e3);                            // R2
        input.capacitor (n1, out, 100.0e-9);                        // C1

        sustain.capacitor (in, n1, 100.0e-9);                       // C4
        sustainTop    = sustain.resistor (n1, n2, 50.0e3);          // R24
        sustainBottom = sustain.resistor (n2, N::ground, 51.0e3);   // R24 + R23
        sustain.capacitor (n2, n3, 100.0e-9);                       // C5
        sustain.resistor (n3, out, 10.0e3);                         // R19

        coupling.capacitor (in, n1, 100.0e-9);                      // C13
        coupling.resistor (n1, out, 10.0e3);                        // R12

        tone.capacitor (in, n1, 3.9e-9);                            // C9
        tone.resistor (n1, N::ground, 22.0e3);                      // R5
        tone.resistor (in, n3, 20.0e3);                             // R8
        tone.capacitor (n3, N::ground, 10.0e-9);                    // C8
        toneTop    = tone.resistor (n1, n2, 50.0e3);                // R25
        toneBottom = tone.resistor (n2, n3, 50.0e3);                // R25
        tone.capacitor (n2, out, 100.0e-9);                         // C3

        output.capacitor (in, n1, 100.0e-9);                        // C2
        output.resistor (n1, N::ground, potOhms);                   // R26, the volume pot as a load
    }

    /** All controls 0..1. trebleCut: 1 = stock, 0 = the three filters opened (Wicker). */
    void setControls (double sustainKnob, double toneKnob, double trebleCut)
    {
        sustain.setOhms (sustainTop, potOhms * (1.0 - sustainKnob));
        sustain.setOhms (sustainBottom, potOhms * sustainKnob + 1.0e3);
        tone.setOhms (toneTop, potOhms * (1.0 - toneKnob));
        tone.setOhms (toneBottom, potOhms * toneKnob);
        sustain.update();
        tone.update();

        if (! juce::exactlyEqual (trebleCut, lastTrebleCut))
        {
            lastTrebleCut = trebleCut;
            booster.setTrebleCut (trebleCut);
            clipper1.setTrebleCut (trebleCut);
            clipper2.setTrebleCut (trebleCut);

            // The stock filters keep every edge slow enough for coarse steps. Without them, edges
            // are up to 50 times faster and would alias.
            chain.fastVolts = trebleCut < 1.0 ? 0.15 : 1.0e9;
        }
    }

    static constexpr int groupSize = dsp::circuit::groupSize;

    /** The rate should be about 700 kHz. Most of the time only every fourth sample is computed. */
    void prepare (double sampleRate)            { chain.prepare (sampleRate); }

    /** Processes groupSize samples in place, volts in and volts out. */
    void process (double* samples)              { chain.processGroup (samples); }

    dsp::circuit::Chain<4>& solver()            { return chain; }

    /** Takes over voltages and control settings from another instance. */
    void copyStateFrom (const FuzzCore& other)
    {
        input = other.input;       sustain = other.sustain;   coupling = other.coupling;
        tone = other.tone;         output = other.output;
        booster = other.booster;   clipper1 = other.clipper1; clipper2 = other.clipper2; recovery = other.recovery;
        lastTrebleCut = other.lastTrebleCut;
        chain.outputVolts = other.chain.outputVolts;
        chain.insideEdge = other.chain.insideEdge;
        chain.fastVolts = other.chain.fastVolts;
    }

private:
    using Network = dsp::circuit::Network;
    using Stage = dsp::circuit::TransistorStage;
    static constexpr double potOhms = 100.0e3;

    Network input, sustain, coupling, tone, output;
    int sustainTop = 0, sustainBottom = 0, toneTop = 0, toneBottom = 0;

    //                 to ground, to supply, feedback, collector, emitter, treble cut, clipper
    Stage booster  { { 100.0e3,   0.0,       470.0e3,  12.0e3,    390.0,   500.0e-12,  0.0 } };        // Q4
    Stage clipper1 { { 100.0e3,   0.0,       470.0e3,  12.0e3,    390.0,   500.0e-12,  47.0e-9 } };    // Q3
    Stage clipper2 { { 100.0e3,   0.0,       470.0e3,  12.0e3,    390.0,   500.0e-12,  47.0e-9 } };    // Q2
    Stage recovery { { 100.0e3,   470.0e3,   0.0,      10.0e3,    2.7e3,   0.0,        0.0 } };        // Q1

    dsp::circuit::Chain<4> chain { { &input, &sustain, &coupling, &tone, &output },
                                   { &booster, &clipper1, &clipper2, &recovery } };

    double lastTrebleCut = 1.0;

    JUCE_DECLARE_NON_COPYABLE (FuzzCore)
};
}
