#pragma once

#include "FourInputCircuit.h"

namespace barulheira::dsp
{
/** The circuit of a Marshall 1987 Lead Mark II with two 6550, after the drawing 70-23-11 of its American distributor
    (docs/amps/marechal_1987.md). */
class Marechal1987Circuit final : public FourInputCircuit
{
public:
    Marechal1987Circuit();
};
}
