#include "Ervilha5150Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 8.0;                             // ohms
constexpr double closed = 1.0, open = 1.0e9;
constexpr int contactInterval = 64;                                 // steps between two updates of them

/** The cathode of V2a follows its grid closely, because of the 39 kilohms below it. */
constexpr NextGrid v1b { 0.0, 50.0 }, v2a { 0.9, 2.0 }, v2b { 0.0, 45.0 }, v5b { 0.6, 40.0 }, v4 { 0.5, 25.0 };
constexpr Feedback fromSpeaker { -0.8 };

/** 2100 ohms after a replacement that is on sale for this amp. Everything else is that of a Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2100.0, 10.93, 9.85e-3, 39.4, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };
}

Ervilha5150Circuit::Ervilha5150Circuit()
    : first (Triode (TriodeType::ecc83()), v1b.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), v2a.device (TriodeType::ecc83())),
      third (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      fourth (Triode (TriodeType::ecc83()), v5b.device (TriodeType::ecc83())),
      fifth (Triode (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      last (Triode (TriodeType::ecc83()), v4.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 2.0),
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 165.0e-6 },             // mains transformer, C34, C38
                  { 400.0, 0.0, 50.0e-6 },              // R210, C35, C39
                  { 4.0e3, 0.0, 47.0e-6 },              // R59, C36
                  { 22.0e3, 0.0, 22.0e-6 },             // R60, C37
                  { 10.0e3, 0.0, 22.0e-6 } } }, 481.0)  // R61, C33
{
    draw();
}

void Ervilha5150Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto jack = n.node(), bias = n.node(), grid = n.node(), cathode = n.node(), plate = n.node(), split = n.node();
        n.resistor (in, jack, 11.0e3);                              // R27, R30
        n.capacitor (jack, n.ground, 39.0e-12);                     // C20
        n.capacitor (jack, bias, 0.1e-6);                           // C15
        n.resistor (bias, n.ground, 1.0e6);                         // R25
        n.resistor (bias, grid, 68.0e3);                            // R22
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (high, plate, 220.0e3);                          // R2
        n.resistor (cathode, n.ground, 1.82e3);                     // R12
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C3
        n.capacitor (plate, split, 0.022e-6);                       // C6

        const auto leadIn = n.node(), leadWiper = n.node(), nextStopper = n.node(), nextGrid = n.node();
        n.resistor (split, leadIn, 470.0e3);                        // R29
        n.capacitor (split, leadIn, 2.2e-9);                        // C17
        n.resistor (leadIn, n.ground, 1.0e6);                       // R41
        leadTop = n.resistor (leadIn, leadWiper, 500.0e3);          // VR2
        leadBottom = n.resistor (leadWiper, n.ground, 500.0e3);
        n.capacitor (leadIn, leadWiper, 1.0e-9);                    // C19
        n.resistor (leadIn, leadWiper, 1.0e6);                      // R40

        const auto clean = n.node(), crunch = n.node(), before = n.node(), behind = n.node(), top = n.node(), wiper = n.node(), foot = n.node();
        k4aClean = n.resistor (split, clean, closed);
        k4aCrunch = n.resistor (split, crunch, open);
        n.resistor (clean, before, 470.0e3);                        // R19
        n.capacitor (clean, before, 270.0e-12);                     // C51
        n.resistor (crunch, before, 2.2e6);                         // R43
        n.capacitor (crunch, before, 470.0e-12);                    // C13
        n.resistor (before, top, 1.0e6);                            // R21
        n.capacitor (before, behind, 470.0e-12);                    // C10
        n.resistor (behind, top, 2.2e6);                            // R75
        s1c = n.resistor (behind, top, open);
        k4b = n.resistor (top, foot, 39.0e3);                       // R23
        n.capacitor (foot, n.ground, 0.1e-6);                       // C63
        rhythmTop = n.resistor (top, wiper, 500.0e3);               // VR1
        rhythmBottom = n.resistor (wiper, n.ground, 500.0e3);
        n.capacitor (top, wiper, 180.0e-12);                        // C27

        k2aRhythm = n.resistor (wiper, nextStopper, closed);
        k2aLead = n.resistor (leadWiper, nextStopper, open);
        n.resistor (nextStopper, nextGrid, 470.0e3);                // R82
        n.capacitor (nextGrid, nextPlate, v1b.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), nextGrid = n.node(), foot = n.node();
        n.resistor (high, plate, 100.0e3);                          // R3
        n.resistor (cathode, n.ground, 1.82e3);                     // R17
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C4
        n.capacitor (cathode, foot, 22.0e-6);                       // C26
        k1a = n.resistor (foot, n.ground, closed);                  // R18
        n.capacitor (plate, after, 0.022e-6);                       // C2
        n.resistor (after, nextGrid, 470.0e3);                      // R6
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R9
        k1b = n.resistor (nextGrid, n.ground, 220.0e3);             // R20
        n.capacitor (nextGrid, nextPlate, v2a.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = third.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R1
        n.resistor (cathode, n.ground, 39.0e3);                     // R15
        n.capacitor (plate, after, 0.022e-6);                       // C1
        n.capacitor (after, n.ground, 1.0e-9);                      // C48
        n.resistor (after, n.ground, 330.0e3);                      // R11
        n.resistor (after, nextGrid, 220.0e3);                      // R7
        n.capacitor (nextGrid, nextPlate, v2b.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = fourth.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), before = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 220.0e3);                          // R4
        n.resistor (cathode, n.ground, 1.82e3);                     // R13
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C5
        n.resistor (plate, before, 1.0e6);                          // R32
        n.capacitor (before, nextGrid, 0.022e-6);                   // C57
        n.resistor (nextGrid, n.ground, 100.0e3);                   // R101
        n.capacitor (nextGrid, nextPlate, v5b.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = fifth.net;
        const auto grid = n.input(), high = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node();
        n.resistor (high, plate, 220.0e3);                          // R96
        n.resistor (cathode, n.ground, 2.2e3);                      // R102
        n.resistor (plate, after, 1.0e6);                           // R87, as a load. The feedback of V5a holds its far end still
        n.capacitor (after, n.ground, 0.022e-6);                    // C56
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (plate);
        n.output (cathode);
    }

    {
        auto& n = tone.net;
        const auto from = n.input(), high = n.input();
        const auto before = n.node(), grid = n.node(), cathode = n.node(), plate = n.node(), after = n.node();
        n.resistor (from, before, 1.0e6);                           // R87
        n.capacitor (before, grid, 0.022e-6);                       // C56
        n.resistor (grid, n.ground, 1.0e6);                         // R91
        n.resistor (grid, after, 1.0e6);                            // R88
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (high, plate, 100.0e3);                          // R86
        n.resistor (cathode, n.ground, 2.2e3);                      // R93
        n.capacitor (plate, after, 0.022e-6);                       // C58

        const auto stack = n.node(), foot = n.node(), slope = n.node(), top = n.node(), wiper = n.node(), bottom = n.node(), middleTopNode = n.node(), middleWiper = n.node();
        n.resistor (after, stack, 470.0e3);                         // R89
        n.capacitor (stack, foot, 0.01e-6);                         // C59
        n.resistor (foot, n.ground, 47.0e3);                        // R94
        n.resistor (stack, n.ground, 33.0e3);                       // R24
        n.resistor (stack, slope, 47.0e3);                          // R28
        n.capacitor (stack, top, 570.0e-12);                        // C14, C60
        n.capacitor (slope, bottom, 0.022e-6);                      // C18
        n.capacitor (slope, middleWiper, 0.022e-6);                 // C21
        highTop = n.resistor (top, wiper, 125.0e3);                 // VR5
        highBottom = n.resistor (wiper, bottom, 125.0e3);
        lowOhms = n.resistor (bottom, middleTopNode, 500.0e3);      // VR3
        middleTop = n.resistor (middleTopNode, middleWiper, 25.0e3);    // VR4
        middleBottom = n.resistor (middleWiper, n.ground, 25.0e3);
        n.resistor (middleTopNode, n.ground, 47.0e3);               // R95

        const auto joined = n.node(), followerGrid = n.node(), sent = n.node(), below = n.node(), loop = n.node();
        const std::array<int, 2> posts { n.node(), n.node() };
        for (size_t i = 0; i < posts.size(); ++i)                   // VR6, VR7
        {
            postTop[i] = n.resistor (wiper, posts[i], 500.0e3);
            postBottom[i] = n.resistor (posts[i], n.ground, 500.0e3);
        }

        k2bRhythm = n.resistor (posts[0], joined, closed);
        k2bLead = n.resistor (posts[1], joined, open);
        n.resistor (joined, n.ground, 2.2e6);                       // R81
        n.capacitor (joined, followerGrid, 0.022e-6);               // C52
        n.resistor (followerGrid, below, 1.0e6);                    // R79
        n.resistor (sent, below, 1.0e3);                            // R80
        n.resistor (below, n.ground, 100.0e3);                      // R16
        n.capacitor (followerGrid, high, gridToPlate);
        n.capacitor (sent, loop, 0.33e-6);                          // C53, and all resistors behind it as a load
        n.resistor (loop, n.ground, 39.3e3);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (followerGrid, sent);
        n.port (high, sent);
        n.output (sent);
    }

    {
        auto& n = last.net;
        const auto sent = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto send = n.node(), received = n.node(), grid = n.node(), cathode = n.node(), plate = n.node(), after = n.node(), jack = n.node(), nextGrid = n.node();
        n.capacitor (sent, send, 0.33e-6);                          // C53
        n.resistor (send, n.ground, 100.0e3);                       // R103
        n.capacitor (send, received, 0.33e-6);                      // C65
        n.resistor (received, n.ground, 68.75e3);                   // R33, R85
        n.capacitor (received, grid, 0.047e-6);                     // C11
        n.resistor (grid, n.ground, 1.0e6);                         // R26
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (high, plate, 68.0e3);                           // R5
        n.resistor (cathode, n.ground, 3.3e3);                      // R14
        n.capacitor (cathode, n.ground, 4.7e-9);                    // C61
        n.capacitor (plate, after, 0.022e-6);                       // C49
        n.capacitor (after, jack, 0.1e-6);                          // C66
        n.resistor (jack, n.ground, 1.1e6);                         // R104, R100
        n.resistor (after, tail, 1.0e6);                            // R50
        n.resistor (after, nextGrid, 100.0e3);                      // R48
        n.capacitor (nextGrid, nextPlate, v4.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    // C201 and C202 lead from each side to ground, which for a push-pull signal is half of one of them between the sides. Four
    // power tubes add 10 pF at each grid, and 0.6 pF from there to the anode. The bias is an estimate, see the docs.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 4.7e3, 0.0, 0.047e-6, 0.047e-6, 220.0e3, 2.2e3 / 2.0, 50.0e-12 + 17.0e-12, -53.5, fromSpeaker, 1.0e6 });
    {
        auto& n = inverter.section.net;
        const auto back = n.node(), feed = n.node(), wiper = n.node();
        n.capacitor (inverter.foot, back, 22.0e-6);                 // C30
        n.resistor (inverter.winding, feed, 39.0e3);                // R56
        n.capacitor (feed, back, 6.8e-9);                           // C12
        resonance = n.resistor (feed, back, 500.0e3);               // VR8
        n.capacitor (back, wiper, 0.133e-6);                        // C8, C62
        presence = n.resistor (wiper, n.ground, 5.0e3);             // VR9
    }

    forAll ([] (auto& section) { section.highVoltage = true; });
    output.draw (transformer, builtWith, 100.0 / 2.0);              // R203, R205, R207, R209
    output.addDiodes();                                             // CR200, CR201
}

void Ervilha5150Circuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    pot (first, rhythmTop, rhythmBottom, 1.0e6, audioTaper (c.rhythm, 0.05));
    pot (first, leadTop, leadBottom, 1.0e6, audioTaper (c.lead, 0.05));
    pot (tone, highTop, highBottom, 250.0e3, c.high);
    pot (tone, middleTop, middleBottom, 50.0e3, c.middle);
    tone.setOhms (lowOhms, 1.0e6 * audioTaper (c.low));
    pot (tone, postTop[0], postBottom[0], 1.0e6, audioTaper (c.rhythmPost));
    pot (tone, postTop[1], postBottom[1], 1.0e6, audioTaper (c.leadPost));
    inverter.section.setOhms (resonance, 1.0e6 * audioTaper (c.resonance, 0.05));
    inverter.section.setOhms (presence, 10.0e3 * (1.0 - audioTaper (c.presence)));

    contacts[leadRelay].wanted = c.leadChannel ? 1.0 : 0.0;
    contacts[crunchRelay].wanted = c.crunch ? 1.0 : 0.0;
    contacts[brightSwitch].wanted = c.bright ? 1.0 : 0.0;

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Ervilha5150Circuit::setSwitches()
{
    const auto ohms = [] (double on) { return open * std::pow (closed / open, on); };
    const auto lead = contacts[leadRelay].now, crunch = contacts[crunchRelay].now;

    first.setOhms (k2aRhythm, ohms (1.0 - lead));
    first.setOhms (k2aLead, ohms (lead));
    first.setOhms (k4aClean, ohms (1.0 - crunch));
    first.setOhms (k4aCrunch, ohms (crunch));
    first.setOhms (k4b, 39.0e3 + ohms (1.0 - crunch));
    first.setOhms (s1c, ohms (contacts[brightSwitch].now));
    second.setOhms (k1a, 47.0e3 * std::pow (closed / 47.0e3, 1.0 - lead));
    second.setOhms (k1b, 220.0e3 + ohms (1.0 - lead));
    tone.setOhms (k2bRhythm, ohms (1.0 - lead));
    tone.setOhms (k2bLead, ohms (lead));
}

void Ervilha5150Circuit::setControls (const Controls& c)
{
    change (c);
    first.refresh();
    tone.refresh();
    inverter.section.refresh();
    output.section.refresh();
}

Supply<5>::Volts Ervilha5150Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(), inverter.current(),
             fourth.portCurrent (1) + fifth.portCurrent (1) + tone.portCurrent (1) + tone.portCurrent (3) + last.portCurrent (1),
             first.portCurrent (1) + second.portCurrent (1) + third.portCurrent (1) };
}

void Ervilha5150Circuit::setTolerance (double signal, double power)
{
    forAll ([&] (auto& section) { section.tolerance = signal; });
    first.tolerance = 0.25 * signal;                    // its signals are the smallest
    output.section.tolerance = power;
}

void Ervilha5150Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    change (c);
    for (auto& k : contacts)
        k.now = k.wanted;

    setSwitches();
    contactStep = contactInterval / (0.01 * rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto grid1 = zero, grid2a = zero, grid2b = zero, grid5 = zero, grid4 = Pair (33.0);
    now = { Pair (1.5), Pair (200.0), Pair (2.5), Pair (260.0), Pair (1.2), Pair (150.0), Pair (1.5), Pair (150.0), Pair (35.0), Pair (230.0), grid4, zero };
    Supply<5>::Volts draws { Pair (0.1), Pair (0.01), Pair (2.5e-3), Pair (5.0e-3), Pair (2.0e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        grid1 = first.prepare (rate, { zero, v[early], v1b.cathode (grid1, now.v1Cathode), v1b.plate (grid1, now.v1Plate) })[0];
        const auto afterV1 = second.prepare (rate, { grid1, v[early], v2a.cathode (grid2a, now.v2aCathode), v2a.plate (grid2a, now.v2aPlate) });
        grid2a = afterV1[0];
        const auto afterV2a = third.prepare (rate, { grid2a, v[early], v2b.cathode (grid2b, now.v2bCathode), v2b.plate (grid2b, now.v2bPlate) });
        grid2b = afterV2a[0];
        const auto afterV2b = fourth.prepare (rate, { grid2b, v[middle], v5b.cathode (grid5, now.v5Cathode), v5b.plate (grid5, now.v5Plate) });
        grid5 = afterV2b[0];
        const auto afterV5b = fifth.prepare (rate, { grid5, v[middle] });
        const auto sent = tone.prepare (rate, { afterV5b[0], v[middle] })[0];
        const auto afterV3 = last.prepare (rate, { sent, v[middle], v4.cathode (grid4, now.v4Cathode), v4.plate (grid4, now.v4Plate), now.v4Tail });

        grid4 = inverter.findGrid (rate, { grid4, v[late], zero, zero }, now.v4Tail - afterV3[0]);
        const auto afterV4 = inverter.section.prepare (rate, { grid4, v[late], zero, zero });
        output.prepare (rate, afterV4[inverter.upper], afterV4[inverter.lower], v[anodes], v[screens]);

        now = { afterV1[1], afterV1[2], afterV2a[1], afterV2a[2], afterV2b[1], afterV2b[2], afterV5b[1], afterV5b[0],
                afterV4[inverter.cathode], afterV4[inverter.plate], afterV4[inverter.tail], zero };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = { v1b.cathode (grid1, now.v1Cathode), v1b.plate (grid1, now.v1Plate), v2a.cathode (grid2a, now.v2aCathode), v2a.plate (grid2a, now.v2aPlate),
                v2b.cathode (grid2b, now.v2bCathode), v2b.plate (grid2b, now.v2bPlate), v5b.cathode (grid5, now.v5Cathode), v5b.plate (grid5, now.v5Plate),
                v4.cathode (grid4, now.v4Cathode), v4.plate (grid4, now.v4Plate), now.v4Tail, zero };
    reset (c);
}

void Ervilha5150Circuit::reset (const Controls& c)
{
    change (c);
    for (auto& k : contacts)
        k.now = k.wanted;

    setSwitches();
    untilContacts = 0;
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    now = resting;
}

Pair Ervilha5150Circuit::process (Pair in)
{
    const auto moving = std::any_of (contacts.begin(), contacts.end(), [] (const Contacts& k) { return ! juce::exactlyEqual (k.now, k.wanted); });

    if (moving && untilContacts-- <= 0)
    {
        untilContacts = contactInterval - 1;
        for (auto& k : contacts)
            k.now = k.wanted > k.now ? juce::jmin (k.wanted, k.now + contactStep) : juce::jmax (k.wanted, k.now - contactStep);

        setSwitches();
        first.refresh();
        second.refresh();
        tone.refresh();
    }

    const auto& v = supply.volts;
    const auto grid1 = first.process ({ in, v[early], now.v1Cathode, now.v1Plate })[0];
    const auto afterV1 = second.process ({ grid1, v[early], now.v2aCathode, now.v2aPlate });
    const auto afterV2a = third.process ({ afterV1[0], v[early], now.v2bCathode, now.v2bPlate });
    const auto afterV2b = fourth.process ({ afterV2a[0], v[middle], now.v5Cathode, now.v5Plate });
    const auto afterV5b = fifth.process ({ afterV2b[0], v[middle] });
    const auto sent = tone.process ({ afterV5b[0], v[middle] })[0];
    const auto grid4 = last.process ({ sent, v[middle], now.v4Cathode, now.v4Plate, now.v4Tail })[0];
    const auto afterV4 = inverter.section.process ({ grid4, v[late], now.feedback, Pair (0.0) });
    output.process (afterV4[inverter.upper], afterV4[inverter.lower], v[anodes], v[screens]);

    now.v1Cathode = v1b.cathode (grid1, afterV1[1]);
    now.v1Plate = v1b.plate (grid1, afterV1[2]);
    now.v2aCathode = v2a.cathode (afterV1[0], afterV2a[1]);
    now.v2aPlate = v2a.plate (afterV1[0], afterV2a[2]);
    now.v2bCathode = v2b.cathode (afterV2a[0], afterV2b[1]);
    now.v2bPlate = v2b.plate (afterV2a[0], afterV2b[2]);
    now.v5Cathode = v5b.cathode (afterV2b[0], afterV5b[1]);
    now.v5Plate = v5b.plate (afterV2b[0], afterV5b[0]);
    now.v4Cathode = v4.cathode (grid4, afterV4[inverter.cathode]);
    now.v4Plate = v4.plate (grid4, afterV4[inverter.plate]);
    now.v4Tail = afterV4[inverter.tail];
    now.feedback = fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), afterV4[inverter.upper], afterV4[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Ervilha5150Circuit::Rest Ervilha5150Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
