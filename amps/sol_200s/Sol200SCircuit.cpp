#include "Sol200SCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double pentodeGrid = 7.0e-12;                             // to its cathode and screen
constexpr double feedbackWinding = 16.0;                            // ohms
constexpr double taps = 0.4;                                        // GEC's own share for the KT88
constexpr double bias = -59.0;                                      // volts, for 70 mA in each tube, see the docs
constexpr double screenOhms = 1.5e6, screenFarads = 0.1e-6;

/** What the cathode of the pentode does at once. The feedback makes it follow further, but only later. */
constexpr NextGrid v2 { 0.45, 0.0 };
constexpr StrongFeedback fromSpeaker { { 0.23 }, 0.0 };

/** Dynaco A-431: its 4300 ohms, its colours and its 6 Hz to 60 kHz within 1 dB are in Dynaco's list, and give the inductances.
    The resistances of the wire and the capacitance are estimates. */
constexpr OutputTransformer transformer { 4300.0, 112.0, 11.6e-3, 90.0, 0.35, 16.0, 0.5e-9 };
constexpr double ratio = 8.1968;                                    // volts at one half of its primary for each at the winding for 16 ohms

/** One Jensen C15N in a closed box. */
constexpr SpeakerLoad builtWith { 8.0, 6.17, 0.406e-3, 0.943e-3, 6.9, 110.0, 16.2, 5.04 };

/** GZ34: 46 volts at one ampere. In front of it Dynaco's P-782, 410 volts for each half, a little more for the 480 volts of the drawing. */
const Rectifier& gz34()
{
    static const Rectifier tube (419.0, 80.0, 46.0);
    return tube;
}

/** The grid of the pentode, for the section before it. */
const TriodeType& pentodeGridType()
{
    static const TriodeType type { { 1.0e-3, 1.0, 1.5, -4.0, 12.0 }, { 6.177e-4, 9.901, 1.314, -4.0, 12.0 }, 100.0, 0.0 };
    return type;
}
}

Sol200SCircuit::Sol200SCircuit()
    : preamp (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v2.device (pentodeGridType())),
      driver (SignalPentode (PentodeType::tube6AN8()), Triode (TriodeType::tube6AN8()), PentodeGrids { &PentodeType::kt88(), 1.0 }, PentodeGrids { &PentodeType::kt88(), 1.0 }),
      output (PentodeType::kt88(), 1.0),
      supply ({ { { 1.0, 0.0, 30.0e-6 }, { 130.0, 1.5, 20.0e-6 }, { 15.0e3, 0.0, 20.0e-6 }, { 33.0e3, 0.0, 20.0e-6 } } }, gz34())
{
    draw();
}

