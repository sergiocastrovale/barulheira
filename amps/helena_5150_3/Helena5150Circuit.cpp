#include "Helena5150Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double closed = 1.0, opened = 1.0e9;
constexpr int contactInterval = 64;                                 // steps between two updates of the relays

/** The cathode of V4b follows its grid closely, because of the 18 kilohms below it. */
constexpr NextGrid v2aGrid { 0.0, 50.0 }, v2bGrid { 0.55, 20.0 }, v3aGrid { 0.55, 20.0 },
                   v4aGrid { 0.0, 50.0 }, v4bGrid { 0.85, 3.0 }, v5aGrid { 0.0, 45.0 }, v5bGrid { 0.6, 30.0 }, v8Grid { 0.5, 25.0 };
constexpr Feedback fromSpeaker { -0.5 };

/** The primary follows from the voltages that Fender gives for the anodes and for a load of 16 ohms. Everything else is that of a
    Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2520.0, 13.12, 11.8e-3, 47.3, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };

/** The part of a tube with its plate and cathode resistors, and the capacitor across the latter unless that is 0. */
struct Nodes { int cathode, plate; };

Nodes drawTube (Netlist& n, int high, double plateOhms, double cathodeOhms, double cathodeFarads)
{
    const Nodes t { n.node(), n.node() };
    n.resistor (high, t.plate, plateOhms);
    n.resistor (t.cathode, n.ground, cathodeOhms);
    if (cathodeFarads > 0.0)
        n.capacitor (t.cathode, n.ground, cathodeFarads);

    return t;
}

/** Ends a section in front of the grid of the next tube. */
void drawNextGrid (Netlist& n, int nextGrid, int nextCathode, int nextPlate, const NextGrid& next)
{
    n.capacitor (nextGrid, nextPlate, next.capacitance (gridToPlate) + gridToCathode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
}
}

Helena5150Circuit::Helena5150Circuit()
    : lowInput (Triode (TriodeType::ecc83()), v2aGrid.device (TriodeType::ecc83())),
      low2a (Triode (TriodeType::ecc83()), v2bGrid.device (TriodeType::ecc83())),
      low2b (Triode (TriodeType::ecc83()), v3aGrid.device (TriodeType::ecc83())),
      lowTone (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      highInput (Triode (TriodeType::ecc83()), Zeners (16.7), v4aGrid.device (TriodeType::ecc83())),
      high4a (Triode (TriodeType::ecc83()), v4bGrid.device (TriodeType::ecc83())),
      high4b (Triode (TriodeType::ecc83()), v5aGrid.device (TriodeType::ecc83())),
      high5a (Triode (TriodeType::ecc83()), v5bGrid.device (TriodeType::ecc83())),
      high5b (Triode (TriodeType::ecc83())),
      highTone (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      loop (Triode (TriodeType::ecc83())),
      lift (Triode (TriodeType::ecc83()), v8Grid.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 2.0),
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 75.0e-6 },              // mains transformer, C17, C18
                  { 390.0, 0.0, 75.0e-6 },              // R19, C15, C16
                  { 5.0e3, 0.0, 47.0e-6 },              // R14, R17, C39
                  { 5.0e3, 0.0, 47.0e-6 },              // R96, R109, C40
                  { 10.0e3, 0.0, 22.0e-6 } } }, 485.0)  // R95, C36
{
    draw();
}

