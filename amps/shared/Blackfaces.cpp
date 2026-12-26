#include "Blackfaces.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
/** Its cathode follows the one of the mix tube, and what it does there itself is part of that one. So here it stands still. */
SpringReverb::Parts reverb()
{
    return fenderReverb (0.003e-6, 1.64e3, 10.0e-3);
}
}

BlackfaceCircuit::Parts FendaDuplaCircuit::parts()
{
    return {
        { { 0.0, 0.1e-6, 0.047e-6, 120.0e-12 }, true, 220.0e3, 3.3e6, reverb() }, 1.25e3, 3.66,
        { 82.0e3, 100.0e3, 470.0, 22.0e3, 1.0e6, 100.0, 820.0, 0.1e-6, 0.1e-6, 220.0e3, 1.5e3 / 2.0, 21.0e-12, -52.0, { -0.35 } },
        &PentodeType::tube6L6GC(), 2.0, 470.0,
        // Hammond 1750W, sold as the replacement for Fender's 125A29A. The capacitance is an estimate.
        { 2000.0, 2.5, 1.31e-3, 22.8, 0.410, 4.0, 2.0e-9 }, 4.0,
        { { { 100.0, 0.0, 35.0e-6 }, { 100.0, 4.0, 20.0e-6 }, { 1.0e3, 0.0, 20.0e-6 }, { 4.7e3, 0.0, 20.0e-6 } } }, 460.0 };
}

BlackfaceCircuit::Parts FendaVibranteCircuit::parts()
{
    return {
        { { 6.8e3, 0.1e-6, 0.033e-6, 120.0e-12 }, true, 220.0e3, 4.7e6, reverb() }, 1.25e3, 3.66,
        { 100.0e3, 100.0e3, 470.0, 27.0e3, 1.0e6, 47.0, 820.0, 0.1e-6, 0.1e-6, 220.0e3, 1.0, 10.5e-12, -55.0, { -0.4 } },
        &PentodeType::tube6L6GC(), 1.0, 470.0,
        // Hammond 1760J, sold as the replacement for Fender's 125A7A. The capacitance is an estimate.
        { 4000.0, 19.5, 35.93e-3, 185.0, 0.502, 8.0, 1.0e-9 }, 8.0,
        { { { 250.0, 0.0, 40.0e-6 }, { 100.0, 4.0, 20.0e-6 }, { 1.0e3, 0.0, 20.0e-6 }, { 4.7e3, 0.0, 20.0e-6 } } }, 460.0 };
}

BlackfaceCircuit::Parts FendaLuxoCircuit::parts()
{
    // GZ34: 46 volts at one ampere. In front of it Hammond's 290BX, made to replace the one of this amp: twice 351 volts without
    // a load, 56 ohms for each half and 28 more from the primary.
    static const Rectifier gz34 (351.0, 84.0, 46.0);

    return {
        // The bright capacitor is always there: this amp has no Bright switch.
        { { 6.8e3, 0.1e-6, 0.047e-6, 47.0e-12 }, true, 220.0e3, 3.3e6, reverb() }, 1.30e3, 2.64,
        { 82.0e3, 100.0e3, 470.0, 22.0e3, 1.0e6, 47.0, 820.0, 0.1e-6, 0.1e-6, 220.0e3, 1.5e3, 13.0e-12, -35.0, { -0.4 } },
        &PentodeType::tube6V6GT(), 1.0, 470.0,
        // Hammond 1750H, sold as the replacement for Fender's 125A1A. The capacitance is an estimate.
        { 6600.0, 21.4, 13.54e-3, 428.0, 0.410, 8.0, 0.5e-9 }, 8.0,
        { { { 1.0, 0.0, 32.0e-6 }, { 100.0, 4.0, 16.0e-6 }, { 10.0e3, 0.0, 16.0e-6 }, { 10.0e3, 0.0, 16.0e-6 } } }, 0.0,
        &gz34, FenderChannel::Parts { 6.8e3, 0.1e-6, 0.047e-6, 0.0 } };
}
}
