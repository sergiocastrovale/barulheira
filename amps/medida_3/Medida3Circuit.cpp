#include "Medida3Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12;                             // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double closed = 100.0, opened = 1.0e10;
constexpr double low = 220.0, middleSupply = 200.0, high = 310.0;   // the three supplies on the drawing
}

Medida3Circuit::Medida3Circuit()
    : front (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      centre (Triode (TriodeType::ecc83())),
      back (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), TwoNinety::gridDevice())
{
    drawFront();
    drawCentre();
    drawBack();
    front.highVoltage = centre.highVoltage = back.highVoltage = true;
}

void Medida3Circuit::drawFront()
{
    auto& n = front.net;
    const auto in = n.input(), supply = n.input(), grid3 = n.input(), plate3 = n.input();
    const auto rail = n.node(), grid1 = n.node(), cathode1 = n.node(), plate1 = n.node(), after1 = n.node(), top = n.node(), wiper = n.node(), edge = n.node();
    const auto grid2 = n.node(), cathode2 = n.node(), plate2 = n.node(), after2 = n.node();
    n.resistor (supply, rail, 10.0e3);
    n.capacitor (rail, n.ground, 50.0e-6);
    n.resistor (rail, plate3, 100.0e3);

    n.resistor (in, grid1, 68.0e3);
    n.capacitor (grid1, plate1, gridToPlate);
    n.resistor (cathode1, n.ground, 2.7e3);
    n.capacitor (cathode1, n.ground, 0.68e-6);
    n.resistor (rail, plate1, 220.0e3);
    n.capacitor (rail, plate1, 470.0e-12);
    n.capacitor (plate1, after1, 100.0e-9);
    n.resistor (after1, top, 1.0e6);
    n.capacitor (after1, top, 1.0e-9);
    gainTop = n.resistor (top, wiper, 500.0e3);
    gainBottom = n.resistor (wiper, n.ground, 500.0e3);
    n.capacitor (top, edge, 470.0e-12);
    brightSwitch = n.resistor (edge, wiper, opened);

    n.resistor (wiper, grid2, 475.0e3);
    n.capacitor (grid2, plate2, gridToPlate);
    n.resistor (cathode2, n.ground, 15.0e3);
    n.resistor (rail, plate2, 221.0e3);
    n.capacitor (rail, plate2, 470.0e-12);
    n.capacitor (plate2, after2, 22.0e-9);
    n.resistor (after2, grid3, 475.0e3);
    n.port (grid1, cathode1);
    n.port (plate1, cathode1);
    n.port (grid2, cathode2);
    n.port (plate2, cathode2);
    n.output (after2);
    n.output (rail);
}

void Medida3Circuit::drawCentre()
{
    auto& n = centre.net;
    const auto in = n.input(), rail = n.input(), grid4 = n.input();
    const auto grid = n.node(), cathode = n.node(), foot = n.node(), plate = n.node(), after = n.node(), out = n.node();
    n.resistor (in, grid, 475.0e3);
    n.resistor (grid, n.ground, 475.0e3);
    n.capacitor (grid, plate, gridToPlate);
    n.resistor (cathode, n.ground, 2.7e3);
    n.resistor (cathode, foot, 10.0e3);
    n.capacitor (foot, n.ground, 0.22e-6);
    n.resistor (rail, plate, 100.0e3);
    n.capacitor (rail, plate, 470.0e-12);
    n.capacitor (plate, after, 22.0e-9);
    n.resistor (after, out, 475.0e3);
    n.resistor (out, n.ground, 475.0e3);
    n.resistor (out, grid4, 221.0e3);
    n.port (grid, cathode);
    n.port (plate, cathode);
    n.output (out);
    n.output (grid);
    n.output (plate);
}