void Helena5150Circuit::draw()
{
    drawLow();
    drawHigh();
    drawPower();
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void Helena5150Circuit::drawLow()
{
    {
        auto& n = lowInput.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto grid = n.node();
        const auto [cathode, plate] = drawTube (n, high, 100.0e3, 1.5e3, 1.0e-6);       // R34, R51, C29
        n.resistor (in, grid, 10.0e3);                              // R50
        n.capacitor (grid, plate, gridToPlate);

        const auto a = n.node(), topTwo = n.node(), wiperTwo = n.node();
        n.capacitor (plate, a, 750.0e-12);                          // C13
        n.resistor (a, topTwo, 180.0e3);                            // R25
        n.resistor (topTwo, n.ground, 150.0e3);                     // R26
        gainTop[1] = n.resistor (topTwo, wiperTwo, 125.0e3);        // R6
        gainBottom[1] = n.resistor (wiperTwo, n.ground, 125.0e3);

        const auto b = n.node(), c = n.node(), topOne = n.node(), wiperOne = n.node();
        n.capacitor (plate, b, 4.7e-9);                             // C6
        n.capacitor (b, c, 220.0e-12);                              // C11
        n.resistor (c, topOne, 220.0e3);                            // R22
        n.resistor (b, topOne, 330.0e3);                            // R24
        n.resistor (topOne, n.ground, 33.0e3);                      // R23
        gainTop[0] = n.resistor (topOne, wiperOne, 125.0e3);        // R1
        gainBottom[0] = n.resistor (wiperOne, n.ground, 125.0e3);

        const auto joined = n.node(), nextGrid = n.node();
        k2aOne = n.resistor (wiperOne, joined, closed);
        k2aTwo = n.resistor (wiperTwo, joined, opened);
        n.resistor (joined, n.ground, 1.0e6);                       // R52
        n.capacitor (joined, nextGrid, 0.1e-6);                     // C23
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R53

        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v2aGrid);
        n.output (nextGrid);
    }

    {
        auto& n = low2a.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, high, 100.0e3, 1.5e3, 22.0e-6);      // R83, R36, C18
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.01e-6);                        // C35
        k2bTwo = n.resistor (after, n.ground, 330.0e3);             // R35
        n.resistor (after, nextGrid, 390.0e3);                      // R80
        k2bOne = n.resistor (nextGrid, n.ground, 68.0e3);           // R55
        n.resistor (nextGrid, n.ground, 180.0e3);                   // R56
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v2bGrid);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = low2b.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, high, 100.0e3, 1.5e3, 0.0);          // R77, R54
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (high, plate, 270.0e-12);                       // C24
        n.capacitor (plate, after, 3.3e-9);                         // C25
        n.resistor (after, nextGrid, 390.0e3);                      // R84
        n.resistor (nextGrid, n.ground, 180.0e3);                   // R57
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v3aGrid);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = lowTone.net;
        const auto grid = n.input(), high = n.input();
        const auto [cathode, plate] = drawTube (n, high, 100.0e3, 1.5e3, 0.0);          // R85, R37
        const auto divided = n.node(), foot = n.node(), follower = n.node();
        n.resistor (plate, divided, 430.0e3);                       // R59
        n.resistor (divided, foot, 150.0e3);                        // R58
        n.resistor (foot, n.ground, 430.0e3);                       // R60
        n.capacitor (foot, n.ground, 0.22e-6);                      // C30
        n.capacitor (divided, high, gridToPlate);
        n.resistor (follower, n.ground, 100.0e3);                   // R45

        const auto controls = [&] (int from, double slopeOhms, double highFarads)
        {
            Stack s;
            const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middleTop = n.node(), middleWiper = n.node(), volume = n.node();
            n.resistor (from, slope, slopeOhms);
            n.capacitor (from, top, highFarads);
            n.capacitor (slope, bottom, 0.1e-6);
            n.capacitor (slope, middleWiper, 0.022e-6);
            s.highTop = n.resistor (top, wiper, 125.0e3);
            s.highBottom = n.resistor (wiper, bottom, 125.0e3);
            s.low = n.resistor (bottom, middleTop, 125.0e3);
            s.middleTop = n.resistor (middleTop, middleWiper, 12.5e3);
            s.middleBottom = n.resistor (middleWiper, n.ground, 12.5e3);
            s.volumeTop = n.resistor (wiper, volume, 500.0e3);
            s.volumeBottom = n.resistor (volume, n.ground, 500.0e3);
            return std::pair { s, volume };
        };

        const auto before = n.node(), low = n.node(), sent = n.node(), received = n.node();
        const auto one = controls (follower, 100.0e3, 250.0e-12);   // R16, C7, C12, C1, R4, R2, R3, R5
        n.resistor (follower, before, 43.0e3);                      // R38
        n.resistor (before, low, 43.0e3);                           // R17
        n.capacitor (low, n.ground, 0.01e-6);                       // C10
        const auto two = controls (before, 47.0e3, 470.0e-12);      // R18, C8, C14, C2, R9, R7, R8, R10
        stacks[0] = one.first;
        stacks[1] = two.first;

        k3One = n.resistor (one.second, sent, closed);
        k3Two = n.resistor (two.second, sent, opened);
        n.resistor (sent, received, 680.0e3);                       // R157
        n.resistor (received, n.ground, 330.0e3);                   // R156

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (divided, follower);
        n.port (high, follower);
        n.output (received);
        n.output (cathode);
        n.output (plate);
    }
}