void Sol200SCircuit::draw()
{
    {
        auto& n = preamp.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), unused = n.input();
        juce::ignoreUnused (unused);
        const auto gridA = n.node(), cathodeA = n.node(), plateA = n.node(), gridB = n.node(), cathodeB = n.node(), plateB = n.node();
        n.resistor (in, gridA, 68.0e3);
        n.resistor (gridA, n.ground, 1.0e6);
        n.capacitor (gridA, plateA, gridToPlate);
        n.resistor (cathodeA, n.ground, 1.5e3);
        n.capacitor (cathodeA, n.ground, 250.0e-6);
        n.resistor (high, plateA, 100.0e3);

        // The small capacitor goes straight to the wiper. The larger one, behind Low Boost, goes through the knob.
        const auto behind = n.node(), top = n.node();
        n.capacitor (plateA, gridB, 0.002e-6);
        n.capacitor (plateA, behind, 0.0075e-6);
        lowSwitch = n.resistor (behind, top, 10.0e6);
        volumeTop = n.resistor (top, gridB, 250.0e3);
        volumeBottom = n.resistor (gridB, n.ground, 250.0e3);

        n.capacitor (gridB, plateB, gridToPlate);
        n.resistor (cathodeB, n.ground, 1.5e3);
        n.resistor (high, plateB, 100.0e3);

        const auto trebleHigh = n.node(), nextGrid = n.node(), trebleLow = n.node(), slope = n.node(), wiper = n.node(), bassLow = n.node(), shelf = n.node(), foot = n.node();
        n.capacitor (plateB, trebleHigh, 470.0e-12);
        trebleTop = n.resistor (trebleHigh, nextGrid, 125.0e3);
        trebleBottom = n.resistor (nextGrid, trebleLow, 125.0e3);
        n.resistor (plateB, slope, 56.0e3);
        n.capacitor (slope, wiper, 0.022e-6);
        bassTop = n.resistor (trebleLow, wiper, 500.0e3);
        bassBottom = n.resistor (wiper, bassLow, 500.0e3);
        n.resistor (bassLow, n.ground, 22.0e3);
        n.resistor (trebleLow, shelf, 47.0e3);
        n.capacitor (shelf, n.ground, 0.0075e-6);
        n.capacitor (slope, foot, 0.022e-6);
        highSwitch = n.resistor (foot, n.ground, 22.0e3);
        n.resistor (nextGrid, n.ground, 1.0e6);
        n.capacitor (nextGrid, nextCathode, pentodeGrid * (1.0 - v2.follow));

        n.port (gridA, cathodeA);
        n.port (plateA, cathodeA);
        n.port (gridB, cathodeB);
        n.port (plateB, cathodeB);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = driver.net;
        const auto grid = n.input(), high = n.input(), late = n.input(), winding = n.input(), tap = n.input(), feed = n.input(), leaks = n.supply (bias);
        const auto cathodeA = n.node(), foot = n.node(), plateA = n.node(), cathodeB = n.node(), plateB = n.node();
        n.resistor (cathodeA, foot, 680.0);
        n.resistor (foot, n.ground, 47.0);
        n.resistor (feed, cathodeA, screenOhms);                    // what the screen takes besides comes back through its capacitor
        n.resistor (high, plateA, 270.0e3);
        n.capacitor (high, plateA, 12.0e-12);
        n.resistor (winding, foot, 1.0e3);
        n.capacitor (winding, foot, 750.0e-12);
        n.capacitor (tap, foot, 390.0e-12);

        n.capacitor (plateA, plateB, 1.5e-12);
        n.capacitor (plateA, cathodeB, 2.0e-12);
        n.resistor (late, plateB, 47.0e3);
        n.resistor (cathodeB, n.ground, 47.0e3);

        const auto upperSide = n.node(), lowerSide = n.node(), upperGrid = n.node(), lowerGrid = n.node();
        n.capacitor (plateB, upperSide, 0.25e-6);
        n.capacitor (cathodeB, lowerSide, 0.25e-6);
        n.resistor (upperSide, leaks, 100.0e3);
        n.resistor (lowerSide, leaks, 100.0e3);
        n.resistor (upperSide, upperGrid, 1.0e3);
        n.resistor (lowerSide, lowerGrid, 1.0e3);
        n.capacitor (upperGrid, lowerGrid, 23.0e-12);               // 9.3 pF at each grid, 6.7 to the screen, which moves with the tap, and 1.2 to the anode

        fromSpeaker.draw (n, winding, upperGrid, lowerGrid);
        Feedback { fromSpeaker.gain * ratio * taps }.draw (n, tap, upperGrid, lowerGrid);

        n.port (grid, cathodeA);
        n.port (plateA, cathodeA);
        n.port (plateA, cathodeB);
        n.port (plateB, cathodeB);
        n.port (upperGrid, n.ground);
        n.port (lowerGrid, n.ground);
        n.output (upperGrid);
        n.output (lowerGrid);
        n.output (cathodeA);
        n.output (plateA);
    }

    output.draw (transformer, builtWith, 1.0);
    output.setTap (taps);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void Sol200SCircuit::change (const Controls& c)
{
    const auto pot = [this] (int above, int below, double ohms, double share)
    {
        preamp.setOhms (above, ohms * (1.0 - share));
        preamp.setOhms (below, ohms * share);
    };

    pot (volumeTop, volumeBottom, 500.0e3, audioTaper (c.volume));
    pot (bassTop, bassBottom, 1.0e6, c.bass);
    pot (trebleTop, trebleBottom, 250.0e3, c.treble);
    preamp.setOhms (lowSwitch, c.lowBoost ? 1.0 : 10.0e6);
    preamp.setOhms (highSwitch, c.highBoost ? 1.0 : 22.0e3);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Sol200SCircuit::setControls (const Controls& c)
{
    change (c);
    preamp.refresh();
    output.section.refresh();
}

Supply<4>::Volts Sol200SCircuit::getDraws() const
{
    return { Pair (0.0), output.anodeCurrent() + output.screenCurrent(), driver.portCurrent (3),
             preamp.portCurrent (1) + preamp.portCurrent (3) + driver.portCurrent (1) + (supply.volts[early] - now.screen - now.pentodeCathode) * Pair (1.0 / screenOhms) };
}

void Sol200SCircuit::setTolerance (double signal, double power)
{
    preamp.tolerance = 0.25 * signal;                               // its signals are the smallest
    driver.tolerance = signal;
    output.section.tolerance = power;
}

void Sol200SCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    screenStep = 1.0 / (rate * screenFarads);
    change (c);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto grid = zero;
    now = {};
    now.pentodeCathode = Pair (0.76);
    now.pentodePlate = Pair (72.0);
    now.screen = Pair (33.0);
    Supply<4>::Volts draws { zero, Pair (0.14), Pair (1.8e-3), Pair (3.4e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 60; ++round)
    {
        const auto& v = supply.volts;
        grid = preamp.prepare (rate, { zero, v[early], v2.cathode (grid, now.pentodeCathode), zero })[0];
        setScreen();
        const auto after = driver.prepare (rate, { grid, v[early], v[inverter], zero, v[anodes], v[early] - now.screen });
        output.prepare (rate, after[upper], after[lower], v[anodes], v[anodes]);
        now.pentodeCathode = after[cathode];
        now.pentodePlate = after[plate];

        // The screen rests where its resistor delivers what it takes. It takes more with more volts, so a part of the way is enough.
        const auto taken = std::get<0> (driver.devices).screenCurrent (grid - now.pentodeCathode, now.pentodePlate - now.pentodeCathode);
        now.screen = now.screen + (v[early] - now.pentodeCathode - taken * Pair (screenOhms) - now.screen) * Pair (0.1);

        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (0.4);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    now.nextCathode = v2.cathode (grid, now.pentodeCathode);
    now.tap = supply.volts[anodes];
    now.feedback = zero;
    resting = now;
    reset (c);
}

void Sol200SCircuit::reset (const Controls& c)
{
    change (c);
    now = resting;
    setScreen();
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
}

Pair Sol200SCircuit::process (Pair in)
{
    const auto& v = supply.volts;
    const auto grid = preamp.process ({ in, v[early], now.nextCathode, Pair (0.0) })[0];
    const auto after = driver.process ({ grid, v[early], v[inverter], now.feedback, now.tap, v[early] - now.screen });
    output.process (after[upper], after[lower], v[anodes], v[anodes]);

    now.pentodeCathode = after[cathode];
    now.pentodePlate = after[plate];
    now.nextCathode = v2.cathode (grid, now.pentodeCathode);

    const auto volts = output.windingVolts (feedbackWinding);
    now.feedback = fromSpeaker.late (now.speaker, volts, after[upper], after[lower]);
    now.tap = v[anodes] + now.feedback * Pair (ratio * taps);

    // The capacitor at the screen makes everything about it slow. Moving it only now and then can be heard: a staircase at 12 kHz.
    const auto taken = std::get<0> (driver.devices).screenCurrent (grid - now.pentodeCathode, now.pentodePlate - now.pentodeCathode);
    now.screen = now.screen + ((v[early] - now.screen - now.pentodeCathode) * Pair (1.0 / screenOhms) - taken) * Pair (screenStep);
    setScreen();
    driver.deviceChanged();

    supply.process (getDraws());
    return output.speakerVolts();
}

Sol200SCircuit::Rest Sol200SCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 2.0;
    return r;
}
}
