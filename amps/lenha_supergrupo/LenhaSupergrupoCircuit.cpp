#include "LenhaSupergrupoCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
/** One winding of 435 volts and a bridge. The ohms make the 590 volts that were measured. */
const Rectifier& diodes()
{
    static const Rectifier bridge (435.0, 29.0, 2.5);
    return bridge;
}
}

/** Part names are those of the drawing. */
LenhaSupergrupoCircuit::LenhaSupergrupoCircuit()
    : FourInputCircuit ({ .jacks = 56.0e3, .bothLoud = true,                            // R4, R5, R9, R10
                          .channel1 = { 1.5e3, 25.0e-6, 22.0e-9 },                      // R8, C7, C10
                          .channel2 = { 1.5e3, 25.0e-6, 22.0e-9 },                      // R13, C8, C11
                          .aroundLoudness1 = 0.0,
                          .aroundMixer1 = 250.0e-12,                                    // C12
                          .cathode2Farads = 0.0,
                          .toneFarads = 250.0e-12, .slope = 56.0e3, .middle = 22.0e3,   // C13, R20

                          // Two power tubes a side put 30.4 pF at each stopper, and 2.2 pF from there to the anodes.
                          .inverter = { 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 1.0e9, 100.0e3, 0.1e-6, 100.0e-9, 220.0e3, 10.0e3 / 2.0, 47.0e-12 + 17.0e-12, -53.0, {}, 1.0e6 },
                          .fromSpeaker = { { -1.05 }, -0.1 },
                          .presence = 3.3e3, .presenceFarads = 0.1e-6, .presenceKind = Presence::toGround,
                          .power = PentodeType::el34(), .tubesPerSide = 2.0, .screen = 470.0,

                          // By Partridge, and nothing else is known. The ohms are what the data sheet of the tubes wants at 590 volts,
                          // and the rest is another transformer of Partridge scaled to them, that of Altivo103Circuit.
                          .transformer = { 3000.0, 66.3, 8.52e-3, 48.0, 0.256, 16.0, 1.0e-9 },
                          .feedbackWinding = 16.0,

                          .supply = { { { 0.0, 0.0, 33.0e-6 },                          // C1 to C4
                                        { 300.0, 20.0, 16.5e-6 },                       // the choke, C24 and C25
                                        { 2.5e3, 0.0, 16.5e-6 },                        // R39, C22 and C23
                                        { 22.0e3, 0.0, 15.0e-6 },                       // R38, and one that the drawing lacks
                                        { 10.0e3, 0.0, 15.0e-6 } } },                   // R14, C9
                          .idleVolts = 0.0, .rectifier = &diodes() })
{
}
}