void Helena5150Circuit::drawHigh()
{
    {
        auto& n = highInput.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto jack = n.node(), grid = n.node();
        const auto [cathode, plate] = drawTube (n, high, 220.0e3, 1.8e3, 1.0e-6);       // R82, R33, C17
        n.resistor (in, jack, 10.0e3);                              // R47
        n.capacitor (jack, n.ground, 39.0e-12);                     // C22
        n.resistor (jack, grid, 68.0e3);                            // R48
        n.capacitor (grid, plate, gridToPlate);

        const auto damped = n.node(), top = n.node(), wiper = n.node(), held = n.node(), nextGrid = n.node();
        n.capacitor (high, damped, 830.0e-12);                      // C33, C34
        n.resistor (damped, plate, 68.0e3);                         // R81
        n.capacitor (plate, top, 470.0e-12);                        // C16
        n.resistor (top, n.ground, 1.0e6);                          // R28
        gainTop[2] = n.resistor (top, wiper, 500.0e3);              // R11
        gainBottom[2] = n.resistor (wiper, n.ground, 500.0e3);
        n.capacitor (top, wiper, 1.0e-9);                           // C15
        n.resistor (wiper, n.ground, 1.0e6);                        // R29
        n.resistor (wiper, held, 470.0e3);                          // R61
        n.capacitor (held, n.ground, 30.0e-12);                     // inside Z1, Z2 and Q1, an estimate
        n.resistor (held, nextGrid, 10.0e3);                        // R62

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (held, n.ground);                                    // Z1, Z2
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v4aGrid);
        n.output (nextGrid);
    }

    {
        auto& n = high4a.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, high, 100.0e3, 1.8e3, 1.0e-6);       // R87, R39, C19
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 1.0e-9);                         // C32
        n.resistor (after, nextGrid, 470.0e3);                      // R64
        n.resistor (nextGrid, n.ground, 820.0e3);                   // R63
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v4bGrid);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = high4b.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, high, 100.0e3, 18.0e3, 0.0);         // R78, R65
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (high, plate, 1.0e-9);                          // C26
        n.capacitor (plate, after, 0.022e-6);                       // C27
        n.resistor (after, n.ground, 330.0e3);                      // R66
        n.resistor (after, nextGrid, 220.0e3);                      // R67
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v5aGrid);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = high5a.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto [cathode, plate] = drawTube (n, high, 220.0e3, 1.8e3, 1.0e-6);       // R86, R41, C20
        const auto after = n.node(), nextGrid = n.node();
        n.capacitor (plate, after, 0.022e-6);                       // C38
        n.resistor (after, nextGrid, 1.0e6);                        // R69
        n.resistor (nextGrid, n.ground, 100.0e3);                   // R68
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v5bGrid);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = high5b.net;
        const auto grid = n.input(), high = n.input();
        const auto [cathode, plate] = drawTube (n, high, 220.0e3, 2.2e3, 0.0);          // R79, R70
        const auto after = n.node();
        n.capacitor (plate, after, 0.022e-6);                       // C28
        n.resistor (after, n.ground, 1.0e6);                        // R71, as a load. The feedback of V6a holds its far end still
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (plate);
        n.output (cathode);
    }

    {
        auto& n = highTone.net;
        const auto from = n.input(), high = n.input();
        const auto before = n.node(), grid = n.node(), back = n.node();
        const auto [cathode, plate] = drawTube (n, high, 100.0e3, 2.2e3, 0.0);          // R89, R42
        n.capacitor (from, before, 0.022e-6);                       // C28
        n.resistor (before, grid, 1.0e6);                           // R71
        n.resistor (grid, n.ground, 1.0e6);                         // R73
        n.resistor (grid, back, 1.0e6);                             // R72
        n.capacitor (back, plate, 0.022e-6);                        // C37
        n.capacitor (grid, plate, gridToPlate);

        const auto divided = n.node(), foot = n.node(), follower = n.node();
        n.resistor (plate, divided, 560.0e3);                       // R74
        n.resistor (divided, foot, 220.0e3);                        // R75
        n.resistor (foot, n.ground, 330.0e3);                       // R76
        n.capacitor (foot, n.ground, 0.22e-6);                      // C31
        n.capacitor (divided, high, gridToPlate);
        n.resistor (follower, n.ground, 100.0e3);                   // R44

        const auto stack = n.node(), low = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middleTop = n.node(), middleWiper = n.node(),
                   volume = n.node(), received = n.node();
        n.resistor (follower, stack, 43.0e3);                       // R43
        n.resistor (stack, low, 33.0e3);                            // R19
        n.capacitor (low, n.ground, 0.01e-6);                       // C5
        n.resistor (stack, slope, 47.0e3);                          // R20
        n.capacitor (stack, top, 470.0e-12);                        // C9
        n.capacitor (slope, bottom, 0.022e-6);                      // C3
        n.capacitor (slope, middleWiper, 0.022e-6);                 // C4
        auto& s = stacks[2];                                        // R14, R12, R13, R15
        s.highTop = n.resistor (top, wiper, 125.0e3);
        s.highBottom = n.resistor (wiper, bottom, 125.0e3);
        s.low = n.resistor (bottom, middleTop, 500.0e3);
        s.middleTop = n.resistor (middleTop, middleWiper, 12.5e3);
        s.middleBottom = n.resistor (middleWiper, n.ground, 12.5e3);
        s.volumeTop = n.resistor (wiper, volume, 500.0e3);
        s.volumeBottom = n.resistor (volume, n.ground, 500.0e3);
        n.resistor (volume, received, 680.0e3);                     // R157
        n.resistor (received, n.ground, 330.0e3);                   // R156

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (divided, follower);
        n.port (high, follower);
        n.output (received);
    }
}

