#include "Marechal1992Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

/** The drawing has no part numbers. */
Marechal1992Circuit::Marechal1992Circuit()
    : FourInputCircuit ({ .jacks = 68.0e3, .bothLoud = false,
                          .channel1 = { 820.0, 320.0e-6, 22.0e-9 },
                          .channel2 = { 0.0, 0.0, 22.0e-9 },
                          .sharedCathode = true,
                          .aroundLoudness1 = 0.0,
                          .aroundMixer1 = 500.0e-12,
                          .cathode2Farads = 0.0,
                          .toneFarads = 250.0e-12, .slope = 56.0e3, .middle = 25.0e3,

                          // Two power tubes a side put 30.4 pF at each stopper, and 2.2 pF from there to the anodes.
                          .inverter = { 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 1.0e9, 47.0e3, 0.1e-6, 0.1e-6, 220.0e3, 5.6e3 / 2.0, 47.0e-12 + 17.0e-12, -41.0, {}, 1.0e6 },
                          .fromSpeaker = { { -0.3 }, 0.2 },
                          .presence = 5.0e3, .presenceFarads = 0.1e-6, .presenceKind = Presence::toGround,
                          .power = PentodeType::el34(), .tubesPerSide = 2.0, .screen = 1.0e3,

                          // As in Marechal 1959, a sister with the same transformers: measurements of a Hammond 1750U, sold as a replacement.
                          .transformer = { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 },
                          .feedbackWinding = 8.0,

                          .supply = { { { 110.0, 0.0, 50.0e-6 },                        // mains transformer, and 100 + 100 uF in a row
                                        { 115.0, 5.0, 50.0e-6 },                        // choke, the same capacitors again
                                        { 20.0e3, 0.0, 100.0e-6 },
                                        { 10.0e3, 0.0, 50.0e-6 },
                                        { 10.0e3, 0.0, 50.0e-6 } } },
                          .idleVolts = 480.0 })
{
}
}
