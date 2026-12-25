#pragma once

#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Tech 21 SansAmp Bass Driver DI, the first version with one slide switch.

    A notch, two amplifiers that clip at the supply, and a chain of filters make the sound of an amp with its speaker.
    Blend mixes that with the clean bass, then come level, bass and treble. The part numbers are those of the drawing by
    kanengomibako. Everything rests at half the supply, which counts as ground here. Volts in, volts out,
    at the 1/4" output. tests/spice/alicerce.py holds the same circuit for ngspice.
*/
class AlicerceCircuit
{
public:
    /** Knobs 0...1. phantom: fed by the mixing desk instead of an adapter, which gives the amplifiers more room. */
    struct Controls { double presence, drive, bass, treble, blend, level; bool phantom; };

    AlicerceCircuit()
    {
        using dsp::circuit::Netlist;
        constexpr auto ground = Netlist::ground;

        {
            auto& n = buffer.net;
            const auto in = n.input(), a = n.node(), plus = n.node(), out = n.node();
            n.capacitor (in, a, 47.0e-9);                   // C4
            n.resistor (a, plus, 10.0e3);                   // R10
            n.resistor (plus, ground, 1.0e6);               // R2
            n.opAmp (plus, out, out, bandwidth);            // IC1B
            n.output (out);
        }
        {
            auto& n = presence.net;
            const auto in = n.input();
            const auto a = n.node(), b = n.node(), c = n.node(), plus = n.node(), minus = n.node(), leg = n.node(), out = n.node();
            n.resistor (in, a, 100.0e3);                    // R16
            n.capacitor (in, b, 22.0e-9);                   // C19
            n.resistor (b, ground, 2.2e3);                  // R3
            n.capacitor (b, c, 22.0e-9);                    // C18
            n.capacitor (c, a, 22.0e-9);                    // C17
            n.resistor (c, ground, 22.0e3);                 // R11
            n.capacitor (a, plus, 22.0e-9);                 // C26
            n.resistor (plus, ground, 100.0e3);             // R22
            chip (n, plus, minus, out);                     // IC3B
            n.resistor (minus, out, 330.0e3);               // R26
            n.capacitor (minus, out, 100.0e-12);            // C32
            n.capacitor (minus, leg, 10.0e-9);              // C31
            presenceLeg = n.resistor (leg, ground, 50.0e3); // R24 and the knob
            n.output (out);
        }
        {
            auto& n = driver.net;
            const auto plus = n.input(), minus = n.node(), out = n.node();
            chip (n, plus, minus, out);                     // IC3A
            n.resistor (minus, out, 330.0e3);               // R25
            n.capacitor (minus, out, 100.0e-12);            // C28
            driveLeg = n.resistor (minus, ground, 50.0e3);  // R23 and the knob
            n.resistor (out, ground, 32.0e3);               // R17 and R12, roughly what the filters take
            n.output (out);
        }
        {
            auto& n = filters.net;
            const auto in = n.input();
            const auto a = n.node(), b = n.node(), c = n.node(), d = n.node(), first = n.node();
            n.resistor (in, a, 10.0e3);                     // R17
            n.resistor (a, ground, 22.0e3);                 // R12
            n.resistor (a, b, 22.0e3);                      // R48
            n.resistor (b, c, 10.0e3);                      // R18
            n.capacitor (c, ground, 47.0e-9);               // C23
            n.capacitor (b, first, 10.0e-9);                // C14
            n.resistor (b, d, 22.0e3);                      // R49
            n.capacitor (d, ground, 470.0e-12);             // C13
            n.opAmp (d, first, first, bandwidth);           // IC3C

            const auto e = n.node(), f = n.node(), second = n.node();
            n.resistor (first, e, 33.0e3);                  // R35
            n.capacitor (e, second, 2.2e-9);                // C33
            n.resistor (e, f, 33.0e3);                      // R34
            n.capacitor (f, ground, 1.0e-9);                // C34
            n.opAmp (f, second, second, bandwidth);         // IC3D

            const auto g = n.node(), h = n.node(), out = n.node();
            n.resistor (second, g, 22.0e3);                 // R36
            n.capacitor (second, h, 22.0e-9);               // C27
            n.capacitor (g, h, 47.0e-9);                    // C30
            n.resistor (h, ground, 6.2e3);                  // R9
            n.opAmp (g, out, out, bandwidth);               // IC1A
            n.output (out);
        }
        {
            auto& n = blend.net;
            const auto clean = n.input(), driven = n.input();
            const auto a = n.node(), b = n.node(), wiper = n.node(), plus = n.node(), foot = n.node(), out = n.node();
            n.capacitor (clean, a, 2.2e-6);                 // C1
            n.capacitor (driven, b, 47.0e-9);               // C12
            cleanSide = n.resistor (a, wiper, 50.0e3);
            drivenSide = n.resistor (b, wiper, 50.0e3);
            levelTop = n.resistor (wiper, plus, 50.0e3);
            levelBottom = n.resistor (plus, foot, 50.0e3);
            n.resistor (foot, ground, 1.0e3);               // R50
            n.opAmp (plus, out, out, bandwidth);            // IC4A
            n.output (out);
        }
        {
            auto& n = inverter.net;
            const auto in = n.input(), minus = n.node(), out = n.node();
            n.resistor (in, minus, 10.0e3);                 // R4
            n.resistor (minus, out, 22.0e3);                // R30
            n.capacitor (minus, out, 22.0e-12);             // C22
            chip (n, ground, minus, out);                   // IC4B
            n.resistor (out, ground, 12.5e3);               // roughly what bass and treble take
            n.output (out);
        }
        {
            auto& n = tone.net;
            const auto in = n.input(), a = n.node(), minus = n.node(), out = n.node();
            n.capacitor (in, a, 2.2e-6);                    // C25
            const auto b = n.node(), c = n.node(), d = n.node(), wiper = n.node();
            n.capacitor (a, b, 10.0e-9);                    // C21
            trebleIn = n.resistor (b, c, 60.0e3);           // R51 and one side of the knob
            trebleOut = n.resistor (c, d, 50.0e3);
            n.capacitor (d, out, 10.0e-9);                  // C20
            n.resistor (c, minus, 3.3e3);                   // R14
            const auto e = n.node(), f = n.node();
            n.resistor (a, e, 10.0e3);                      // R52
            n.capacitor (e, wiper, 22.0e-9);                // C16
            bassIn = n.resistor (e, wiper, 50.0e3);
            bassOut = n.resistor (wiper, f, 50.0e3);
            n.capacitor (wiper, f, 22.0e-9);                // C15
            n.resistor (f, out, 10.0e3);                    // R54
            n.resistor (wiper, minus, 10.0e3);              // R53
            n.resistor (minus, out, 1.0e6);                 // R28
            n.capacitor (minus, out, 22.0e-12);             // C29
            chip (n, ground, minus, out);                   // IC4C
            n.resistor (out, ground, 8.3e3);                // what the output stage takes
            n.output (out);
        }
        {
            auto& n = output.net;
            const auto in = n.input();
            const auto a = n.node(), b = n.node(), c = n.node(), plus = n.node(), last = n.node(), d = n.node(), out = n.node();
            n.resistor (in, a, 1.0e3);                      // R33
            n.capacitor (a, b, 2.2e-6);                     // C7
            n.resistor (b, ground, 1.0e6);                  // R55
            n.resistor (b, c, switchOhms);                  // T1
            n.resistor (c, ground, 1.0e6);                  // R56
            n.capacitor (c, plus, 2.2e-6);                  // C10
            n.resistor (plus, ground, 10.0e3);              // R29
            n.resistor (plus, ground, 25.3e3);              // R20 and R21, towards the XLR output
            chip (n, plus, last, last);                     // IC4D
            n.capacitor (last, d, 47.0e-6);                 // C9
            n.resistor (d, ground, 100.0e3);                // R1
            n.resistor (d, out, 1.0e3);                     // R13
            n.resistor (out, ground, 1.0e6);            // the amp
            n.output (out);
        }
    }

