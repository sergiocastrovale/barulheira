#include "Banco2CCircuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double closed = 1.0, opened = 1.0e9;

constexpr NextGrid v1b { 0.0, 50.0 }, v3b { 0.0, 45.0 }, v4a { 0.0, 45.0 }, v2a { 0.45, 25.0 }, v2b { 0.0, 50.0 }, v5 { 0.5, 25.0 };
constexpr StrongFeedback fromSpeaker { { -0.2 }, 0.3 };

/** Vactec VTL5C1 and VTL5C4: the light resistor of an optocoupler, lit and dark. */
constexpr double lit = 250.0, dark = 50.0e6;
constexpr int leadInterval = 64;                                    // steps between two updates of them

/** What the transistors of the equalizer can put out around their resting voltage, from its supply of -42 volts and ground. */
constexpr double lowest = -14.0, highest = 27.0;

/** 2000 ohms, as for Mesa's other transformer for four 6L6GC. Everything else is that of a Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2000.0, 10.41, 9.37e-3, 37.5, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

Pair clip (Pair volts)      { return max (min (volts, Pair (highest)), Pair (lowest)); }

/** Ends a section in front of the grid of the next tube. */
void drawNextGrid (Netlist& n, int nextGrid, int nextCathode, int nextPlate, const NextGrid& next)
{
    n.capacitor (nextGrid, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
}

/** Tells the section in front about the tube of this one. */
void tellTube (Netlist& n, int cathode, int plate)
{
    n.output (cathode);
    n.output (plate);
}
}

Banco2CCircuit::Banco2CCircuit()
    : first (Triode (TriodeType::ecc83()), v1b.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v3b.device (TriodeType::ecc83())),
      drive (Triode (TriodeType::ecc83()), v4a.device (TriodeType::ecc83())),
      boost (Triode (TriodeType::ecc83()), v2a.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      fourth (Triode (TriodeType::ecc83())),
      entry (v5.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 2.0),
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 110.0e-6 },             // mains transformer, two 220 uF in series
                  { 230.0, 5.0, 30.0e-6 },              // choke
                  { 5.6e3, 0.0, 30.0e-6 },
                  { 1.0e3, 0.0, 30.0e-6 } } }, 480.0)
{
    draw();
    drawLead();
    drawPower();
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void Banco2CCircuit::draw()
{
    {
        auto& n = first.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), below = n.node();
        n.resistor (high, plate, 150.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, 0.47e-6);
        n.capacitor (cathode, below, 15.0e-6);
        bassShift = n.resistor (below, n.ground, 22.0e3);

        const auto shifted = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middle = n.node();
        n.capacitor (plate, top, 250.0e-12);
        n.capacitor (plate, shifted, 750.0e-12);
        trebleShift = n.resistor (shifted, top, 10.0e6);
        n.resistor (plate, slope, 100.0e3);
        n.capacitor (slope, bottom, 0.1e-6);
        n.capacitor (slope, middle, 0.047e-6);
        trebleTop = n.resistor (top, wiper, 125.0e3);
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, middle, 125.0e3);
        middleOhms = n.resistor (middle, n.ground, 5.0e3);

        const auto bright = n.node(), nextGrid = n.node();
        volumeTop = n.resistor (wiper, nextGrid, 500.0e3);
        volumeBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        brightSwitch = n.resistor (wiper, bright, opened);
        n.capacitor (bright, nextGrid, 180.0e-12);

        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v1b);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), joined = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), top = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, 15.0e-6);
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, n.ground, 100.0e3);
        n.resistor (after, joined, 3.3e6);                          // the way to V2a, through which the lead channel also comes back
        n.capacitor (after, joined, 10.0e-12);
        leadInput = n.resistor (after, top, 680.0e3);               // LDR2 is part of it
        driveTop = n.resistor (top, nextGrid, 500.0e3);
        driveBottom = n.resistor (nextGrid, n.ground, 500.0e3);
        n.resistor (nextGrid, n.ground, 470.0e3);
        n.capacitor (nextGrid, nextCathode, 120.0e-12);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v3b);
        n.output (nextGrid);
        tellTube (n, cathode, plate);
        n.output (after);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), joined = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, joined, 47.0e3);
        leadMaster = n.resistor (joined, n.ground, opened);         // LDR4 is part of it
        n.resistor (joined, nextGrid, 150.0e3);
        n.resistor (nextGrid, n.ground, 4.7e3);                     // the effects loop, with nothing plugged in
        n.resistor (nextGrid, n.ground, 47.0e3);
        n.capacitor (nextGrid, nextCathode, 120.0e-12);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v2b);
        n.output (nextGrid);
        tellTube (n, cathode, plate);
    }

    {
        auto& n = fourth.net;
        const auto grid = n.input(), high = n.input();
        const auto cathode = n.node(), plate = n.node(), below = n.node(), after = n.node(), base = n.node();
        n.resistor (high, plate, 120.0e3);
        n.resistor (cathode, n.ground, 1.0e3);
        n.capacitor (cathode, n.ground, 0.47e-6);
        n.capacitor (cathode, below, 15.0e-6);
        deepSwitch = n.resistor (below, n.ground, 15.0e3);
        n.capacitor (plate, after, 0.047e-6);
        masterOhms = n.resistor (after, n.ground, 50.0e3);
        n.capacitor (after, base, 0.047e-6);
        n.resistor (base, n.ground, 320.0e3);                       // 470 kilohms and 1 megohm, which give Q1 its voltage
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (base);
        tellTube (n, cathode, plate);
    }

    {
        // Q1 passes the signal on, Q2 to Q4 are an amplifier. The sliders put resonant circuits at its input or into its feedback.
        auto& n = equalizer.net;
        const auto in = n.input(), plus = n.node(), minus = n.node(), result = n.node(), common = n.node();
        n.resistor (in, plus, 3.3e3);
        n.resistor (result, minus, 3.3e3);
        n.idealOpAmp (plus, minus, result);

        struct Band { double ohms, henries, farads; };
        constexpr std::array<Band, 5> bands { { { 470.0, 1.5, 3.3e-6 }, { 470.0, 0.39, 0.47e-6 }, { 470.0, 0.22, 0.22e-6 }, { 1.0e3, 0.068, 0.15e-6 }, { 1.0e3, 0.033, 0.033e-6 } } };
        for (size_t i = 0; i < bands.size(); ++i)
        {
            const auto wiper = n.node(), a = n.node(), b = n.node();
            sliderUp[i] = n.resistor (minus, wiper, 25.0e3);
            sliderDown[i] = n.resistor (wiper, plus, 25.0e3);
            n.resistor (wiper, a, bands[i].ohms);
            n.inductor (a, b, bands[i].henries);
            n.capacitor (b, common, bands[i].farads);
        }

        equalizerSwitch = n.resistor (common, n.ground, lit);       // LDR5
        n.output (result);
    }

    {
        auto& n = entry.net;
        const auto in = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input(), nextGrid = n.node();
        n.capacitor (in, nextGrid, 0.047e-6);
        n.resistor (nextGrid, tail, 100.0e3);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v5);
        n.output (nextGrid);
    }
}

