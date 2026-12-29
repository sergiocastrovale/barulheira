#include "Tremolo.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr int stepsOfStart = 40;                                // about 13 ms with some volts at the grid

/** Of the light dependent resistor. */
constexpr double fullLamp = 1.5e-3, brightest = 1.0 / 9.0e3, attackSeconds = 0.006, releaseSeconds = 0.022;

Pair startVolts (int steps)                                     { return Pair (steps < stepsOfStart ? 2.0 : 0.0); }
}

TremoloOscillator::Nodes TremoloOscillator::draw (Netlist& n, int supply, int start, double cathodeOhms, bool returnToCathode, int& speed, double firstFarads)
{
    const auto plate = n.node(), cathode = n.node(), grid = n.node(), first = n.node(), second = n.node();
    n.resistor (supply, plate, 220.0e3);
    n.resistor (cathode, n.ground, cathodeOhms);
    n.capacitor (cathode, n.ground, 25.0e-6);
    n.capacitor (plate, first, firstFarads);
    speed = n.resistor (first, n.ground, 1.0e6);
    n.capacitor (first, second, 0.01e-6);
    n.resistor (second, returnToCathode ? cathode : n.ground, 1.0e6);
    n.capacitor (second, grid, 0.01e-6);
    n.resistor (grid, start, 1.0e6);
    n.port (grid, cathode);
    n.port (plate, cathode);
    return { plate, second };
}

//==============================================================================
OpticalTremolo::OpticalTremolo (const Parts& p) : section (Triode (TriodeType::ecc83()), Triode (TriodeType::ecc83()), NeonLamp()), speedOhms (p.speedOhms)
{
    auto& n = section.net;
    const auto high = n.input(), start = n.input();
    const auto oscillator = TremoloOscillator::draw (n, high, start, 2.7e3, false, speedResistor, p.firstFarads);

    const auto plate = n.node(), cathode = n.node(), lamp = n.node();
    n.resistor (cathode, n.ground, p.lampCathode);
    n.capacitor (cathode, n.ground, 25.0e-6);
    n.resistor (high, plate, 10.0e6);
    n.resistor (high, lamp, 100.0e3);
    n.port (oscillator.second, cathode);
    n.port (plate, cathode);
    n.port (lamp, plate);
    n.output (high, lamp);
    section.highVoltage = true;
    section.tolerance = 1.0e-2;
}

void OpticalTremolo::setSpeed (double knob)
{
    section.setOhms (speedResistor, speedOhms (knob));
    section.refresh();
}

void OpticalTremolo::prepare (double sampleRate, double speed, Pair supply)
{
    section.setOhms (speedResistor, speedOhms (speed));
    section.prepare (sampleRate / slowdown, { supply, Pair (0.0) });
    amperes = section.portCurrent (1) + section.portCurrent (3);

    const auto perStep = [&] (double seconds) { return 1.0 - std::exp (-lampInterval / (seconds * sampleRate)); };
    rising = perStep (attackSeconds);
    falling = perStep (releaseSeconds);
    reset();
}

void OpticalTremolo::reset()
{
    section.reset();
    siemens = target = 0.0;
    untilStep = steps = 0;
}

bool OpticalTremolo::process (Pair supply)
{
    if (untilStep-- == 0)
    {
        untilStep = slowdown - 1;
        const auto light = section.process ({ supply, startVolts (steps) })[0].largest() / 100.0e3 / fullLamp;
        steps = juce::jmin (steps + 1, stepsOfStart);
        target = brightest * std::pow (juce::jmax (light, 0.0), 0.7);
    }

    if (untilStep % lampInterval != 0)
        return false;

    siemens += (target - siemens) * (target > siemens ? rising : falling);
    return true;
}

//==============================================================================
BiasTremolo::BiasTremolo() : section (Triode (TriodeType::ecc83()))
{
    auto& n = section.net;
    const auto high = n.input(), start = n.input();
    const auto oscillator = TremoloOscillator::draw (n, high, start, 3.9e3, true, speedResistor);

    const auto smooth = n.node(), top = n.node(), wiper = n.node();
    n.resistor (oscillator.plate, smooth, 1.0e6);
    n.capacitor (smooth, n.ground, 0.02e-6);
    n.capacitor (smooth, top, 0.1e-6);
    knobTop = n.resistor (top, wiper, 125.0e3);
    knobBottom = n.resistor (wiper, n.ground, 125.0e3);         // the source of the bias, as good as ground for this
    n.output (wiper);
    section.highVoltage = true;
    section.tolerance = 1.0e-2;
}

void BiasTremolo::turn (double speed, double intensity)
{
    section.setOhms (speedResistor, TremoloOscillator::speedOhms (speed));
    section.setOhms (knobTop, 250.0e3 * (1.0 - intensity));
    section.setOhms (knobBottom, 250.0e3 * intensity);
}

void BiasTremolo::setKnobs (double speed, double intensity)
{
    turn (speed, intensity);
    section.refresh();
}

void BiasTremolo::prepare (double sampleRate, double speed, double intensity, Pair supply)
{
    turn (speed, intensity);
    section.prepare (sampleRate / slowdown, { supply, Pair (0.0) });
    amperes = section.portCurrent (1);
    reset();
}

void BiasTremolo::reset()
{
    section.reset();
    now = step = Pair (0.0);
    untilStep = steps = 0;
}

Pair BiasTremolo::process (Pair supply)
{
    if (untilStep-- == 0)
    {
        untilStep = slowdown - 1;
        const auto next = section.process ({ supply, startVolts (steps) })[0];
        steps = juce::jmin (steps + 1, stepsOfStart);
        step = (next - now) * Pair (1.0 / slowdown);
    }

    now = now + step;
    return now;
}
}
