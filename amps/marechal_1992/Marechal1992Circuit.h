#pragma once

#include "FourInputCircuit.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall 1992 Super Bass, after the drawing 70-13-11 of Marshall's American distributor
    (docs/amps/marechal_1992.md). */
class Marechal1992Circuit final : public FourInputCircuit
{
public:
    Marechal1992Circuit();
};
}
