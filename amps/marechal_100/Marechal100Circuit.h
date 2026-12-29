#pragma once

#include "FourInputCircuit.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall JTM45/100 of 1966, after Marshall's own drawing of the 1959T
    (docs/amps/marechal_100.md). */
class Marechal100Circuit final : public FourInputCircuit
{
public:
    Marechal100Circuit();
};
}
