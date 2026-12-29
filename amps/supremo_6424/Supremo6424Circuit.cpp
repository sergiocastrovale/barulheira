#include "Supremo6424Circuit.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // 1.6 pF inside a 12AX7, the rest is socket and wiring
constexpr double open = 1.0e10, closed = 1.0;

constexpr NextGrid v2 { 0.5, 40.0 };

/** Estimates, but for the 7.1 kilohms: those are of a transformer that a builder of this amp used. The leakage lets it reach 80 kHz. */
constexpr OutputTransformer transformer { 7100.0, 20.0, 14.5e-3, 250.0, 0.45, 8.0, 0.5e-9 };

/** One Jensen P12R, 8 ohms. */
constexpr SpeakerLoad builtWith { 8.0, 6.32, 0.295e-3, 0.576e-3, 4.3, 81.4, 28.2, 8.88 };

/** 5Y3GT: 50 volts at 125 mA, which makes 200 at one ampere. The mains transformer is chosen for the 352 volts of the drawing. */
const Rectifier& tube5Y3()
{
    static const Rectifier tube (340.0, 100.0, 200.0);
    return tube;
}

template <typename Section>
void pot (Section& section, int upper, int lower, double share)
{
    section.setOhms (upper, 500.0e3 * (1.0 - share));
    section.setOhms (lower, 500.0e3 * share);
}

constexpr int stepsOfStart = 30;                                    // a push for the oscillator, or it would take seconds to start
}

//==============================================================================
Supremo6424Circuit::Oscillator::Oscillator() : section (Triode (TriodeType::ecc83()), TriodeGrid { &TriodeType::ecc83(), 1.0 })
{
    auto& n = section.net;
    const auto high = n.input(), start = n.input(), follower = n.input();
    const auto plate = n.node(), first = n.node(), middle = n.node(), grid = n.node(), cathodeNode = n.node(), behind = n.node(), smooth = n.node(), out = n.node();
    n.resistor (high, plate, 270.0e3);                              // R19
    n.resistor (cathodeNode, n.ground, 1.0e3);                      // R18
    n.capacitor (plate, first, 0.03e-6);                            // C6
    speedOhms = n.resistor (first, n.ground, 350.0e3);              // R13, R14
    n.capacitor (first, middle, 0.02e-6);                           // C7
    n.resistor (middle, n.ground, 1.0e6);                           // R15
    n.capacitor (middle, grid, 0.01e-6);                            // C8
    n.resistor (grid, start, 1.5e6);                                // R17
    n.capacitor (plate, behind, 0.005e-6);                          // C9
    n.resistor (behind, smooth, 1.0e6);                             // R20
    n.capacitor (smooth, n.ground, 0.02e-6);                        // C24
    n.resistor (smooth, out, 2.2e6);                                // R23
    n.capacitor (out, n.ground, 0.05e-6);                           // C10
    intensityOhms = n.resistor (out, n.ground, 250.0e3);            // R22
    n.port (grid, cathodeNode);
    n.port (plate, cathodeNode);
    n.port (out, follower);                                         // the grid that it drives, which it lifts above its cathode
    n.output (out);
    section.highVoltage = true;
    section.tolerance = 1.0e-3;
}

void Supremo6424Circuit::Oscillator::turn (double speed, double intensity)
{
    section.setOhms (speedOhms, 100.0e3 + 500.0e3 * (1.0 - speed));
    section.setOhms (intensityOhms, 500.0e3 * intensity);
}

void Supremo6424Circuit::Oscillator::prepare (double sampleRate, Pair high, Pair follower, double speed, double intensity)
{
    turn (speed, intensity);
    restingVolts = section.prepare (sampleRate / slowdown, { high, Pair (0.0), follower })[0];
    restingCurrent = section.portCurrent (1);
    reset();
}

void Supremo6424Circuit::Oscillator::reset()
{
    section.reset();
    phase = steps = 0;
    now = restingVolts;
    step = Pair (0.0);
}