void Banco2CCircuit::drawLead()
{
    {
        auto& n = drive.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 82.0e3);
        n.resistor (cathode, n.ground, 1.5e3);
        n.capacitor (cathode, n.ground, 15.0e-6);
        n.capacitor (plate, after, 0.02e-6);
        n.resistor (after, nextGrid, 270.0e3);
        n.resistor (nextGrid, n.ground, 68.0e3);
        n.capacitor (nextGrid, n.ground, 1.0e-9);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v4a);
        n.output (nextGrid);
        tellTube (n, cathode, plate);
    }

    {
        auto& n = boost.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), rhythm = n.input();
        const auto cathode = n.node(), plate = n.node(), below = n.node(), after = n.node(), leadOut = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 270.0e3);
        n.capacitor (high, plate, 1.0e-9);
        n.resistor (cathode, n.ground, 3.3e3);
        n.capacitor (cathode, below, 0.22e-6);
        leadBright = n.resistor (below, n.ground, 22.0e3);
        n.capacitor (plate, after, 0.047e-6);
        n.resistor (after, leadOut, 220.0e3);
        n.capacitor (after, leadOut, 250.0e-12);
        n.resistor (leadOut, n.ground, 100.0e3);
        n.capacitor (leadOut, n.ground, 500.0e-12);
        leadOutput = n.resistor (leadOut, nextGrid, dark);          // LDR3
        n.resistor (rhythm, nextGrid, 3.3e6);
        n.capacitor (rhythm, nextGrid, 10.0e-12);
        n.resistor (nextGrid, n.ground, 680.0e3);
        n.capacitor (nextGrid, n.ground, 47.0e-12);
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v2a);
        n.output (nextGrid);
        tellTube (n, cathode, plate);
    }
}

