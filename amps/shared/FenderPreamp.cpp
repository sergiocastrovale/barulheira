#include "FenderPreamp.h"

namespace barulheira::dsp
{
using namespace circuit;

namespace
{
constexpr double gridToPlate = 2.3e-12, gridToCathode = 1.6e-12;    // as in the other amps
}

FenderChannel::FenderChannel (const Parts& p) : section (Triode (TriodeType::ecc83()), secondTube.device (TriodeType::ecc83())), parts (p)
{
    auto& n = section.net;
    const auto in = n.input(), high = n.input(), nextCathode = n.input(), nextPlateNode = n.input();
    const auto gridNode = n.node(), plateNode = n.node(), cathodeNode = n.node();
    n.resistor (in, gridNode, 34.0e3);                              // two of 68k, which the input jack puts side by side
    n.capacitor (gridNode, plateNode, gridToPlate);
    n.resistor (cathodeNode, n.ground, 1.5e3);
    n.capacitor (cathodeNode, n.ground, 25.0e-6);
    n.resistor (high, plateNode, 100.0e3);

    const auto top = n.node(), wiper = n.node(), bottom = n.node(), slope = n.node(), belowBass = n.node();
    n.capacitor (plateNode, top, 250.0e-12);
    n.resistor (plateNode, slope, 100.0e3);
    n.capacitor (slope, bottom, p.bassFarads);
    n.capacitor (slope, belowBass, p.middleFarads);
    trebleTop = n.resistor (top, wiper, 125.0e3);
    trebleBottom = n.resistor (wiper, bottom, 125.0e3);
    bass = n.resistor (bottom, belowBass, 250.0e3);
    middle = n.resistor (belowBass, n.ground, p.middle > 0.0 ? p.middle : 10.0e3);

    const auto nextGrid = n.node();
    volumeTop = n.resistor (wiper, nextGrid, 500.0e3);
    volumeBottom = n.resistor (nextGrid, n.ground, 500.0e3);
    bright = n.capacitor (wiper, nextGrid, 1.0e-12);
    n.capacitor (nextGrid, nextPlateNode, secondTube.capacitance (gridToPlate) + gridToCathode);

    n.port (gridNode, cathodeNode);
    n.port (plateNode, cathodeNode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
    n.output (nextGrid);
    section.highVoltage = true;
}

void FenderChannel::change (const Knobs& k)
{
    const auto treble = audioTaper (k.treble), volume = audioTaper (k.volume);
    section.setOhms (trebleTop, 250.0e3 * (1.0 - treble));
    section.setOhms (trebleBottom, 250.0e3 * treble);
    section.setOhms (bass, 250.0e3 * audioTaper (k.bass));
    section.setOhms (volumeTop, 1.0e6 * (1.0 - volume));
    section.setOhms (volumeBottom, 1.0e6 * volume);
    section.setFarads (bright, k.bright && parts.brightFarads > 0.0 ? parts.brightFarads : 1.0e-12);

    if (parts.middle <= 0.0)
        section.setOhms (middle, 10.0e3 * audioTaper (k.middle));
}

void FenderChannel::reset()
{
    section.reset();
    now = resting;
    grid = restingGrid;
}

//==============================================================================
FenderPreamp::FenderPreamp (const Parts& p, const NextGrid& mixTube)
    : channel (p.channel), second (Triode (TriodeType::ecc83()), mixTube.device (TriodeType::ecc83())), reverb (p.reverb), isShared (p.shared)
{
    auto& n = second.net;
    const auto gridNode = n.input(), high = n.input(), nextCathode = n.input(), nextPlate = n.input(), springs = n.input(), other = n.input();
    const auto cathodeNode = n.node(), plateNode = n.node(), after = n.node(), nextGrid = n.node(), driver = n.node();
    if (p.shared)
        shared.draw (n, cathodeNode, other);
    else
    {
        n.resistor (cathodeNode, n.ground, 1.5e3);
        n.capacitor (cathodeNode, n.ground, 25.0e-6);
    }

    n.resistor (high, plateNode, 100.0e3);
    n.capacitor (plateNode, after, 0.02e-6);
    n.resistor (after, nextGrid, p.mix);
    n.capacitor (after, nextGrid, 10.0e-12);
    n.capacitor (after, driver, p.reverb.coupling);             // what drives the springs is also a load
    n.resistor (driver, n.ground, p.reverb.leak);
    n.resistor (nextGrid, springs, 470.0e3);
    n.resistor (nextGrid, n.ground, p.mixLeak > 0.0 ? p.mixLeak : 1.0e12);
    n.capacitor (nextGrid, nextPlate, mixTube.capacitance (gridToPlate) + gridToCathode);

    n.port (gridNode, cathodeNode);
    n.port (plateNode, cathodeNode);
    n.port (nextGrid, nextCathode, nextGrid, n.ground);
    n.output (nextGrid);
    n.output (cathodeNode);
    n.output (plateNode);
    n.output (after);
    second.highVoltage = true;
}

void FenderPreamp::change (const Knobs& k)
{
    channel.change ({ k.volume, k.treble, k.middle, k.bass, k.bright });
    reverb.setKnob (k.reverb);
}

void FenderPreamp::refresh()
{
    channel.refresh();
    second.refresh();
}

FenderPreamp::Pair FenderPreamp::settle (double rate, const Surroundings& s)
{
    const auto grid = channel.settle (rate, s.supply);
    const typename decltype (second)::Inputs inputs { grid, s.supply, s.mixCathode, s.mixPlate, Pair (0.0), Pair (0.0) };
    const auto after = isShared ? shared.settle (second, rate, inputs, cathode) : second.prepare (rate, inputs);
    channel.follow (after[cathode], after[plate]);
    restingSend = after[send];
    return after[mixGrid];
}

void FenderPreamp::finish (double rate, const Knobs& k, const Surroundings& s)
{
    channel.finish();
    reverb.prepare (rate, restingSend, s.reverbSupply, s.supply, k.reverb);
}

void FenderPreamp::reset (const Knobs& k)
{
    change (k);
    channel.reset();
    second.reset();
    reverb.reset();
    shared.reset();
    wet = Pair (0.0);
}

FenderPreamp::Pair FenderPreamp::process (Pair in, const Surroundings& s, const SharedCathode& normal, Pair mixSwing)
{
    const auto after = second.process ({ channel.process (in, s.supply), s.supply, s.mixCathode, s.mixPlate, wet, shared.with (normal) });
    channel.follow (after[cathode], after[plate]);
    shared.volts = after[cathode];
    wet = reverb.process (after[send], s.reverbSupply, s.supply, mixSwing);
    return after[mixGrid];
}

//==============================================================================
FenderNormalChannel::FenderNormalChannel (const std::optional<FenderChannel::Parts>& p) : second (Triode (TriodeType::ecc83()))
{
    if (p)
        channel.emplace (*p);

    auto& n = second.net;
    const auto grid = n.input(), high = n.input(), meeting = n.input(), other = n.input();
    const auto cathodeNode = n.node(), plateNode = n.node(), afterNode = n.node();
    shared.draw (n, cathodeNode, other);
    n.resistor (high, plateNode, 100.0e3);
    n.capacitor (plateNode, afterNode, 0.047e-6);
    n.resistor (afterNode, meeting, mixOhms);
    n.port (grid, cathodeNode);
    n.port (plateNode, cathodeNode);
    n.output (afterNode);
    n.output (cathodeNode);
    n.output (plateNode);
    second.highVoltage = true;
}

void FenderNormalChannel::setTolerance (double volts)
{
    second.tolerance = volts;
    if (channel)
        channel->setTolerance (volts);
}

void FenderNormalChannel::settle (double rate, Pair supply)
{
    const auto grid = channel ? channel->settle (rate, supply) : Pair (0.0);
    const auto now = shared.settle (second, rate, { grid, supply, Pair (0.0), Pair (0.0) }, cathode);
    if (channel)
        channel->follow (now[cathode], now[plate]);
}

void FenderNormalChannel::reset()
{
    if (channel)
        channel->reset();

    second.reset();
    shared.reset();
}

FenderNormalChannel::Pair FenderNormalChannel::process (Pair in, Pair supply, Pair meeting, const SharedCathode& vibrato)
{
    const auto now = second.process ({ channel ? channel->process (in, supply) : Pair (0.0), supply, meeting, shared.with (vibrato) });
    if (channel)
        channel->follow (now[cathode], now[plate]);

    shared.volts = now[cathode];
    return now[after];
}
}
