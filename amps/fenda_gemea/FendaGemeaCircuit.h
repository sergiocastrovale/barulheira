#pragma once

#include "FourInputCircuit.h"

namespace barulheira::dsp
{
/** The circuit of a Fender Twin-Amp 5F8-A with four 5881, after Fender's drawing (docs/amps/fenda_gemea.md).

    It is Fenda Baixista with twice the power tubes. Channel 1 is the bright one. */
class FendaGemeaCircuit final : public FourInputCircuit
{
public:
    static constexpr double fullScaleOutput = circuit::fullScaleFor (80.0);

    FendaGemeaCircuit();
};
}
