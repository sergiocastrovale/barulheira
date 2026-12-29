#include "Marechal100Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

/** The drawing has no part numbers. */
Marechal100Circuit::Marechal100Circuit()
    : FourInputCircuit ({ .jacks = 68.0e3, .bothLoud = false,
                          .channel1 = { 820.0, 250.0e-6, 20.0e-9 },
                          .channel2 = { 0.0, 0.0, 20.0e-9 },
                          .sharedCathode = true,
                          .aroundLoudness1 = 100.0e-12,
                          .aroundMixer1 = 500.0e-12, .mixer = 270.0e3,
                          .cathode2Farads = 0.0,
                          .toneFarads = 270.0e-12, .slope = 56.0e3, .middle = 25.0e3,

                          // Two KT66 a side put 29 pF at each stopper, and 2.2 pF from there to the anodes.
                          .inverter = { 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 1.0e9, 27.0e3, 0.1e-6, 0.1e-6, 220.0e3, 1.5e3 / 2.0, 47.0e-12 + 16.0e-12, -65.0, {}, 1.0e6 },
                          .fromSpeaker = { { -0.3 }, 0.2 },
                          .presence = 5.0e3, .presenceFarads = 0.1e-6, .presenceKind = Presence::toGround,
                          .power = PentodeType::kt66(), .tubesPerSide = 2.0, .screen = 1.0e3,

                          // Nobody publishes measurements of its Drake 1202-84 with 4k. These are two transformers of a Marechal 45 side by
                          // side, which is what the first of these amps had.
                          .transformer = { 3685.5, 19.0, 9.94e-3, 42.4, 0.290, 16.0, 2.0e-9 },
                          .feedbackWinding = 16.0,

                          .supply = { { { 110.0, 0.0, 32.0e-6 },                        // mains transformer, and four capacitors of 32 uF
                                        { 110.0, 3.0, 16.0e-6 },                        // choke, two more in a row
                                        { 8.2e3, 0.0, 32.0e-6 },
                                        { 10.0e3, 0.0, 8.0e-6 },                        // V1 and V2 share one capacitor of 16 uF
                                        { 10.0, 0.0, 8.0e-6 } } },
                          .idleVolts = 560.0 })
{
}
}
