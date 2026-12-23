#pragma once

#include "BlackfaceCircuit.h"

namespace barulheira::dsp
{
/** Fender Twin Reverb, 85 watts, after the factory drawing of the AB763 circuit (docs/amps/vidro.md). */
struct VidroCircuit : BlackfaceCircuit
{
    static constexpr double fullScaleOutput = circuit::fullScaleFor (85.0);
    VidroCircuit() : BlackfaceCircuit (parts()) {}
    static Parts parts();
};

/** Fender Vibroverb, 40 watts, after the factory drawing of the AA763 circuit (docs/amps/maresia.md). */
struct MaresiaCircuit : BlackfaceCircuit
{
    static constexpr double fullScaleOutput = circuit::fullScaleFor (40.0);
    MaresiaCircuit() : BlackfaceCircuit (parts()) {}
    static Parts parts();
};
}