    void prepare (double rate, const Controls& c)
    {
        set (c);
        forAll ([rate] (auto& s) { s.prepare (rate, {}); });
        driver.prepare (driverSteps * rate, {});
        lastIn = lastOut = dsp::circuit::Pair (0.0);
    }

    void reset (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.reset(); });
        lastIn = lastOut = dsp::circuit::Pair (0.0);
    }

    void setControls (const Controls& c)                { set (c); forAll ([] (auto& s) { s.refresh(); }); }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        const auto clean = buffer.process (volts);
        const auto driven = filters.process (drive (presence.process (clean)));
        return output.process (tone.process (inverter.process (blend.process ({ clean, driven })[0])));
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (buffer); f (presence); f (driver); f (filters); f (blend); f (inverter); f (tone); f (output); }

private:
    /** The driver turns ramps into much steeper ones, so it gets several steps between two samples. Their mean keeps what is above
        hearing from folding back. The mean alone would come late, by half the steps less one, and the last term takes that back. */
    dsp::circuit::Pair drive (dsp::circuit::Pair volts)
    {
        using dsp::circuit::Pair;
        const auto step = (volts - lastIn) * Pair (1.0 / driverSteps);
        auto sum = Pair (0.0), out = lastOut;

        for (int i = 1; i <= driverSteps; ++i)
        {
            out = driver.process (lastIn + step * Pair ((double) i));
            sum = sum + out;
        }

        const auto result = sum * Pair (1.0 / driverSteps) + (out - lastOut) * Pair (0.5 * (driverSteps - 1) / driverSteps);
        lastIn = volts;
        lastOut = out;
        return result;
    }

    /** A quarter of a TLC2264 that is driven to its limits: in how fast it can go, and in how far. */
    static void chip (dsp::circuit::Netlist& n, int plus, int minus, int out)
    {
        const auto inside = n.node(), last = n.node();
        n.port (plus, minus, dsp::circuit::Netlist::ground, inside);
        n.capacitor (inside, dsp::circuit::Netlist::ground, insideFarads);
        n.port (inside, dsp::circuit::Netlist::ground);
        n.idealOpAmp (inside, last, last);
        n.resistor (last, out, 100.0);
    }

    void set (const Controls& c)
    {
        if (c.phantom != phantom)
        {
            phantom = c.phantom;
            power (phantom ? phantomVolts : adapterVolts);
            forAll ([] (auto& s) { s.deviceChanged(); });
        }

        constexpr auto knob = 100.0e3;
        presence.setOhms (presenceLeg, 3.3e3 + knob * (1.0 - c.presence));
        driver.setOhms (driveLeg, 3.3e3 + knob * (1.0 - c.drive));
        blend.setOhms (cleanSide, knob * c.blend);
        blend.setOhms (drivenSide, knob * (1.0 - c.blend));
        blend.setOhms (levelTop, knob * (1.0 - c.level));
        blend.setOhms (levelBottom, knob * c.level);
        tone.setOhms (trebleIn, 10.0e3 + knob * (1.0 - c.treble));
        tone.setOhms (trebleOut, knob * c.treble);
        tone.setOhms (bassIn, knob * (1.0 - c.bass));
        tone.setOhms (bassOut, knob * c.bass);
    }

    /** The supply decides how far the amplifiers can go. */
    void power (double volts)
    {
        using namespace dsp::circuit;
        const auto most = 0.5 * volts;
        std::get<1> (presence.devices) = std::get<1> (driver.devices) = std::get<1> (inverter.devices) = std::get<1> (tone.devices) = Rails (bend - most, most - bend);
        std::get<1> (output.devices) = Rails (bend - most, most - bend - inputRoom);
        std::get<0> (buffer.devices) = std::get<0> (blend.devices) = OutputLimit (-most, most - inputRoom, room);
    }

    static constexpr int driverSteps = 3;
    static constexpr double adapterVolts = 8.1;         // 9 volts, less D5 and R59
    static constexpr double phantomVolts = 10.0;        // held by the Zener diode D1
    static constexpr double switchOhms = 100.0;         // SST4393, switched on
    static constexpr double bandwidth = 0.71e6, speed = 0.55e6, insideFarads = 100.0e-12;       // TLC2264
    static constexpr double bend = 0.685;               // the clamping diodes take 0.645 volts, so the output stops 40 mV before the supply
    static constexpr double room = 0.18, inputRoom = 0.8;            // the inputs do not work close to the positive supply

    static inline const dsp::circuit::SlewLimit slow { bandwidth, speed, speed, insideFarads };
    static inline const dsp::circuit::Rails rails { bend - 0.5 * adapterVolts, 0.5 * adapterVolts - bend };
    static inline const dsp::circuit::Rails follower { bend - 0.5 * adapterVolts, 0.5 * adapterVolts - bend - inputRoom };
    static inline const dsp::circuit::OutputLimit input { -0.5 * adapterVolts, 0.5 * adapterVolts - inputRoom, room };

    dsp::circuit::Section<2, dsp::circuit::OutputLimit> buffer { input };
    dsp::circuit::Section<7, dsp::circuit::SlewLimit, dsp::circuit::Rails> presence { slow, rails };
    dsp::circuit::Section<2, dsp::circuit::SlewLimit, dsp::circuit::Rails> driver { slow, rails };
    dsp::circuit::Section<10, dsp::circuit::OutputLimit, dsp::circuit::OutputLimit, dsp::circuit::OutputLimit> filters { input, input, input };
    dsp::circuit::MultiSection<3, 2, 1, dsp::circuit::OutputLimit> blend { input };
    dsp::circuit::Section<2, dsp::circuit::SlewLimit, dsp::circuit::Rails> inverter { slow, rails };
    dsp::circuit::Section<7, dsp::circuit::SlewLimit, dsp::circuit::Rails> tone { slow, rails };
    dsp::circuit::Section<4, dsp::circuit::SlewLimit, dsp::circuit::Rails> output { slow, follower };
    dsp::circuit::Pair lastIn { 0.0 }, lastOut { 0.0 };
    bool phantom = false;
    int presenceLeg = 0, driveLeg = 0, cleanSide = 0, drivenSide = 0, levelTop = 0, levelBottom = 0, trebleIn = 0, trebleOut = 0, bassIn = 0, bassOut = 0;
};
}
