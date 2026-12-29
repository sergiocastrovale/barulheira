#include "FendaReiCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside a 12AX7, the rest is socket and wiring
constexpr NextGrid v4a { 0.0, 50.0 }, v4b { 0.0, 45.0 }, inverterTube { 0.1, 27.0 };

/** The capacitances of the grid of the next tube, which is behind a cut. calm: how much of NextGrid::calmingOhms() it needs, by trying. */
void drawNextGrid (Netlist& n, int nextGrid, int nextPlate, const NextGrid& next, double calm)
{
    const auto behind = n.node();
    n.resistor (nextGrid, behind, calm * next.calmingOhms (gridToPlate, FendaReiCircuit::wantedRate));
    n.capacitor (behind, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
}

/** There is no feedback from the speaker, and no Presence knob. */
constexpr LongTail<4>::Parts ofInverter { 91.0e3, 100.0e3, 820.0, 39.0e3, 1.0e6, 0.0, 0.0, 0.1e-6, 0.047e-6, 220.0e3, 1.5e3, 10.5e-12, -46.0, {} };

/** Hammond 1750KA, sold as the replacement for Fender's 036485: 4150 ohms to 2. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 4150.0, 11.3, 5.16e-3, 94.62, 0.140, 2.0, 1.0e-9 };

/** Three Jensen P10R of 8 ohms side by side make 2.7, at a winding for 2. */
constexpr SpeakerLoad builtWith { 2.0, 2.453, 0.1033e-3, 0.1653e-3, 1.8, 97.1, 22.8, 14.6 };

/** Silicon diodes, here as a tube that loses 2 volts at one ampere. In front of them Hammond's 290SX, sold as the replacement for
    Fender's 026554: 348.7 volts without a load, 4.72 ohms, and 10.5 more from the primary. */
const Rectifier& diodes()
{
    static const Rectifier four (348.7, 15.2, 2.0);
    return four;
}

/** A straight pot of 5 megohms and the resistor behind it. */
double speedOhms (double knob)                                      { return 270.0e3 + 5.0e6 * (1.0 - knob); }

constexpr double photocells = 2.0;                                  // side by side
}

FendaReiCircuit::FendaReiCircuit()
    : first (Triode (TriodeType::ecc83()), v4a.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v4b.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), Load(), inverterTube.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 1.0),
      output (PentodeType::tube6L6GC(), 1.0),
      supply ({ { { 1.0, 0.0, 110.0e-6 }, { 100.0, 4.0, 47.0e-6 }, { 1.2e3, 0.0, 47.0e-6 }, { 10.0e3, 0.0, 47.0e-6 } } }, diodes()),
      tremolo ({ .firstFarads = 0.022e-6, .speedOhms = speedOhms })
{
    draw();
}

void FendaReiCircuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), wet = n.input();
        const auto grid = n.node(), feed = n.node(), cathodeA = n.node(), dry = n.node(), wiper = n.node(), last = n.node();
        const auto meeting = n.node(), tone = n.node(), wiperOfTone = n.node(), below = n.node();
        n.capacitor (in, grid, 0.047e-6);                           // C19, behind the two resistors of 10k at the jacks
        n.resistor (feed, grid, 2.2e6);                             // R45
        n.resistor (grid, n.ground, 2.2e6);                         // R46
        n.resistor (high, feed, 10.0e3);                            // R59
        n.capacitor (feed, n.ground, 0.1e-6);                       // C2
        n.resistor (cathodeA, n.ground, 100.0e3);                   // R47
        n.capacitor (cathodeA, dry, 0.1e-6);                        // C18
        n.resistor (dry, n.ground, 220.0e3);                        // R40
        mixTop = n.resistor (last, wiper, 125.0e3);                 // R2
        mixBottom = n.resistor (wiper, dry, 125.0e3);

        gang = n.resistor (wet, meeting, 250.0e3);               // R4b
        n.resistor (meeting, n.ground, 470.0e3);                    // R42
        n.resistor (meeting, tone, 220.0e3);                        // R73
        toneTop = n.resistor (tone, wiperOfTone, 25.0e3);           // R3
        toneBottom = n.resistor (wiperOfTone, below, 25.0e3);
        n.capacitor (below, n.ground, 0.01e-6);                     // C17
        n.capacitor (wiperOfTone, last, 250.0e-12);                 // C16

        n.resistor (wiper, n.ground, 1.0e6);                        // R18
        n.capacitor (wiper, nextPlate, v4a.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathodeA);
        n.port (feed, cathodeA);
        n.port (wiper, nextCathode, wiper, n.ground);
        n.output (wiper);
        n.output (feed);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathodeNode = n.node(), plateNode = n.node(), lift = n.node(), after = n.node(), top = n.node(), wiper = n.node();
        n.resistor (cathodeNode, n.ground, 1.5e3);                  // R20
        n.capacitor (cathodeNode, lift, 22.0e-6);                   // C4
        fat = n.resistor (lift, n.ground, 22.0e3);                  // R17
        n.resistor (high, plateNode, 100.0e3);                      // R19
        n.capacitor (plateNode, after, 0.22e-6);                    // C5
        n.resistor (after, n.ground, 470.0e3);                      // R21
        n.capacitor (after, top, 6.8e-9);                           // C6
        n.resistor (top, n.ground, 470.0e3);                        // R15
        volumeTop = n.resistor (top, wiper, 250.0e3);               // R4a
        volumeBottom = n.resistor (wiper, n.ground, 250.0e3);
        drawNextGrid (n, wiper, nextPlate, v4b, 0.5);

        n.port (grid, cathodeNode);
        n.port (plateNode, cathodeNode);
        n.port (wiper, nextCathode, wiper, n.ground);
        n.output (wiper);
        n.output (cathodeNode);
        n.output (plateNode);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto cathodeNode = n.node(), plateNode = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), belowBass = n.node();
        const auto after = n.node(), light = n.node(), last = n.node();
        n.resistor (cathodeNode, n.ground, 1.5e3);                  // R23
        n.capacitor (cathodeNode, n.ground, 0.47e-6);               // C10
        n.resistor (high, plateNode, 100.0e3);                      // R22
        n.capacitor (plateNode, top, 150.0e-12);                    // C7
        n.resistor (plateNode, slope, 100.0e3);                     // R24
        n.capacitor (slope, bottom, 0.047e-6);                      // C8
        n.capacitor (slope, belowBass, 0.022e-6);                   // C9
        trebleTop = n.resistor (top, wiper, 125.0e3);               // R5
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bass = n.resistor (bottom, belowBass, 125.0e3);             // R6
        middle = n.resistor (belowBass, n.ground, 12.5e3);          // R7
        n.resistor (wiper, after, 100.0e3);                         // R68
        intensityTop = n.resistor (after, light, 2.5e6);            // R9
        intensityBottom = n.resistor (light, n.ground, 2.5e6);
        n.capacitor (after, last, 0.01e-6);                         // C11
        n.resistor (last, tail, 1.0e6);                             // R25
        drawNextGrid (n, last, nextPlate, inverterTube, 0.2);

        n.port (grid, cathodeNode);
        n.port (plateNode, cathodeNode);
        n.port (light, n.ground);
        n.port (last, nextCathode, last, n.ground);
        n.output (last);
        n.output (cathodeNode);
        n.output (plateNode);
        std::get<1> (third.devices).siemens = Pair (0.0);
    }

    first.highVoltage = second.highVoltage = third.highVoltage = output.section.highVoltage = true;
    inverter.draw (ofInverter);
    output.draw (transformer, builtWith, 470.0);
    output.addDiodes();                                             // CR7, CR8
}

