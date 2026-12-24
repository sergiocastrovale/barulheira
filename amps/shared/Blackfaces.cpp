#include "Blackfaces.h"

namespace barulheira::dsp
{
using namespace circuit;

BlackfaceCircuit::Parts FendaDuplaCircuit::parts()
{
    return {
        { 0.0, 0.1e-6, 0.047e-6, 1.64e3, 12.5e-6, 220.0e3, 3.3e6, fenderReverb (0.003e-6, 1.64e3, 12.5e-6) },
        { 82.0e3, 100.0e3, 470.0, 22.0e3, 1.0e6, 100.0, 820.0, 0.1e-6, 0.1e-6, 220.0e3, 1.5e3 / 2.0, 21.0e-12, -52.0, { -0.35 } },
        2.0, 470.0,
        // Hammond 1750W, sold as the replacement for Fender's 125A29A. The capacitance is an estimate.
        { 2000.0, 2.5, 1.31e-3, 22.8, 0.410, 4.0, 2.0e-9 }, 4.0,
        { { { 100.0, 0.0, 35.0e-6 }, { 100.0, 4.0, 20.0e-6 }, { 1.0e3, 0.0, 20.0e-6 }, { 4.7e3, 0.0, 20.0e-6 } } }, 460.0 };
}

BlackfaceCircuit::Parts FendaVibranteCircuit::parts()
{
    return {
        { 6.8e3, 0.1e-6, 0.033e-6, 1.64e3, 12.5e-6, 220.0e3, 4.7e6, fenderReverb (0.003e-6, 1.64e3, 12.5e-6) },
        { 100.0e3, 100.0e3, 470.0, 27.0e3, 1.0e6, 47.0, 820.0, 0.1e-6, 0.1e-6, 220.0e3, 1.0, 10.5e-12, -55.0, { -0.4 } },
        1.0, 470.0,
        // Hammond 1760J, sold as the replacement for Fender's 125A7A. The capacitance is an estimate.
        { 4000.0, 19.5, 35.93e-3, 185.0, 0.502, 8.0, 1.0e-9 }, 8.0,
        { { { 250.0, 0.0, 40.0e-6 }, { 100.0, 4.0, 20.0e-6 }, { 1.0e3, 0.0, 20.0e-6 }, { 4.7e3, 0.0, 20.0e-6 } } }, 460.0 };
}
}