void Medida3Circuit::drawBack()
{
    auto& n = back.net;
    const auto in = n.input(), supply = n.input(), followerSupply = n.input(), nextCathode = n.input(), nextPlate = n.input();
    const auto grid = n.node(), cathode = n.node(), plate = n.node(), followerPlate = n.node(), follower = n.node();
    n.resistor (in, grid, 221.0e3);
    n.capacitor (grid, plate, gridToPlate);
    n.resistor (cathode, n.ground, 1.0e3);
    n.capacitor (cathode, n.ground, 1.0e-6);
    n.resistor (supply, plate, 100.0e3);
    n.resistor (followerSupply, followerPlate, 10.0e3);
    n.capacitor (plate, followerPlate, gridToPlate);
    n.resistor (follower, n.ground, 100.0e3);

    const auto top = n.node(), wiper = n.node(), slope = n.node(), bassTop = n.node(), foot = n.node(), middle = n.node(), masterIn = n.node(), out = n.node();
    n.capacitor (follower, top, 470.0e-12);
    n.resistor (follower, slope, 47.5e3);
    n.capacitor (slope, bassTop, 22.0e-9);
    n.capacitor (slope, middle, 22.0e-9);
    trebleTop = n.resistor (top, wiper, 110.0e3);
    trebleBottom = n.resistor (wiper, bassTop, 110.0e3);
    bass = n.resistor (bassTop, foot, 500.0e3);
    middleTop = n.resistor (foot, middle, 12.5e3);
    middleBottom = n.resistor (middle, n.ground, 12.5e3);
    n.resistor (wiper, masterIn, 332.0e3);
    masterTop = n.resistor (masterIn, out, 110.0e3);
    masterBottom = n.resistor (out, n.ground, 110.0e3);
    n.port (grid, cathode);
    n.port (plate, cathode);
    n.port (plate, follower);
    n.port (followerPlate, follower);

    // A line amplifier without a sound of its own, 4.2 kilohms, and the 1.5 kilohms of the power amp's switch at "line"
    const auto nextGrid = n.node();
    n.resistor (n.copy (out, 1.0), nextGrid, 5.7e3);
    n.resistor (nextGrid, n.ground, 1.5e3);
    TwoNinety::drawGrid (n, nextGrid, nextCathode, nextPlate);
    n.output (nextGrid);
    n.output (grid);
}

void Medida3Circuit::change (const Controls& c)
{
    front.setOhms (gainTop, 1.0e6 * (1.0 - audioTaper (c.gain)));
    front.setOhms (gainBottom, 1.0e6 * audioTaper (c.gain));
    front.setOhms (brightSwitch, c.bright ? closed : opened);
    back.setOhms (trebleTop, 220.0e3 * (1.0 - c.treble));
    back.setOhms (trebleBottom, 220.0e3 * c.treble);
    back.setOhms (bass, 1.0e6 * audioTaper (c.bass));
    back.setOhms (middleTop, 25.0e3 * (1.0 - c.middle));
    back.setOhms (middleBottom, 25.0e3 * c.middle);
    back.setOhms (masterTop, 220.0e3 * (1.0 - audioTaper (c.master)));
    back.setOhms (masterBottom, 220.0e3 * audioTaper (c.master));
}

void Medida3Circuit::setControls (const Controls& c)
{
    change (c);
    front.refresh();
    back.refresh();
    power.setControls (c.powerPresence, c.speaker);
}

void Medida3Circuit::setTolerance (double volts)
{
    front.tolerance = centre.tolerance = back.tolerance = volts;
}

void Medida3Circuit::prepare (double rate, const Controls& c)
{
    change (c);
    setTolerance (1.0e-9);

    const auto zero = Pair (0.0);
    now = { zero, Pair (150.0), zero };
    auto entry = zero;
    power.prepare (rate, zero);
    for (int round = 0; round < 40; ++round)
    {
        const auto first = front.prepare (rate, { zero, Pair (low), now.grid3, now.plate3 });
        const auto second = centre.prepare (rate, { first[0], first[1], now.grid4 });
        const auto third = back.prepare (rate, { second[0], Pair (middleSupply), Pair (high), power.getFirstTube().cathode, power.getFirstTube().plate });
        entry = third[0];
        now = { second[1], second[2], third[1] };
    }

    power.prepare (rate, entry);
    resting = now;
    setTolerance (2.0e-3);
    reset (c);
}

void Medida3Circuit::reset (const Controls& c)
{
    setControls (c);
    front.reset();
    centre.reset();
    back.reset();
    power.reset();
    now = resting;
}

Pair Medida3Circuit::process (Pair in)
{
    const auto first = front.process ({ in, Pair (low), now.grid3, now.plate3 });
    const auto second = centre.process ({ first[0], first[1], now.grid4 });
    const auto& next = power.getFirstTube();
    const auto third = back.process ({ second[0], Pair (middleSupply), Pair (high), next.cathode, next.plate });
    now = { second[1], second[2], third[1] };
    return power.process (third[0]);
}
}
