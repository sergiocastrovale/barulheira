#pragma once

#include "BlackfaceCircuit.h"

namespace barulheira::dsp
{
/** Fender Twin Reverb, 85 watts, after the factory drawing of the AB763 circuit (docs/amps/fenda_dupla.md). */
struct FendaDuplaCircuit : BlackfaceCircuit
{
    static constexpr double fullScaleOutput = circuit::fullScaleFor (85.0);
    FendaDuplaCircuit() : BlackfaceCircuit (parts()) {}
    static Parts parts();
};

/** Fender Vibroverb, 40 watts, after the factory drawing of the AA763 circuit (docs/amps/fenda_vibrante.md). */
struct FendaVibranteCircuit : BlackfaceCircuit
{
    static constexpr double fullScaleOutput = circuit::fullScaleFor (40.0);
    FendaVibranteCircuit() : BlackfaceCircuit (parts()) {}
    static Parts parts();
};

/** Fender Deluxe Reverb, 22 watts, both channels, after the factory drawing of the AB763 circuit (docs/amps/fenda_luxo.md). */
struct FendaLuxoCircuit : BlackfaceCircuit
{
    static constexpr double fullScaleOutput = circuit::fullScaleFor (22.0);
    FendaLuxoCircuit() : BlackfaceCircuit (parts()) {}
    static Parts parts();
};
}
