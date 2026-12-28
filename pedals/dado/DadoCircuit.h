#pragma once

#include "DemaisCircuit.h"

namespace barulheira
{
/** The circuit of a DOD Overdrive Preamp 250 in grey, of 1979.

    DOD took the circuit of the Distortion+ and changed a few parts: silicon diodes, which clip later and make it louder,
    a larger volume pot, a larger capacitor in front of the diodes. tests/spice/dado.py holds the same for ngspice.
*/
class DadoCircuit : public DemaisCircuit
{
public:
    DadoCircuit() : DemaisCircuit (Parts { .bias = 470.0e3, .coupling = 4.7e-6, .volume = 100.0e3, .diode = dsp::circuit::DiodePair::silicon }) {}
};
}
