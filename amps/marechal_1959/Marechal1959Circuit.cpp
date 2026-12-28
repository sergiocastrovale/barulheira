#include "Marechal1959Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

/** Part names are those of the drawing. */
Marechal1959Circuit::Marechal1959Circuit()
    : FourInputCircuit ({ .jacks = 68.0e3, .bothLoud = false,                           // R3 to R6
                          .channel1 = { 820.0, 680.0e-9, 3.3e-9 },                      // R1, C1, C4
                          .channel2 = { 820.0, 330.0e-6, 22.0e-9 },                     // R2, C2, C3
                          .aroundLoudness1 = 4.7e-9,                                    // C5
                          .aroundMixer1 = 470.0e-12,                                    // C6
                          .cathode2Farads = 680.0e-9,                                   // C7
                          .toneFarads = 470.0e-12, .slope = 33.0e3, .middle = 25.0e3,   // C8, R13

                          // The tail ends in the presence pot of 5k. Two power tubes a side put 30.4 pF at each stopper, and 2.2 pF from there to the anodes.
                          .inverter = { 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 1.0e9, 47.0e3, 0.1e-6, 22.0e-9, 220.0e3, 1.5e3 / 2.0, 47.0e-12 + 17.0e-12, -41.0, {}, 1.0e6 },
                          .fromSpeaker = { { -0.35 }, 0.2 },
                          .presence = 5.0e3, .presenceFarads = 0.1e-6, .presenceKind = Presence::aroundPot,           // C12
                          .power = PentodeType::el34(), .tubesPerSide = 2.0, .screen = 1.0e3,

                          // No drawing gives data for the original transformer. These are measurements of a Hammond 1750U, sold as its
                          // replacement. The capacitance is an estimate.
                          .transformer = { 1700.0, 8.85, 7.97e-3, 31.9, 0.320, 16.0, 2.0e-9 },
                          .feedbackWinding = 8.0,

                          .supply = { { { 110.0, 0.0, 50.0e-6 },                        // mains transformer, and two pairs of 50 + 50 uF in a row
                                        { 115.0, 5.0, 50.0e-6 },                        // choke, the same capacitors again
                                        { 20.0e3, 0.0, 100.0e-6 },                      // R26 and R27
                                        { 10.0e3, 0.0, 50.0e-6 },                       // R15
                                        { 10.0e3, 0.0, 50.0e-6 } } },                   // R14
                          .idleVolts = 480.0 })
{
}
}
