#include "Solnado100Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside an ECC83, the rest is socket and wiring
constexpr double feedbackWinding = 4.0;                             // ohms
constexpr double open = 1.0e9;

/** The cathode of V2b follows its grid closely, because of the 39 kilohms below it. C9 shorts its plate far above the music. */
constexpr NextGrid v1a { 0.58, 25.0 }, v2a { 0.0, 55.0 }, v2b { 0.9, 1.5 }, v3b { 0.0, 60.0 }, v5 { 0.5, 25.0 };
constexpr Feedback fromSpeaker { -0.5 };

/** Vactec VTL5C1: the light resistor of an optocoupler, lit and dark. */
constexpr double lit = 250.0, dark = 50.0e6;
constexpr int channelInterval = 64;                                 // steps between two updates of them

/** 2200 ohms, no other data for the original. Everything else is that of a Hammond 1750U, scaled. The capacitance is an estimate. */
constexpr OutputTransformer transformer { 2200.0, 11.45, 10.3e-3, 41.3, 0.320, 16.0, 2.0e-9 };

/** A cabinet with four Celestion Vintage 30, 16 ohms. */
constexpr SpeakerLoad builtWith { 16.0, 12.9, 0.4e-3, 0.9e-3, 25.0, 120.0, 85.0, 6.0 };
}

Solnado100Circuit::Solnado100Circuit()
    : first (Triode (TriodeType::ecc83()), v1a.device (TriodeType::ecc83()), v2a.device (TriodeType::ecc83())),
      normal (Triode (TriodeType::ecc83())),
      gain (Triode (TriodeType::ecc83()), v2b.device (TriodeType::ecc83())),
      mix (Triode (TriodeType::ecc83()), v3b.device (TriodeType::ecc83())),
      send (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83())),
      tone (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v5.device (TriodeType::ecc83())),
      inverter (TriodeType::ecc83(), PentodeType::tube6L6GC(), 2.0),
      output (PentodeType::tube6L6GC(), 2.0),
      supply ({ { { 100.0, 0.0, 200.0e-6 },             // mains transformer, C30 to C33
                  { 40.0, 5.0, 100.0e-6 },              // T3, C34, C35
                  { 10.0e3, 0.0, 40.0e-6 },             // R60, C36
                  { 15.0e3, 0.0, 10.0e-6 },             // R61, C37
                  { 15.0e3, 0.0, 10.0e-6, 2 } } }, 497.0)   // R62, C38
{
    draw();
}

