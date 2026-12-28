#include "Marechal1987Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

/** The drawing has no part numbers. */
Marechal1987Circuit::Marechal1987Circuit()
    : FourInputCircuit ({ .jacks = 68.0e3, .bothLoud = false,
                          .channel1 = { 2.7e3, 680.0e-9, 2.2e-9 },
                          .channel2 = { 820.0, 320.0e-6, 22.0e-9 },
                          .aroundLoudness1 = 5.0e-9,
                          .aroundMixer1 = 500.0e-12,
                          .cathode2Farads = 0.0,
                          .toneFarads = 500.0e-12, .slope = 33.0e3, .middle = 25.0e3,

                          // There are no stoppers in front of the power tubes, and 100 ohms make no difference. One 6550 a side puts 15 pF at
                          // each grid, and 0.85 pF from there to the anode.
                          .inverter = { 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 4.7e3, 47.0e3, 0.1e-6, 22.0e-9, 150.0e3, 100.0, 47.0e-12 + 8.0e-12, -50.0, {}, 1.0e6 },
                          .fromSpeaker = { { -0.15 }, 0.2 },
                          .presence = 5.0e3, .presenceFarads = 0.68e-6, .presenceKind = Presence::inSeries,
                          .power = PentodeType::tube6550(), .tubesPerSide = 1.0, .screen = 1.0e3,

                          // The drawing only names it. These are measurements of a Hammond 1750N, sold as its replacement. An owner measured
                          // 89.1 ohms in a real one of 1972, close to the 84.9 here. The capacitance is an estimate.
                          .transformer = { 3200.0, 18.3, 13.41e-3, 84.9, 0.770, 16.0, 1.5e-9 },
                          .feedbackWinding = 4.0,

                          .supply = { { { 250.0, 0.0, 100.0e-6 },                       // mains transformer, and 50 + 50 uF
                                        { 115.0, 5.0, 50.0e-6 },                        // choke
                                        { 20.0e3, 0.0, 50.0e-6 },
                                        { 10.0e3, 0.0, 50.0e-6 },
                                        { 10.0e3, 0.0, 50.0e-6 } } },
                          .idleVolts = 440.0 })
{
}
}