void Banco2CCircuit::drawPower()
{
    // Four power tubes put 10 pF at each grid, and 0.6 pF from there to the anode.
    inverter.draw ({ 82.0e3, 91.0e3, 470.0, 22.0e3, 150.0e3, opened, 0.0, 0.1e-6, 0.1e-6, 220.0e3, 2.2e3 / 2.0, 17.0e-12, -52.0, fromSpeaker, 100.0e3 });
    {
        auto& n = inverter.section.net;
        const auto below = n.node(), turned = n.node(), before = n.node();
        n.resistor (inverter.foot, below, 3.3e3);
        n.capacitor (inverter.foot, below, 0.047e-6);
        n.resistor (below, n.ground, 1.5e3);
        presence = n.resistor (inverter.winding, turned, 125.0e3);
        n.resistor (turned, before, 3.3e3);
        n.resistor (before, inverter.foot, 56.0e3);
        n.capacitor (before, inverter.foot, 5.0e-9);
    }

    output.draw (transformer, builtWith, 470.0 / 2.0);
}

void Banco2CCircuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    pot (first, trebleTop, trebleBottom, 250.0e3, c.treble);
    pot (first, volumeTop, volumeBottom, 1.0e6, audioTaper (c.volume));
    first.setOhms (bassOhms, 250.0e3 * audioTaper (c.bass));
    first.setOhms (middleOhms, 10.0e3 * c.middle);
    first.setOhms (brightSwitch, c.bright ? closed : opened);
    first.setOhms (trebleShift, c.trebleShift ? lit : 10.0e6);
    first.setOhms (bassShift, c.bassShift ? closed : 22.0e3);

    pot (second, driveTop, driveBottom, 1.0e6, audioTaper (c.leadDrive));
    boost.setOhms (leadBright, c.leadBright ? closed : 22.0e3);
    leadMasterOhms = 250.0e3 * audioTaper (c.leadMaster);
    fourth.setOhms (deepSwitch, c.deep ? closed : 15.0e3);
    fourth.setOhms (masterOhms, 100.0e3 * audioTaper (c.master));

    for (size_t i = 0; i < sliderUp.size(); ++i)
        pot (equalizer, sliderUp[i], sliderDown[i], 50.0e3, sTaper (c.sliders[i], 0.2));

    equalizer.setOhms (equalizerSwitch, c.equalizer ? lit : dark);
    inverter.section.setOhms (presence, 250.0e3 * audioTaper (c.presence));
    wantedLead = c.lead ? 1.0 : 0.0;

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Banco2CCircuit::setLead (double share)
{
    lead = share;
    const auto ohms = dark * std::pow (lit / dark, share);
    second.setOhms (leadInput, 680.0e3 + ohms);
    boost.setOhms (leadOutput, ohms);
    third.setOhms (leadMaster, leadMasterOhms + ohms);
}

void Banco2CCircuit::setControls (const Controls& c)
{
    change (c);
    setLead (lead);
    first.refresh();
    second.refresh();
    boost.refresh();
    third.refresh();
    fourth.refresh();
    equalizer.refresh();
    inverter.section.refresh();
    output.section.refresh();
}

Supply<4>::Volts Banco2CCircuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(),
             drive.portCurrent (1) + boost.portCurrent (1) + third.portCurrent (1) + fourth.portCurrent (1) + inverter.current(),
             first.portCurrent (1) + second.portCurrent (1) };
}