void Solnado100Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), cathodeA = n.input(), plateA = n.input(), cathode2 = n.input(), plate2 = n.input();
        const auto grid = n.node(), cathode = n.node(), plate = n.node(), split = n.node();
        n.resistor (in, grid, 68.0e3);                              // R2
        n.capacitor (grid, plate, gridToPlate);
        n.resistor (high, plate, 220.0e3);                          // R4
        n.resistor (cathode, n.ground, 1.8e3);                      // R3
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C1
        n.capacitor (plate, split, 0.02e-6);                        // C2

        const auto before = n.node(), top = n.node(), gridA = n.node(), behind = n.node();
        cleanSeries = n.resistor (split, before, 470.0e3);          // R6
        n.resistor (before, top, 470.0e3);                          // R10
        n.capacitor (before, behind, 470.0e-12);                    // C5
        brightSwitch = n.resistor (behind, top, open);              // S2
        cleanFoot = n.resistor (top, n.ground, 39.0e3);             // R7
        normalTop = n.resistor (top, gridA, 250.0e3);               // P2
        normalBottom = n.resistor (gridA, n.ground, 250.0e3);
        n.capacitor (gridA, plateA, v1a.capacitance (gridToPlate) + gridToCathode);

        const auto leadIn = n.node(), wiper = n.node(), grid2 = n.node();
        n.resistor (split, leadIn, 470.0e3);                        // R5
        n.capacitor (split, leadIn, 2.0e-9);                        // C3
        leadTop = n.resistor (leadIn, wiper, 250.0e3);              // P1
        leadBottom = n.resistor (wiper, n.ground, 250.0e3);
        n.capacitor (leadIn, wiper, 1.0e-9);                        // C100
        n.resistor (wiper, grid2, 470.0e3);                         // R8
        n.capacitor (grid2, plate2, v2a.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (gridA, cathodeA, gridA, n.ground);
        n.port (grid2, cathode2, grid2, n.ground);
        n.output (gridA);
        n.output (grid2);
    }

    {
        auto& n = normal.net;
        const auto grid = n.input(), high = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node();
        n.resistor (high, plate, 100.0e3);                          // R15
        n.resistor (cathode, n.ground, 2.2e3);                      // R16
        n.capacitor (plate, after, 0.02e-6);                        // C7

        // A copy of what follows, as a load. The real one is in the section of V2b.
        const auto mixed = n.node(), nextGrid = n.node();
        n.resistor (after, mixed, 2.2e6);                           // R17
        n.capacitor (after, mixed, 120.0e-12);                      // C8
        n.resistor (mixed, n.supply (-0.026), 330.0e3);             // R18, and what the grid current of V3b drops there
        n.resistor (mixed, nextGrid, 220.0e3);                      // R21
        n.capacitor (nextGrid, n.ground, v3b.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.output (after);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = gain.net;
        const auto grid = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R11
        n.resistor (cathode, n.ground, 1.8e3);                      // R9
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C4
        n.capacitor (plate, after, 0.02e-6);                        // C6
        n.resistor (after, nextGrid, 470.0e3);                      // R12
        n.resistor (nextGrid, n.ground, 1.0e6);                     // R13
        vr1 = n.resistor (nextGrid, n.ground, dark);
        n.capacitor (nextGrid, nextPlate, v2b.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = mix.net;
        const auto grid = n.input(), high = n.input(), fromNormal = n.input(), nextCathode = n.input(), nextPlate = n.input();
        const auto cathode = n.node(), plate = n.node(), after = n.node(), mixed = n.node(), nextGrid = n.node();
        n.resistor (high, plate, 100.0e3);                          // R19
        n.capacitor (high, plate, 1.0e-9);                          // C9
        n.resistor (cathode, n.ground, 39.0e3);                     // R14
        n.capacitor (plate, after, 0.02e-6);                        // C10
        n.resistor (after, n.ground, 2.2e6);                        // R20
        vr2 = n.resistor (after, mixed, lit);
        n.resistor (mixed, n.ground, 330.0e3);                      // R18
        const auto from = n.node();
        otherPlate = n.resistor (fromNormal, from, 1.0);
        n.resistor (from, mixed, 2.2e6);                            // R17
        n.capacitor (from, mixed, 120.0e-12);                       // C8
        n.resistor (mixed, nextGrid, 220.0e3);                      // R21
        n.capacitor (nextGrid, nextPlate, v3b.capacitance (gridToPlate) + gridToCathode);
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = send.net;
        const auto grid = n.input(), high = n.input();
        const auto cathode = n.node(), plate = n.node(), follower = n.node();
        n.resistor (high, plate, 220.0e3);                          // R22
        n.resistor (cathode, n.ground, 1.8e3);                      // R23
        n.capacitor (cathode, n.ground, 1.0e-6);                    // C11
        n.resistor (follower, n.ground, 102.2e3);                   // R25, R24
        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, follower);
        n.port (high, follower);
        n.output (follower);
        n.output (cathode);
        n.output (plate);
    }

    {
        auto& n = tone.net;
        const auto sent = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), tail = n.input();
        const auto jack = n.node(), grid = n.node(), cathode = n.node(), plate = n.node(), follower = n.node();
        n.resistor (sent, jack, 100.0e3);                           // R25
        n.resistor (jack, n.ground, 2.2e3);                         // R24
        n.capacitor (jack, grid, 1.0e-6);                           // C12
        n.resistor (grid, n.ground, 1.0e6);                         // R26
        n.resistor (high, plate, 220.0e3);                          // R28
        n.resistor (cathode, n.ground, 2.2e3);                      // R27
        n.resistor (follower, n.ground, 100.0e3);                   // R29

        const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), middleTopNode = n.node(), middleWiper = n.node();
        n.capacitor (follower, top, 470.0e-12);                     // C14
        n.resistor (follower, slope, 47.0e3);                       // R30
        n.capacitor (slope, bottom, 0.02e-6);                       // C15
        n.capacitor (slope, middleWiper, 0.02e-6);                  // C16
        trebleTop = n.resistor (top, wiper, 125.0e3);               // P3
        trebleBottom = n.resistor (wiper, bottom, 125.0e3);
        bassOhms = n.resistor (bottom, middleTopNode, 500.0e3);     // P4
        middleTop = n.resistor (middleTopNode, middleWiper, 12.5e3);    // P5
        middleBottom = n.resistor (middleWiper, n.ground, 12.5e3);

        const auto joined = n.node(), nextGrid = n.node();
        const std::array<int, 2> masters { n.node(), n.node() };
        for (size_t i = 0; i < masters.size(); ++i)                 // P7, P6
        {
            masterTop[i] = n.resistor (wiper, masters[i], 500.0e3);
            masterBottom[i] = n.resistor (masters[i], n.ground, 500.0e3);
        }

        vr4 = n.resistor (masters[0], joined, dark);
        vr3 = n.resistor (masters[1], joined, lit);
        n.capacitor (joined, nextGrid, 0.02e-6);                    // C17
        n.resistor (nextGrid, tail, 1.0e6);                         // R31
        n.capacitor (nextGrid, nextPlate, v5.capacitance (gridToPlate) + gridToCathode);

        n.port (grid, cathode);
        n.port (plate, cathode);
        n.port (plate, follower);
        n.port (high, follower);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
    }

    // Four power tubes put 10 pF at each grid, and 0.6 pF from there to the anode. The bias is what owners set, see the docs.
    inverter.draw ({ 82.0e3, 100.0e3, 470.0, 10.0e3, 1.0e6, 4.7e3, 39.0e3, 0.1e-6, 0.047e-6, 220.0e3, 2.2e3 / 2.0, 47.0e-12 + 17.0e-12, -55.5, fromSpeaker, 1.0e6 });
    auto& i = inverter.section.net;
    const auto wiper = i.node();
    i.capacitor (inverter.foot, wiper, 0.1e-6);                     // C19
    presence = i.resistor (wiper, i.ground, 12.5e3);                // P8

    first.highVoltage = normal.highVoltage = gain.highVoltage = mix.highVoltage = send.highVoltage = tone.highVoltage = output.section.highVoltage = true;
    output.draw (transformer, builtWith, 475.0 / 2.0);              // R42, R43
}