void FendaReiCircuit::change (const Controls& c)
{
    // All pots are straight. Those with half the ohms are two halves side by side.
    const auto pot = [] (auto& section, int above, int below, double ohms, double share)
    {
        section.setOhms (above, ohms * (1.0 - share));
        section.setOhms (below, ohms * share);
    };

    pot (first, mixTop, mixBottom, 250.0e3, c.mix);
    pot (first, toneTop, toneBottom, 50.0e3, c.tone);
    first.setOhms (gang, FendaReiSprings::sourceOhms + 500.0e3 * c.volume);     // takes from the springs what Volume adds to everything
    second.setOhms (fat, c.fat ? 1.0 : 22.0e3);
    pot (second, volumeTop, volumeBottom, 500.0e3, c.volume);
    pot (third, trebleTop, trebleBottom, 250.0e3, c.treble);
    third.setOhms (bass, 250.0e3 * c.bass);
    third.setOhms (middle, 25.0e3 * c.middle);
    pot (third, intensityTop, intensityBottom, 5.0e6, c.intensity);
    tremolo.setSpeed (c.speed);

    // A plug in jack 2 alone makes a divider of both resistors.
    jack.aim ({ c.input == full ? 1.0 : 0.5 });

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void FendaReiCircuit::setControls (const Controls& c)
{
    change (c);
    springs.setDwell (c.dwell);
    first.refresh();
    second.refresh();
    third.refresh();
    output.section.refresh();
}

void FendaReiCircuit::setTolerance (double signal, double power)
{
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    second.tolerance = third.tolerance = inverter.section.tolerance = signal;
    output.section.tolerance = power;
}

FendaReiSprings::Volts FendaReiCircuit::voltsOfSprings() const
{
    return { supply.volts[early], supply.volts[screens], supply.volts[anodes] * Pair (0.5) };
}

void FendaReiCircuit::finishDraws (const First::Outputs& a, const Second::Outputs& b, const Third::Outputs& c, const typename LongTail<4>::Section::Outputs& d)
{
    // Through the resistors, not the tubes: they charge the capacitors behind them as well.
    const auto x = supply.volts[early], perPlate = Pair (1.0 / 100.0e3);
    const auto ofSprings = springs.getDraws();
    draws = { output.anodeCurrent() + ofSprings.middle * Pair (0.5), output.screenCurrent() + ofSprings.screens + tremolo.current(), Pair (0.0),
              (x - a[followerSupply]) * Pair (1.0 / 10.0e3) + (x - b[plate]) * perPlate + (x - c[plate]) * perPlate + inverter.current (d, x) + ofSprings.early };
}

void FendaReiCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    jack.prepare (rate);
    change (c);
    std::get<1> (third.devices).siemens = Pair (0.0);

    const auto zero = Pair (0.0);
    auto grid = Pair (60.0);
    now = { { Pair (1.5), Pair (240.0) }, { Pair (1.5), Pair (240.0) }, { Pair (60.0), Pair (240.0) }, grid };
    auto taken = Supply<4>::Volts { Pair (0.08), Pair (0.05), zero, Pair (9.0e-3) };
    supply.settle (taken);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 40; ++round)
    {
        const auto& v = supply.volts;
        const auto a = first.prepare (rate, { zero, v[early], now.v4a.cathode, now.v4a.plate, zero });
        const auto b = second.prepare (rate, { a[mixed], v[early], now.v4b.cathode, now.v4b.plate });
        const auto thirdGrid = b[nextGrid];
        const auto d = third.prepare (rate, { thirdGrid, v[early], inverterTube.cathode (grid, now.v5.cathode), inverterTube.plate (grid, now.v5.plate), now.tail });
        now.v4a = { v4a.cathode (a[mixed], b[cathode]), v4a.plate (a[mixed], b[plate]) };
        now.v4b = { v4b.cathode (thirdGrid, d[cathode]), v4b.plate (thirdGrid, d[plate]) };

        grid = inverter.findGrid (rate, { grid, v[early], zero, zero }, now.tail - d[nextGrid]);
        const auto split = inverter.section.prepare (rate, { grid, v[early], zero, zero });
        output.prepare (rate, split[inverter.upper], split[inverter.lower], v[anodes], v[screens]);
        now.v5 = { split[inverter.cathode], split[inverter.plate] };        // the voltages themselves, until the last round
        now.tail = split[inverter.tail];
        springs.settle (rate, voltsOfSprings(), c.dwell);

        if (round % 10 == 0)
            tremolo.prepare (rate, c.speed, v[screens]);

        // Less voltage means less current, which means more voltage. Going a part of the way ends that.
        finishDraws (a, b, d, split);
        for (size_t i = 0; i < taken.size(); ++i)
            taken[i] = taken[i] + (draws[i] - taken[i]) * Pair (0.5);

        supply.settle (taken);
    }

    now.v5 = { inverterTube.cathode (grid, now.v5.cathode), inverterTube.plate (grid, now.v5.plate) };
    springs.finish (rate);
    setTolerance (2.0e-3, 5.0e-2);
    resting = now;
    restingDraws = draws;
    reset (c);
}

void FendaReiCircuit::reset (const Controls& c)
{
    change (c);
    std::get<1> (third.devices).siemens = Pair (0.0);
    jack.jump();
    first.reset();
    second.reset();
    third.reset();
    inverter.section.reset();
    output.reset();
    supply.reset();
    springs.reset();
    tremolo.reset();
    now = resting;
    draws = restingDraws;
}

Pair FendaReiCircuit::process (Pair in)
{
    const auto& v = supply.volts;

    if (tremolo.process (v[screens]))
    {
        std::get<1> (third.devices).siemens = Pair (photocells * tremolo.getSiemens());
        third.deviceChanged();
    }

    jack.process();
    const auto guitar = in * Pair (jack[0]);
    const auto wet = springs.process (guitar, voltsOfSprings());
    const auto a = first.process ({ guitar, v[early], now.v4a.cathode, now.v4a.plate, wet });
    const auto b = second.process ({ a[mixed], v[early], now.v4b.cathode, now.v4b.plate });
    const auto d = third.process ({ b[nextGrid], v[early], now.v5.cathode, now.v5.plate, now.tail });
    const auto split = inverter.section.process ({ d[nextGrid], v[early], Pair (0.0), Pair (0.0) });
    output.process (split[inverter.upper], split[inverter.lower], v[anodes], v[screens]);

    now = { { v4a.cathode (a[mixed], b[cathode]), v4a.plate (a[mixed], b[plate]) },
            { v4b.cathode (b[nextGrid], d[cathode]), v4b.plate (b[nextGrid], d[plate]) },
            { inverterTube.cathode (d[nextGrid], split[inverter.cathode]), inverterTube.plate (d[nextGrid], split[inverter.plate]) },
            split[inverter.tail] };
    finishDraws (a, b, d, split);
    supply.process (draws);
    return Pair (0.0) - output.speakerVolts();
}

FendaReiCircuit::Rest FendaReiCircuit::getRest() const
{
    const auto& v = supply.volts;
    return { { v[0].largest(), v[1].largest(), v[2].largest(), v[3].largest() }, output.anodeCurrent().largest() / 2.0 };
}
}
