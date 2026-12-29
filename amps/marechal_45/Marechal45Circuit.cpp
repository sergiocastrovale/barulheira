#include "Marechal45Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
/** Two windings of 360 volts and a GZ34, as in the drawing, which also gives the 450 volts behind them. The ohms are those of Fenda Dupla. */
const Rectifier& gz34()
{
    static const Rectifier tube (360.0, 84.0, 46.0);
    return tube;
}
}

/** The drawing has no part numbers. */
Marechal45Circuit::Marechal45Circuit()
    : FourInputCircuit ({ .jacks = 68.0e3, .bothLoud = false,
                          .channel1 = { 820.0, 250.0e-6, 20.0e-9 },
                          .channel2 = { 0.0, 0.0, 20.0e-9 },
                          .sharedCathode = true,
                          .aroundLoudness1 = 100.0e-12,
                          .aroundMixer1 = 500.0e-12, .mixer = 270.0e3,
                          .cathode2Farads = 0.0,
                          .toneFarads = 270.0e-12, .slope = 56.0e3, .middle = 25.0e3,

                          // There are no stoppers in front of the power tubes, and 100 ohms make no difference. One KT66 a side puts 14.5 pF at
                          // each grid, and 1.1 pF from there to the anode.
                          .inverter = { 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 1.0e9, 27.0e3, 0.1e-6, 0.1e-6, 220.0e3, 100.0, 47.0e-12 + 8.0e-12, -47.0, {}, 1.0e6 },
                          .fromSpeaker = { { -0.2 }, 0.2 },
                          .presence = 5.0e3, .presenceFarads = 0.1e-6, .presenceKind = Presence::toGround,
                          .power = PentodeType::kt66(), .tubesPerSide = 1.0, .screen = 470.0, .sharedScreen = 1.0e3,

                          // Measurements of a Hammond 1750Q, sold as its replacement. The capacitance is an estimate.
                          .transformer = { 7371.0, 38.0, 19.87e-3, 84.9, 0.580, 16.0, 1.0e-9 },
                          .feedbackWinding = 16.0,

                          .supply = { { { 0.0, 0.0, 32.0e-6 },                          // GZ34
                                        { 690.0, 20.0, 32.0e-6 },                       // choke
                                        { 8.2e3, 0.0, 16.0e-6 },
                                        { 10.0e3, 0.0, 8.0e-6 },                        // V1 and V2 share one capacitor of 16 uF
                                        { 10.0, 0.0, 8.0e-6 } } },
                          .idleVolts = 450.0,
                          .rectifier = &gz34() })
{
}
}