void Helena5150Circuit::drawPower()
{
    {
        auto& n = loop.net;
        const auto from = n.input(), high = n.input();
        const auto grid = n.node(), cathode = n.node(), foot = n.node(), after = n.node();
        n.capacitor (from, grid, 0.01e-6);                          // C61. R154 carries no current
        n.resistor (grid, foot, 1.0e6);                             // R155
        n.capacitor (grid, high, gridToPlate);
        n.resistor (cathode, foot, 1.5e3);                          // R139
        n.capacitor (cathode, foot, 22.0e-6);                       // C54
        n.resistor (foot, n.ground, 100.0e3);                       // R140
        n.capacitor (cathode, after, 0.68e-6);                      // C53
        n.resistor (after, n.ground, 68.75e3);                      // R160, R153
        n.port (grid, cathode);
        n.port (high, cathode);
        n.output (after);
    }

    {
        auto& n = lift.net;
        const auto from = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto grid = n.node(), after = n.node(), nextGrid = n.node();
        const auto [cathode, plate] = drawTube (n, high, 68.0e3, 3.3e3, 3.3e-9);        // R185, R152, C60
        n.resistor (from, grid, 10.0e3);                            // R158
        n.capacitor (grid, plate, gridToPlate);
        n.capacitor (plate, after, 0.022e-6);                       // C64
        n.resistor (after, tail, 1.0e6);                            // R151
        n.resistor (after, nextGrid, 100.0e3);                      // R150
        n.port (grid, cathode);
        n.port (plate, cathode);
        drawNextGrid (n, nextGrid, nextCathode, nextPlate, v8Grid);
        n.output (nextGrid);
    }

    // Four power tubes put 10 pF at each grid, and 0.6 pF from there to the anode. The bias is set as Fender wants it: 20 mA in each tube.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 4.7e3, 0.0, 0.047e-6, 0.047e-6, 220.0e3, 1.5e3 / 2.0, 47.0e-12 + 17.0e-12, -56.4, fromSpeaker, 1.0e6 });
    {
        auto& n = inverter.section.net;
        const auto feed = n.node(), back = n.node(), wiper = n.node();
        feedbackOhms = n.resistor (inverter.winding, feed, 120.0e3);    // R4, R5 or R6
        n.capacitor (inverter.winding, feed, 6.8e-9);               // C2, C3 or C4
        n.capacitor (feed, back, 220.0e-6);                         // C8
        n.resistor (back, inverter.foot, 39.0e3);                   // R8
        n.capacitor (inverter.foot, wiper, 0.136e-6);               // C1, C5
        presence = n.resistor (wiper, n.ground, 5.0e3);             // R1, R2 or R3
    }

    output.draw (transformer, builtWith, 100.0 / 2.0);              // R134 to R137
    output.addDiodes();                                             // D26, D27
}

