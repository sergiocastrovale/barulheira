#pragma once

#include "FourInputCircuit.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall 1959 Super Lead, after Marshall's drawing of the 1959SLP reissue (docs/amps/marechal_1959.md). */
class Marechal1959Circuit final : public FourInputCircuit
{
public:
    Marechal1959Circuit();
};
}