void Solnado100Circuit::change (const Controls& c)
{
    const auto pot = [] (auto& section, int upper, int lower, double ohms, double share)
    {
        section.setOhms (upper, ohms * (1.0 - share));
        section.setOhms (lower, ohms * share);
    };

    first.setOhms (cleanSeries, c.crunch ? 1.0 : 470.0e3);
    first.setOhms (cleanFoot, c.crunch ? open : 39.0e3);
    first.setOhms (brightSwitch, c.bright ? 1.0 : open);
    pot (first, normalTop, normalBottom, 500.0e3, audioTaper (c.normal));
    pot (first, leadTop, leadBottom, 500.0e3, audioTaper (c.overdrive));

    pot (tone, trebleTop, trebleBottom, 250.0e3, c.treble);
    pot (tone, middleTop, middleBottom, 25.0e3, c.middle);
    tone.setOhms (bassOhms, 1.0e6 * audioTaper (c.bass));
    pot (tone, masterTop[0], masterBottom[0], 1.0e6, audioTaper (c.normalMaster));
    pot (tone, masterTop[1], masterBottom[1], 1.0e6, audioTaper (c.overdriveMaster));

    inverter.section.setOhms (presence, 25.0e3 * (1.0 - c.presence));
    wantedChannel = c.lead ? 1.0 : 0.0;

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

/** Lights VR2 and VR3 for Overdrive, and VR1 and VR4 for Normal. In between they glow. */
void Solnado100Circuit::setChannel (double share)
{
    channel = share;
    const auto ohms = [] (double light) { return dark * std::pow (lit / dark, light); };
    gain.setOhms (vr1, ohms (1.0 - share));
    mix.setOhms (vr2, ohms (share));

    // The section of V1a already knows what it feeds. But for V2b, C8 is a load, with the 74 kilohms of V1a at its end.
    mix.setOhms (otherPlate, 1.0 + 74.0e3 * share);
    tone.setOhms (vr3, ohms (share));
    tone.setOhms (vr4, ohms (1.0 - share));
}

void Solnado100Circuit::setControls (const Controls& c)
{
    change (c);
    first.refresh();
    tone.refresh();
    inverter.section.refresh();
    output.section.refresh();
}

Supply<5>::Volts Solnado100Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(),
             send.portCurrent (1) + send.portCurrent (3) + tone.portCurrent (1) + tone.portCurrent (3) + inverter.current(),
             first.portCurrent (1) + normal.portCurrent (1),
             gain.portCurrent (1) + mix.portCurrent (1) };
}