void Helena5150Circuit::change (const Controls& c)
{
    knobs = c.channels;
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    pot (lowInput, gainTop[0], gainBottom[0], 250.0e3, audioTaper (knobs[0].gain, 0.3));
    pot (lowInput, gainTop[1], gainBottom[1], 250.0e3, audioTaper (knobs[1].gain, 0.3));
    pot (highInput, gainTop[2], gainBottom[2], 1.0e6, audioTaper (knobs[2].gain, 0.05));

    const auto controls = [&] (auto& section, size_t i, double low)
    {
        const auto& s = stacks[i];
        pot (section, s.highTop, s.highBottom, 250.0e3, knobs[i].high);
        pot (section, s.middleTop, s.middleBottom, 25.0e3, knobs[i].middle);
        pot (section, s.volumeTop, s.volumeBottom, 1.0e6, audioTaper (knobs[i].volume, 0.3));
        section.setOhms (s.low, low);
    };

    controls (lowTone, 0, 250.0e3 * audioTaper (knobs[0].low));
    controls (lowTone, 1, 250.0e3 * audioTaper (knobs[1].low));
    controls (highTone, 2, 1.0e6 * audioTaper (knobs[2].low, 0.05));

    const auto channel = (size_t) juce::jlimit (0, 2, c.channel);
    open = channel == 2 ? 1 : 0;
    if (channel < 2)
        wantedContact = (double) channel;

    inverter.section.setOhms (presence, 10.0e3 * (1.0 - audioTaper (knobs[channel].presence, 0.2)));
    inverter.section.setOhms (feedbackOhms, channel == 0 ? 150.0e3 : 120.0e3);

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

/** Moves the relays between One and Two: 0 is One, 1 is Two. */
void Helena5150Circuit::setContact (double two)
{
    contact = two;
    const auto ohms = [] (double on) { return opened * std::pow (closed / opened, on); };
    lowInput.setOhms (k2aOne, ohms (1.0 - two));
    lowInput.setOhms (k2aTwo, ohms (two));
    low2a.setOhms (k2bOne, 68.0e3 + ohms (1.0 - two));
    low2a.setOhms (k2bTwo, 330.0e3 + ohms (two));
    lowTone.setOhms (k3One, ohms (1.0 - two));
    lowTone.setOhms (k3Two, ohms (two));
}

void Helena5150Circuit::setControls (const Controls& c)
{
    change (c);
    lowInput.refresh();
    lowTone.refresh();
    highInput.refresh();
    highTone.refresh();
    inverter.section.refresh();
    output.section.refresh();
}

Supply<5>::Volts Helena5150Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), inverter.current(),
             lowTone.portCurrent (1) + lowTone.portCurrent (3) + high5a.portCurrent (1) + high5b.portCurrent (1) + highTone.portCurrent (1) + highTone.portCurrent (3) + loop.portCurrent (1) + lift.portCurrent (1),
             lowInput.portCurrent (1) + low2a.portCurrent (1) + low2b.portCurrent (1) + highInput.portCurrent (1) + high4a.portCurrent (1) + high4b.portCurrent (1) };
}

void Helena5150Circuit::setTolerance (double signal, double power)
{
    forAll ([&] (auto& section) { section.tolerance = signal; });
    lowInput.tolerance = highInput.tolerance = 0.25 * signal;       // their signals are the smallest
    output.section.tolerance = power;
}

