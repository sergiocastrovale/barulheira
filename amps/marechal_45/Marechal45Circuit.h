#pragma once

#include "FourInputCircuit.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall JTM45, after Marshall's own drawing of the types 1961, 1962 and 1987T
    (docs/amps/marechal_45.md). */
class Marechal45Circuit final : public FourInputCircuit
{
public:
    static constexpr double fullScaleOutput = circuit::fullScaleFor (35.0);

    Marechal45Circuit();
};
}