void Solnado100Circuit::setTolerance (double signal, double power)
{
    normal.tolerance = gain.tolerance = mix.tolerance = send.tolerance = tone.tolerance = inverter.section.tolerance = signal;
    first.tolerance = 0.25 * signal;                    // its signals are the smallest
    output.section.tolerance = power;
}

void Solnado100Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    change (c);
    setChannel (wantedChannel);
    channelStep = channelInterval / (0.01 * rate);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto grid1 = zero, grid2 = zero, grid2b = zero, grid3 = zero, grid5 = Pair (33.0);
    now = { Pair (1.7), Pair (220.0), Pair (1.5), Pair (230.0), Pair (2.5), Pair (330.0), Pair (1.5), Pair (200.0), Pair (35.0), Pair (230.0), grid5, zero };
    Supply<5>::Volts draws { Pair (0.14), Pair (0.01), Pair (8.0e-3), Pair (1.5e-3), Pair (1.5e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 25; ++round)
    {
        const auto& v = supply.volts;
        const auto afterV1 = first.prepare (rate, { zero, v[early], v1a.cathode (grid1, now.v1Cathode), v1a.plate (grid1, now.v1Plate), v2a.cathode (grid2, now.v2Cathode), v2a.plate (grid2, now.v2Plate) });
        grid1 = afterV1[0];
        grid2 = afterV1[1];
        const auto afterNormal = normal.prepare (rate, { grid1, v[early] });
        const auto afterV2a = gain.prepare (rate, { grid2, v[middle], v2b.cathode (grid2b, now.v2bCathode), v2b.plate (grid2b, now.v2bPlate) });
        grid2b = afterV2a[0];
        const auto afterV2b = mix.prepare (rate, { grid2b, v[middle], afterNormal[0], v3b.cathode (grid3, now.v3Cathode), v3b.plate (grid3, now.v3Plate) });
        grid3 = afterV2b[0];
        const auto afterV3 = send.prepare (rate, { grid3, v[late] });
        const auto afterV4 = tone.prepare (rate, { afterV3[0], v[late], v5.cathode (grid5, now.v5Cathode), v5.plate (grid5, now.v5Plate), now.v5Tail });

        grid5 = inverter.findGrid (rate, { grid5, v[late], zero, zero }, now.v5Tail - afterV4[0]);
        const auto afterV5 = inverter.section.prepare (rate, { grid5, v[late], zero, zero });
        output.prepare (rate, afterV5[inverter.upper], afterV5[inverter.lower], v[anodes], v[screens]);

        now = { afterNormal[1], afterNormal[2], afterV2a[1], afterV2a[2], afterV2b[1], afterV2b[2], afterV3[1], afterV3[2],
                afterV5[inverter.cathode], afterV5[inverter.plate], afterV5[inverter.tail], zero };

        // Less voltage means less current, which means more voltage. Going two thirds of the way ends that at once.
        const auto found = getDraws();
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (2.0 / 3.0);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    resting = { v1a.cathode (grid1, now.v1Cathode), v1a.plate (grid1, now.v1Plate), v2a.cathode (grid2, now.v2Cathode), v2a.plate (grid2, now.v2Plate),
                v2b.cathode (grid2b, now.v2bCathode), v2b.plate (grid2b, now.v2bPlate), v3b.cathode (grid3, now.v3Cathode), v3b.plate (grid3, now.v3Plate),
                v5.cathode (grid5, now.v5Cathode), v5.plate (grid5, now.v5Plate), now.v5Tail, zero };
    reset (c);
}

void Solnado100Circuit::reset (const Controls& c)
{
    change (c);
    setChannel (wantedChannel);
    untilChannel = 0;
    forAll ([] (auto& section) { section.reset(); });
    output.reset();
    supply.reset();
    now = resting;
}

Pair Solnado100Circuit::process (Pair in)
{
    if (! juce::exactlyEqual (channel, wantedChannel) && untilChannel-- <= 0)
    {
        untilChannel = channelInterval - 1;
        setChannel (juce::jlimit (0.0, 1.0, channel + (wantedChannel > channel ? channelStep : -channelStep)));
        gain.refresh();
        mix.refresh();
        tone.refresh();
    }

    const auto& v = supply.volts;
    const auto afterV1 = first.process ({ in, v[early], now.v1Cathode, now.v1Plate, now.v2Cathode, now.v2Plate });
    const auto afterNormal = normal.process ({ afterV1[0], v[early] });
    const auto afterV2a = gain.process ({ afterV1[1], v[middle], now.v2bCathode, now.v2bPlate });
    const auto afterV2b = mix.process ({ afterV2a[0], v[middle], afterNormal[0], now.v3Cathode, now.v3Plate });
    const auto afterV3 = send.process ({ afterV2b[0], v[late] });
    const auto grid5 = tone.process ({ afterV3[0], v[late], now.v5Cathode, now.v5Plate, now.v5Tail })[0];
    const auto afterV5 = inverter.section.process ({ grid5, v[late], now.feedback, Pair (0.0) });
    output.process (afterV5[inverter.upper], afterV5[inverter.lower], v[anodes], v[screens]);

    now.v1Cathode = v1a.cathode (afterV1[0], afterNormal[1]);
    now.v1Plate = v1a.plate (afterV1[0], afterNormal[2]);
    now.v2Cathode = v2a.cathode (afterV1[1], afterV2a[1]);
    now.v2Plate = v2a.plate (afterV1[1], afterV2a[2]);
    now.v2bCathode = v2b.cathode (afterV2a[0], afterV2b[1]);
    now.v2bPlate = v2b.plate (afterV2a[0], afterV2b[2]);
    now.v3Cathode = v3b.cathode (afterV2b[0], afterV3[1]);
    now.v3Plate = v3b.plate (afterV2b[0], afterV3[2]);
    now.v5Cathode = v5.cathode (grid5, afterV5[inverter.cathode]);
    now.v5Plate = v5.plate (grid5, afterV5[inverter.plate]);
    now.v5Tail = afterV5[inverter.tail];
    now.feedback = fromSpeaker.late (Pair (0.0) - output.windingVolts (feedbackWinding), afterV5[inverter.upper], afterV5[inverter.lower]);

    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Solnado100Circuit::Rest Solnado100Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.amperesPerTube = output.anodeCurrent().largest() / 4.0;
    return r;
}
}