Pair Supremo6424Circuit::Oscillator::process (Pair high, Pair follower)
{
    if (--phase < 0)
    {
        phase = slowdown - 1;
        const auto next = section.process ({ high, Pair (steps < stepsOfStart ? 2.0 : 0.0), follower })[0];
        steps = juce::jmin (steps + 1, stepsOfStart);
        step = (next - now) * Pair (1.0 / slowdown);
    }

    now = now + step;
    return now;
}

//==============================================================================
Supremo6424Circuit::Supremo6424Circuit()
    : first (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), v2.device (TriodeType::ecc83())),
      second (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), PentodeGrids { &PentodeType::tube6973(), 1.0 }, PentodeGrids { &PentodeType::tube6973(), 1.0 }),
      output (PentodeType::tube6973(), 1.0),
      supply ({ { { 1.0, 0.0, 20.0e-6 }, { 1.0e3, 0.0, 10.0e-6 }, { 15.0e3, 0.0, 10.0e-6 } } }, tube5Y3()),
      bias (250.0, 35.0e-6)
{
    draw();
}

void Supremo6424Circuit::draw()
{
    {
        auto& n = first.net;
        const auto in = n.input(), high = n.input(), wave = n.input(), nextCathode = n.input(), nextPlate = n.input(), nextGrid = n.node();
        std::array<int, 2> grids, cathodes, plates;

        for (size_t i = 0; i < 2; ++i)
        {
            auto& p = parts[i];
            const auto jack = n.node(), behind = n.node(), decoupled = n.node(), top = n.node(), wiper = n.node(), tone = n.node(), dark = n.node();
            grids[i] = n.node();
            cathodes[i] = n.node();
            plates[i] = n.node();

            p.high = n.resistor (in, jack, open);
            n.capacitor (jack, behind, 0.005e-6);                   // C1, C5
            p.low = n.resistor (in, behind, open);                  // R1, R12
            p.lowGround = n.resistor (behind, n.ground, 100.0e3);
            n.resistor (behind, n.ground, 470.0e3);                 // R2, R11
            n.resistor (behind, grids[i], 2.2e3);                   // R3, R10
            n.capacitor (grids[i], plates[i], gridToPlate);

            n.resistor (cathodes[i], n.ground, i == 0 ? 2.2e3 : 1.5e3);     // R4, R9
            if (i == 1)
                n.capacitor (cathodes[i], n.ground, 35.0e-6);       // C4
            n.resistor (plates[i], decoupled, 270.0e3);             // R5, R7
            n.resistor (decoupled, high, 100.0e3);                  // R6, R8
            n.capacitor (decoupled, n.ground, 0.05e-6);             // C2, C3

            if (i == 0)
                n.capacitor (plates[i], top, 0.005e-6);             // C11
            else
            {
                const auto between = n.node();
                n.capacitor (plates[i], between, 0.005e-6);         // C13
                n.resistor (between, n.ground, 270.0e3);            // R24
                n.capacitor (between, top, 0.005e-6);               // C14
            }

            p.volumeTop = n.resistor (top, wiper, 250.0e3);         // R25, R26
            p.volumeBottom = n.resistor (wiper, n.ground, 250.0e3);
            n.capacitor (top, wiper, 500.0e-12);                    // C12, C16
            p.toneTop = n.resistor (wiper, tone, 250.0e3);          // R27, R28
            p.toneBottom = n.resistor (tone, dark, 250.0e3);
            n.capacitor (dark, n.ground, 0.0033e-6);                // C15, C25
            n.resistor (tone, nextGrid, 270.0e3);                   // R29, R30
        }

        n.capacitor (nextGrid, n.ground, 500.0e-12 + gridToCathode);    // C17
        n.capacitor (nextGrid, nextPlate, v2.capacitance (gridToPlate));

        for (size_t i = 0; i < 2; ++i)
        {
            n.port (grids[i], cathodes[i]);
            n.port (plates[i], cathodes[i]);
        }
        n.port (wave, cathodes[1]);
        n.port (high, cathodes[1]);
        n.port (nextGrid, nextCathode, nextGrid, n.ground);
        n.output (nextGrid);
        n.output (cathodes[1]);
    }

    {
        auto& n = second.net;
        const auto grid = n.input(), high = n.input(), powerCathodes = n.input();
        const auto cathodeA = n.node(), plateA = n.node(), upperGrid = n.node(), gridB = n.node(), cathodeB = n.node(), plateB = n.node(), lowerGrid = n.node();
        n.resistor (cathodeA, n.ground, 2.2e3);                     // R31
        n.capacitor (cathodeA, n.ground, 0.05e-6);                  // C18
        n.resistor (high, plateA, 270.0e3);                         // R33
        n.capacitor (plateA, upperGrid, 0.01e-6);                   // C19
        n.resistor (upperGrid, gridB, 270.0e3);                     // R35
        n.resistor (gridB, n.ground, 12.0e3);                       // R36
        n.capacitor (gridB, plateB, gridToPlate);
        n.resistor (cathodeB, n.ground, 3.9e3);                     // R32
        n.resistor (high, plateB, 270.0e3);                         // R34
        n.capacitor (plateB, lowerGrid, 0.01e-6);                   // C20
        n.resistor (lowerGrid, n.ground, 470.0e3);                  // R37
        n.capacitor (upperGrid, lowerGrid, 8.0e-12);                // the power tubes: 9 pF at each grid, and what their anodes make of 0.4 pF

        n.port (grid, cathodeA);
        n.port (plateA, cathodeA);
        n.port (gridB, cathodeB);
        n.port (plateB, cathodeB);
        n.port (upperGrid, powerCathodes);
        n.port (lowerGrid, powerCathodes);
        n.output (upperGrid);
        n.output (lowerGrid);
        n.output (cathodeA);
        n.output (plateA);
    }

    // The screens are connected to their supply without resistors.
    output.draw (transformer, builtWith, 1.0);
    forAll ([] (auto& section) { section.highVoltage = true; });
}

