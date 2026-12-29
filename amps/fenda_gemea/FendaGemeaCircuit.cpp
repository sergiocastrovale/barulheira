#include "FendaGemeaCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
/** GZ34, as in the drawing, which has 397 volts behind it. The ohms are an estimate, and the voltage of the windings follows from both. */
const Rectifier& gz34()
{
    static const Rectifier tube (333.0, 75.0, 46.0);
    return tube;
}
}

/** The drawing has no part numbers. */
FendaGemeaCircuit::FendaGemeaCircuit()
    : FourInputCircuit ({ .firstTubes = TriodeType::tube12AY7(),
                          .jacks = 68.0e3, .bothLoud = false,
                          .channel1 = { 820.0, 250.0e-6, 20.0e-9 },
                          .channel2 = { 0.0, 0.0, 20.0e-9 },
                          .sharedCathode = true,
                          .aroundLoudness1 = 100.0e-12,
                          .aroundMixer1 = 0.0, .mixer = 270.0e3,
                          .cathode2Farads = 0.0,
                          .toneFarads = 250.0e-12, .slope = 56.0e3, .middle = 25.0e3, .behindTone = 20.0e-9,

                          // Of the two tubes a side, one has 1.5k at its grid and one has nothing, so the pair behaves as if there were
                          // none. Each 5881 puts 11 pF there, half of that from side to side.
                          .inverter = { 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 1.0e9, 56.0e3, 0.1e-6, 0.1e-6, 220.0e3, 100.0, 47.0e-12 + 12.0e-12, -41.0, {}, 1.0e6 },
                          .fromSpeaker = { { -0.17 }, 0.3 },
                          .presence = 5.0e3, .presenceFarads = 0.1e-6, .presenceKind = Presence::toGround,
                          .power = PentodeType::tube5881(), .tubesPerSide = 2.0, .screen = 470.0,

                          // Measurements of a Hammond 1750W with 2k and 4 ohms. The capacitance is an estimate.
                          .transformer = { 2000.0, 2.5, 1.31e-3, 22.8, 0.410, 4.0, 1.5e-9 },
                          .feedbackWinding = 4.0,

                          .supply = { { { 0.0, 0.0, 40.0e-6 },                          // GZ34, and two of 20 uF side by side
                                        { 100.0, 3.5, 20.0e-6 },                        // choke
                                        { 4.7e3, 0.0, 20.0e-6 },
                                        { 10.0e3, 0.0, 4.0e-6 },                        // V1 and V2 share one capacitor of 8 uF
                                        { 10.0, 0.0, 4.0e-6 } } },
                          .idleVolts = 397.0,
                          .rectifier = &gz34() })
{
}
}
