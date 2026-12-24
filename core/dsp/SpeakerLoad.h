#pragma once

namespace barulheira::dsp::circuit
{
/** A speaker cabinet as the amp feels it. The cone pushes back at its resonance, and the coil is an inductor. */
struct SpeakerLoad
{
    double nominal;                         // ohms, chooses the winding of the output transformer
    double coil;                            // resistance of the wire
    double inductance;                      // of the coil, henries
    double lossyInductance, lossOhms;       // the share of it that eddy currents in the magnet short out
    double resonance, peakOhms, quality;    // of the cone in its box: Hz, on top of the coil, and without the amp's damping
};
}