void Banco2CCircuit::setTolerance (double signal, double power)
{
    forAll ([&] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    output.section.tolerance = power;
}

void Banco2CCircuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    change (c);
    setLead (wantedLead);
    leadStep = leadInterval / (0.01 * rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g1b = zero, g3b = zero, g4a = zero, g2a = zero, g2b = zero, g5 = Pair (75.0);
    const Tube usual { Pair (1.7), Pair (240.0) };
    now = { usual, usual, usual, usual, usual, { Pair (78.0), Pair (286.0) }, g5, g2a, zero, {} };
    Supply<4>::Volts draws { Pair (0.12), Pair (0.01), Pair (9.0e-3), Pair (2.6e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g1b = first.prepare (rate, { zero, v[early], v1b.cathode (g1b, now.v1b.cathode), v1b.plate (g1b, now.v1b.plate) })[0];
        const auto after1b = second.prepare (rate, { g1b, v[early], v3b.cathode (g3b, now.v3b.cathode), v3b.plate (g3b, now.v3b.plate), g2a });
        g3b = after1b[0];
        const auto after3b = drive.prepare (rate, { g3b, v[late], v4a.cathode (g4a, now.v4a.cathode), v4a.plate (g4a, now.v4a.plate) });
        g4a = after3b[0];
        const auto after4a = boost.prepare (rate, { g4a, v[late], v2a.cathode (g2a, now.v2a.cathode), v2a.plate (g2a, now.v2a.plate), after1b[3] });
        g2a = after4a[0];
        const auto after2a = third.prepare (rate, { g2a, v[late], v2b.cathode (g2b, now.v2b.cathode), v2b.plate (g2b, now.v2b.plate) });
        g2b = after2a[0];
        const auto after2b = fourth.prepare (rate, { g2b, v[late] });
        const auto mixed = equalizer.prepare (rate, { clip (after2b[0]) })[0];
        const auto before5 = entry.prepare (rate, { clip (mixed), v5.cathode (g5, now.v5.cathode), v5.plate (g5, now.v5.plate), now.tail })[0];
        g5 = inverter.findGrid (rate, { g5, v[late], zero, zero }, now.tail - before5);
        const auto after5 = inverter.section.prepare (rate, { g5, v[late], zero, zero });
        output.prepare (rate, after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);

        now = { { after1b[1], after1b[2] }, { after3b[1], after3b[2] }, { after4a[1], after4a[2] }, { after2a[1], after2a[2] }, { after2b[1], after2b[2] },
                { after5[inverter.cathode], after5[inverter.plate] }, after5[inverter.tail], g2a, zero, {} };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v1b, g1b, now.v1b), seen (v3b, g3b, now.v3b), seen (v4a, g4a, now.v4a), seen (v2a, g2a, now.v2a), seen (v2b, g2b, now.v2b), seen (v5, g5, now.v5), now.tail, now.joined, zero, {} };
    reset (c);
}

void Banco2CCircuit::reset (const Controls& c)
{
    change (c);
    setLead (wantedLead);
    untilLead = 0;
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    now = resting;
}

Pair Banco2CCircuit::process (Pair in)
{
    if (! juce::exactlyEqual (lead, wantedLead) && untilLead-- <= 0)
    {
        untilLead = leadInterval - 1;
        setLead (juce::jlimit (0.0, 1.0, lead + (wantedLead > lead ? leadStep : -leadStep)));
        second.refresh();
        boost.refresh();
        third.refresh();
    }

    const auto& v = supply.volts;
    const auto g1b = first.process ({ in, v[early], now.v1b.cathode, now.v1b.plate })[0];
    const auto after1b = second.process ({ g1b, v[early], now.v3b.cathode, now.v3b.plate, now.joined });
    const auto after3b = drive.process ({ after1b[0], v[late], now.v4a.cathode, now.v4a.plate });
    const auto after4a = boost.process ({ after3b[0], v[late], now.v2a.cathode, now.v2a.plate, after1b[3] });
    const auto after2a = third.process ({ after4a[0], v[late], now.v2b.cathode, now.v2b.plate });
    const auto after2b = fourth.process ({ after2a[0], v[late] });
    const auto mixed = equalizer.process ({ clip (after2b[0]) })[0];
    const auto g5 = entry.process ({ clip (mixed), now.v5.cathode, now.v5.plate, now.tail })[0];
    const auto after5 = inverter.section.process ({ g5, v[late], now.feedback, Pair (0.0) });
    output.process (after5[inverter.upper], after5[inverter.lower], v[anodes], v[screens]);

    now.v1b = { v1b.cathode (g1b, after1b[1]), v1b.plate (g1b, after1b[2]) };
    now.v3b = { v3b.cathode (after1b[0], after3b[1]), v3b.plate (after1b[0], after3b[2]) };
    now.v4a = { v4a.cathode (after3b[0], after4a[1]), v4a.plate (after3b[0], after4a[2]) };
    now.v2a = { v2a.cathode (after4a[0], after2a[1]), v2a.plate (after4a[0], after2a[2]) };
    now.v2b = { v2b.cathode (after2a[0], after2b[1]), v2b.plate (after2a[0], after2b[2]) };
    now.v5 = { v5.cathode (g5, after5[inverter.cathode]), v5.plate (g5, after5[inverter.plate]) };
    now.tail = after5[inverter.tail];
    now.joined = after4a[0];
    now.feedback = fromSpeaker.late (now.speaker, Pair (0.0) - output.windingVolts (feedbackWinding), after5[inverter.upper], after5[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Banco2CCircuit::Rest Banco2CCircuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
