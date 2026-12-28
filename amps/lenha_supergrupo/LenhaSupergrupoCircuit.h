#pragma once

#include "FourInputCircuit.h"

namespace barulheira::dsp
{
/** The circuit of a Laney Supergroup 100 of 1969, after a drawing made from a real one and its corrections
    (docs/amps/lenha_supergrupo.md). Channel 1 is Treble with Gain Two, channel 2 is Bass with Gain One. */
class LenhaSupergrupoCircuit final : public FourInputCircuit
{
public:
    LenhaSupergrupoCircuit();
};
}