void Helena5150Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    change (c);
    setContact (wantedContact);
    contactStep = contactInterval / (0.01 * rate);
    doorStep = 1.0 / (0.01 * rate);
    awakeFor = (int) (0.3 * rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto g2a = zero, g2b = zero, g3a = zero, g4a = zero, g4b = zero, g5a = zero, g5b = zero, g8 = Pair (33.0);
    const Tube usual { Pair (1.5), Pair (200.0) };
    now = { usual, usual, usual, usual, usual, usual, usual, { Pair (35.0), Pair (230.0) }, g8, zero };
    Supply<5>::Volts draws { Pair (0.08), Pair (0.01), Pair (3.0e-3), Pair (10.0e-3), Pair (5.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        g2a = lowInput.prepare (rate, { zero, v[early], v2aGrid.cathode (g2a, now.v2a.cathode), v2aGrid.plate (g2a, now.v2a.plate) })[0];
        const auto after2a = low2a.prepare (rate, { g2a, v[early], v2bGrid.cathode (g2b, now.v2b.cathode), v2bGrid.plate (g2b, now.v2b.plate) });
        g2b = after2a[0];
        const auto after2b = low2b.prepare (rate, { g2b, v[early], v3aGrid.cathode (g3a, now.v3a.cathode), v3aGrid.plate (g3a, now.v3a.plate) });
        g3a = after2b[0];
        const auto after3 = lowTone.prepare (rate, { g3a, v[middle] });

        g4a = highInput.prepare (rate, { zero, v[early], v4aGrid.cathode (g4a, now.v4a.cathode), v4aGrid.plate (g4a, now.v4a.plate) })[0];
        const auto after4a = high4a.prepare (rate, { g4a, v[early], v4bGrid.cathode (g4b, now.v4b.cathode), v4bGrid.plate (g4b, now.v4b.plate) });
        g4b = after4a[0];
        const auto after4b = high4b.prepare (rate, { g4b, v[early], v5aGrid.cathode (g5a, now.v5a.cathode), v5aGrid.plate (g5a, now.v5a.plate) });
        g5a = after4b[0];
        const auto after5a = high5a.prepare (rate, { g5a, v[middle], v5bGrid.cathode (g5b, now.v5b.cathode), v5bGrid.plate (g5b, now.v5b.plate) });
        g5b = after5a[0];
        const auto after5b = high5b.prepare (rate, { g5b, v[middle] });
        highTone.prepare (rate, { after5b[0], v[middle] });

        const auto sent = loop.prepare (rate, { zero, v[middle] })[0];
        const auto after7 = lift.prepare (rate, { sent, v[middle], v8Grid.cathode (g8, now.v8.cathode), v8Grid.plate (g8, now.v8.plate), now.v8Tail });
        g8 = inverter.findGrid (rate, { g8, v[late], zero, zero }, now.v8Tail - after7[0]);
        const auto after8 = inverter.section.prepare (rate, { g8, v[late], zero, zero });
        output.prepare (rate, after8[inverter.upper], after8[inverter.lower], v[anodes], v[screens]);

        now = { { after2a[1], after2a[2] }, { after2b[1], after2b[2] }, { after3[1], after3[2] }, { after4a[1], after4a[2] }, { after4b[1], after4b[2] },
                { after5a[1], after5a[2] }, { after5b[1], after5b[0] }, { after8[inverter.cathode], after8[inverter.plate] }, after8[inverter.tail], zero };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    const auto seen = [] (const NextGrid& n, Pair grid, Tube t) { return Tube { n.cathode (grid, t.cathode), n.plate (grid, t.plate) }; };
    resting = { seen (v2aGrid, g2a, now.v2a), seen (v2bGrid, g2b, now.v2b), seen (v3aGrid, g3a, now.v3a), seen (v4aGrid, g4a, now.v4a), seen (v4bGrid, g4b, now.v4b),
                seen (v5aGrid, g5a, now.v5a), seen (v5bGrid, g5b, now.v5b), seen (v8Grid, g8, now.v8), now.v8Tail, zero };
    reset (c);
}

void Helena5150Circuit::reset (const Controls& c)
{
    change (c);
    setContact (wantedContact);
    untilContact = 0;
    for (size_t i = 0; i < doors.size(); ++i)
        doors[i] = { i == open ? 1.0 : 0.0, i == open ? awakeFor : 0 };

    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    now = resting;
}

Pair Helena5150Circuit::processLow (Pair in)
{
    const auto& v = supply.volts;
    const auto g2a = lowInput.process ({ in, v[early], now.v2a.cathode, now.v2a.plate })[0];
    const auto after2a = low2a.process ({ g2a, v[early], now.v2b.cathode, now.v2b.plate });
    const auto after2b = low2b.process ({ after2a[0], v[early], now.v3a.cathode, now.v3a.plate });
    const auto after3 = lowTone.process ({ after2b[0], v[middle] });
    now.v2a = { v2aGrid.cathode (g2a, after2a[1]), v2aGrid.plate (g2a, after2a[2]) };
    now.v2b = { v2bGrid.cathode (after2a[0], after2b[1]), v2bGrid.plate (after2a[0], after2b[2]) };
    now.v3a = { v3aGrid.cathode (after2b[0], after3[1]), v3aGrid.plate (after2b[0], after3[2]) };
    return after3[0];
}

Pair Helena5150Circuit::processHigh (Pair in)
{
    const auto& v = supply.volts;
    const auto g4a = highInput.process ({ in, v[early], now.v4a.cathode, now.v4a.plate })[0];
    const auto after4a = high4a.process ({ g4a, v[early], now.v4b.cathode, now.v4b.plate });
    const auto after4b = high4b.process ({ after4a[0], v[early], now.v5a.cathode, now.v5a.plate });
    const auto after5a = high5a.process ({ after4b[0], v[middle], now.v5b.cathode, now.v5b.plate });
    const auto after5b = high5b.process ({ after5a[0], v[middle] });
    now.v4a = { v4aGrid.cathode (g4a, after4a[1]), v4aGrid.plate (g4a, after4a[2]) };
    now.v4b = { v4bGrid.cathode (after4a[0], after4b[1]), v4bGrid.plate (after4a[0], after4b[2]) };
    now.v5a = { v5aGrid.cathode (after4b[0], after5a[1]), v5aGrid.plate (after4b[0], after5a[2]) };
    now.v5b = { v5bGrid.cathode (after5a[0], after5b[1]), v5bGrid.plate (after5a[0], after5b[0]) };
    return highTone.process ({ after5b[0], v[middle] })[0];
}

/** Tubes that are not solved for a while rest, and draw the current of that. It also counts for the supply of the others. */
void Helena5150Circuit::sleep (size_t door)
{
    const auto rest = [] (auto& section) { section.reset(); };

    if (door == 0)
    {
        forLow (rest);
        now.v2a = resting.v2a;
        now.v2b = resting.v2b;
        now.v3a = resting.v3a;
    }
    else
    {
        forHigh (rest);
        now.v4a = resting.v4a;
        now.v4b = resting.v4b;
        now.v5a = resting.v5a;
        now.v5b = resting.v5b;
    }
}

Pair Helena5150Circuit::process (Pair in)
{
    if (! juce::exactlyEqual (contact, wantedContact) && untilContact-- <= 0)
    {
        untilContact = contactInterval - 1;
        setContact (juce::jlimit (0.0, 1.0, contact + (wantedContact > contact ? contactStep : -contactStep)));
        lowInput.refresh();
        low2a.refresh();
        lowTone.refresh();
    }

    auto received = Pair (0.0);
    for (size_t i = 0; i < doors.size(); ++i)
    {
        auto& d = doors[i];

        if (i == open)
        {
            d.level = juce::jmin (1.0, d.level + doorStep);
            d.stillAwake = awakeFor;
        }
        else if (d.stillAwake > 0)
        {
            d.level = juce::jmax (0.0, d.level - doorStep);
            if (--d.stillAwake <= 0)
                sleep (i);
        }

        if (d.stillAwake > 0)
            received = received + (i == 0 ? processLow (in) : processHigh (in)) * Pair (d.level);
    }

    const auto& v = supply.volts;
    const auto sent = loop.process ({ received, v[middle] })[0];
    const auto g8 = lift.process ({ sent, v[middle], now.v8.cathode, now.v8.plate, now.v8Tail })[0];
    const auto after8 = inverter.section.process ({ g8, v[late], now.feedback, Pair (0.0) });
    output.process (after8[inverter.upper], after8[inverter.lower], v[anodes], v[screens]);
    now.v8 = { v8Grid.cathode (g8, after8[inverter.cathode]), v8Grid.plate (g8, after8[inverter.plate]) };
    now.v8Tail = after8[inverter.tail];
    now.feedback = fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), after8[inverter.upper], after8[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Helena5150Circuit::Rest Helena5150Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