void Supremo6424Circuit::plug (int input)
{
    plugged = input;
    for (int i = 0; i < 2; ++i)
    {
        const auto& p = parts[(size_t) i];
        const auto inHigh = input == 2 * i, inLow = input == 2 * i + 1;
        first.setOhms (p.high, inHigh ? closed : open);
        first.setOhms (p.low, inLow ? 100.0e3 : open);
        first.setOhms (p.lowGround, inLow ? open : 100.0e3);        // the empty jack leads to ground
    }
}

void Supremo6424Circuit::turn (const Controls& c)
{
    pot (first, parts[0].volumeTop, parts[0].volumeBottom, audioTaper (c.volume1));
    pot (first, parts[0].toneTop, parts[0].toneBottom, c.tone1);
    pot (first, parts[1].volumeTop, parts[1].volumeBottom, audioTaper (c.volume2));
    pot (first, parts[1].toneTop, parts[1].toneBottom, c.tone2);
    wanted = c.input;

    if (c.speaker != nullptr && std::exchange (speaker, c.speaker) != c.speaker)
        output.connect (*c.speaker);
}

void Supremo6424Circuit::setControls (const Controls& c)
{
    turn (c);
    first.refresh();
    output.section.refresh();
    tremolo.setKnobs (c.speed, c.intensity);
}

Supply<3>::Volts Supremo6424Circuit::getDraws() const
{
    return { output.anodeCurrent(), output.screenCurrent(),
             first.portCurrent (1) + first.portCurrent (3) + first.portCurrent (5) + second.portCurrent (1) + second.portCurrent (3) + tremolo.current() };
}

Pair Supremo6424Circuit::cathodeCurrent() const
{
    return output.anodeCurrent() + output.screenCurrent() + second.portCurrent (4) + second.portCurrent (5);
}

void Supremo6424Circuit::setTolerance (double signal, double power)
{
    first.tolerance = 0.25 * signal;                                // its signals are the smallest
    second.tolerance = signal;
    output.section.tolerance = power;
}

void Supremo6424Circuit::prepare (double rate, const Controls& c)
{
    supply.prepare (rate);
    bias.prepare (rate);
    levelStep = 1.0 / (0.005 * rate);
    turn (c);
    plug (wanted);

    // Every part of the amp rests at a voltage that depends on the others. A few rounds find them all.
    const auto zero = Pair (0.0);
    auto grid = zero;
    v2Now = { Pair (1.2), Pair (145.0) };
    v1b = Pair (2.2);
    bias.volts = Pair (22.0);
    Supply<3>::Volts draws { Pair (0.08), Pair (6.0e-3), Pair (3.5e-3) };
    supply.settle (draws);
    setTolerance (1.0e-9, 1.0e-9);

    for (int round = 0; round < 40; ++round)
    {
        const auto& v = supply.volts;
        tremolo.prepare (rate, v[early], v1b, c.speed, c.intensity);
        const auto before = first.prepare (rate, { zero, v[early], zero, v2.cathode (grid, v2Now.cathode), v2.plate (grid, v2Now.plate) });
        grid = before[0];
        v1b = before[1];
        const auto after = second.prepare (rate, { grid, v[early], bias.volts });
        output.prepare (rate, after[upper] - bias.volts, after[lower] - bias.volts, v[anodes] - bias.volts, v[screens] - bias.volts);
        v2Now = { after[cathode], after[plate] };

        // Less voltage means less current, which means more voltage. So it goes only a part of the way.
        const auto found = getDraws();
        bias.settle (cathodeCurrent());
        for (size_t i = 0; i < draws.size(); ++i)
            draws[i] = draws[i] + (found[i] - draws[i]) * Pair (0.35);

        supply.settle (draws);
    }

    setTolerance (2.0e-3, 5.0e-2);
    v2Resting = { v2.cathode (grid, v2Now.cathode), v2.plate (grid, v2Now.plate) };
    v1bResting = v1b;
    reset (c);
}

void Supremo6424Circuit::reset (const Controls& c)
{
    turn (c);
    plug (wanted);
    level = 1.0;
    tremolo.setKnobs (c.speed, c.intensity);
    tremolo.reset();
    first.reset();
    second.reset();
    output.reset();
    supply.reset();
    bias.reset();
    v2Now = v2Resting;
    v1b = v1bResting;
}

Pair Supremo6424Circuit::process (Pair in)
{
    if (plugged != wanted || level < 1.0)
    {
        level = juce::jlimit (0.0, 1.0, level + (plugged != wanted ? -levelStep : levelStep));
        if (level <= 0.0 && plugged != wanted)
        {
            plug (wanted);
            first.refresh();
        }
        in = in * Pair (level);
    }

    const auto& v = supply.volts;
    const auto before = first.process ({ in, v[early], tremolo.process (v[early], v1b), v2Now.cathode, v2Now.plate });
    const auto grid = before[0];
    v1b = before[1];
    const auto after = second.process ({ grid, v[early], bias.volts });
    output.process (after[upper] - bias.volts, after[lower] - bias.volts, v[anodes] - bias.volts, v[screens] - bias.volts);

    v2Now = { v2.cathode (grid, after[cathode]), v2.plate (grid, after[plate]) };
    bias.process (cathodeCurrent());
    supply.process (getDraws());
    return Pair (0.0) - output.speakerVolts();
}

Supremo6424Circuit::Rest Supremo6424Circuit::getRest() const
{
    Rest r;
    for (size_t i = 0; i < r.supply.size(); ++i)
        r.supply[i] = supply.volts[i].largest();

    r.cathodes = bias.volts.largest();
    r.amperesPerTube = output.anodeCurrent().largest() / 2.0;
    return r;
}
}
