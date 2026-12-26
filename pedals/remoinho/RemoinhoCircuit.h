#pragma once

#include "dsp/GuitarSource.h"
#include "dsp/Section.h"

namespace barulheira
{
/** The circuit of a Shin-ei Uni-Vibe, Univox U-915.

    A lamp shines on four photocells. Each cell and a capacitor turn the phase of the signal, and the sum with the clean one
    has two notches. The filament needs time to glow and to cool down, and the cells take even longer to forget the light, so
    the sweep is quick upwards and slow downwards. Nothing here is an amplifier chip: every stage is a pair of transistors
    that clips on its own. Volts in, volts out. tests/spice/remoinho.py holds the same circuit for ngspice.
*/
class RemoinhoCircuit
{
public:
    static constexpr bool neverRests = true;            // for the oscillator

    static constexpr double wantedRate = 192000.0;          // the transistors bend softly, so it needs less than the overdrives
    using Source = dsp::circuit::GuitarSource::Kind;
    enum Mode { chorus, vibrato };

    /** 0...1. Speed is the foot pedal: at 0 its heel presses the switch "Cancel", and the lamp goes out. */
    struct Controls { double speed, intensity, volume; Mode mode; Source source; };

    static constexpr int cells = 4;

    RemoinhoCircuit()
    {
        {
            auto& n = front.net;
            const auto jack = guitar.add (n, n.input()), nextEmitter = n.input(), mixer = n.input(), vcc = n.supply (supplyVolts), filtered = n.node();
            const auto a = n.node(), b1 = n.node(), c1 = n.node(), e1 = n.node(), e2 = n.node(), c2 = n.node(), c3 = n.node(), e3 = n.node(), next = n.node(), clean = n.node();
            n.resistor (jack, a, 22.0e3);
            n.resistor (a, ground, 47.0e3);
            n.capacitor (a, b1, 1.0e-6);
            n.resistor (b1, e2, 1.2e6);
            n.resistor (vcc, filtered, 100.0e3);
            n.capacitor (filtered, ground, 1.0e-6);
            n.resistor (filtered, c1, 1.2e6);
            transistor (n, b1, c1, e1);                     // Q1
            transistor (n, c1, c2, e2);                     // Q2
            n.resistor (e2, ground, 6.8e3);
            n.capacitor (e2, ground, 1.0e-6);
            n.resistor (vcc, c2, 47.0e3);
            n.capacitor (c2, ground, 330.0e-12);
            transistor (n, c2, c3, e3);                     // Q3
            n.resistor (vcc, c3, 4.7e3);
            n.resistor (e3, e1, 3.3e3);
            n.resistor (e1, ground, 1.2e3);
            turn (n, c3, e3, next, 15.0e-9);
            loadOfNext (n, vcc, next, nextEmitter);
            n.capacitor (e3, clean, 1.0e-6);                // what the mixer takes
            n.resistor (clean, mixer, 100.0e3);
            n.output (next);
            n.output (e3);
        }

        stage (second.net, 220.0e-9);
        stage (third.net, 470.0e-12);

        {
            auto& n = last.net;
            const auto in = n.input(), dry = n.input(), vcc = n.supply (supplyVolts), c = n.node(), e = n.node();
            const auto b10 = n.node(), bias = n.node(), e10 = n.node(), wet = n.node(), clean = n.node(), mix = n.node(), alone = n.node(), top = n.node(), out = n.node();
            pair (n, in, vcc, c, e);                        // Q8, Q9
            turn (n, c, e, b10, 4.7e-9);
            n.resistor (vcc, bias, 68.0e3);
            n.resistor (bias, ground, 47.0e3);
            n.resistor (bias, b10, 100.0e3);
            n.capacitor (bias, e10, 1.0e-6);
            transistor (n, b10, vcc, e10);                  // Q10
            n.resistor (e10, ground, 22.0e3);
            n.capacitor (e10, wet, 1.0e-6);
            n.capacitor (dry, clean, 1.0e-6);
            n.resistor (clean, mix, 100.0e3);
            n.resistor (wet, mix, 100.0e3);
            n.resistor (wet, alone, 47.0e3);
            n.resistor (alone, ground, 220.0e3);
            toMix = n.resistor (mix, top, 1.0);
            toAlone = n.resistor (alone, top, open);
            volumeTop = n.resistor (top, out, 50.0e3);
            volumeBottom = n.resistor (out, ground, 50.0e3);
            n.resistor (out, ground, 1.0e6);                // the input of what comes next
            n.output (out);
            n.output (e);
            n.output (mix);
        }
        {
            auto& n = light.net;
            const auto vcc = n.input();                     // an input, so that it can be switched on
            const auto half = n.node(), b = n.node(), n1 = n.node(), n2 = n.node(), inside = n.node(), e = n.node(), pot = n.node(), wiper = n.node();
            const auto coupled = n.node(), b13 = n.node(), c13 = n.node(), e13 = n.node();
            n.resistor (vcc, half, 3.3e3);
            n.resistor (half, ground, 4.7e3);
            n.resistor (half, b, 2.2e6);
            n.capacitor (b, n1, 1.0e-6);
            n.capacitor (n1, n2, 1.0e-6);
            n.capacitor (n2, ground, 1.0e-6);
            speedTop = n.resistor (n1, e, 1.0e4);           // 220k beside 4.7k and one half of the pot in the foot pedal
            speedBottom = n.resistor (n2, e, 1.0e4);
            transistor (n, b, vcc, inside);                 // Q11
            transistor (n, inside, vcc, e);                 // Q12
            n.resistor (inside, ground, 1.0e9);             // the matrix needs something here
            n.port (n1, n2);                                // two diodes
            n.resistor (e, ground, 4.7e3);
            n.capacitor (e, pot, 10.0e-6);
            intensityTop = n.resistor (pot, wiper, 25.0e3);
            intensityBottom = n.resistor (wiper, ground, 25.0e3);
            n.capacitor (wiper, coupled, 10.0e-6);
            n.resistor (coupled, b13, 4.7e3);
            n.resistor (b13, c13, 100.0e3);
            n.resistor (b13, ground, 47.0e3);
            cancel = n.resistor (b13, ground, open);
            transistor (n, b13, c13, e13);                  // Q13
            n.resistor (e13, ground, 150.0 + trimmerOhms);
            n.port (vcc, c13);                              // the lamp
            n.output (vcc, c13);
            n.output (e);
        }
    }

    void prepare (double rate, const Controls& c)
    {
        set (c);
        seconds = lightInterval / rate;
        glow = { 1050.0, { 3.0, 10.0, 8.0, 10.0 } };
        shine();
        light.prepare (rate / lightInterval, { Pair (lampSupply) });

        // The pedal has been on for a while, so the oscillator is in full swing: at the fastest speed it gets there soon.
        const auto calm = std::exchange (canceled, false);
        setSpeed (1.0);
        run (0.05, 0.5 * lampSupply);
        run (2.5, lampSupply);
        canceled = calm;
        setSpeed (c.speed);
        run (6.0, lampSupply);
        light.settle();
        settled = glow;
        now = target;
        setCells();

        // All bases rest at the same voltage, and so do all emitters.
        const Pair none (0.0), base = front.prepare (rate, { none, none, none })[0], emitter = last.prepare (rate, { base, none })[1];
        const auto dry = front.prepare (rate, { none, emitter, none })[1];
        second.prepare (rate, { base, emitter });
        third.prepare (rate, { base, emitter });
        last.prepare (rate, { base, dry });
        restingEmitters.fill ({ emitter, emitter });
        reset (c);
    }

    void reset (const Controls& c)
    {
        set (c);
        glow = settled;
        shine();
        now = target;
        setCells();
        forAll ([] (auto& s) { s.reset(); });
        mixed = Pair (0.0);
        emitters = restingEmitters;
        light.reset();
        untilLight = 0;
    }

    void setControls (const Controls& c)
    {
        set (c);
        forAll ([] (auto& s) { s.refresh(); });
        light.refresh();
    }

    dsp::circuit::Pair process (dsp::circuit::Pair volts)
    {
        if (untilLight-- == 0)
        {
            // Light is slow, so it is calculated less often. The cells move in a straight line between two of its steps.
            untilLight = lightInterval - 1;
            now = target;

            if (! held)
                step (lampSupply);

            for (size_t i = 0; i < cells; ++i)
                perStep[i] = (target[i] - now[i]) * (1.0 / lightInterval);

            forAll ([] (auto& s) { s.deviceChanged(); });
        }

        for (size_t i = 0; i < cells; ++i)
            now[i] += perStep[i];

        setCells();
        const auto one = front.process ({ volts, emitters[0].next(), mixed });
        const auto two = second.process ({ one[0], emitters[1].next() });
        const auto three = third.process ({ two[0], emitters[2].next() });
        const auto four = last.process ({ three[0], one[1] });
        emitters[0].add (two[1]);
        emitters[1].add (three[1]);
        emitters[2].add (four[1]);
        mixed = four[2];                                    // one step late, which 100 kilohms do not notice
        return four[0];
    }

    template <typename Function>
    void forAll (Function&& f)                          { f (front); f (second); f (third); f (last); }

    //==============================================================================
    /** For tests: the cells keep these resistances. */
    void holdCells (const std::array<double, cells>& ohms)
    {
        held = true;

        for (size_t i = 0; i < cells; ++i)
            target[i] = now[i] = 1.0 / ohms[i];
    }

    /** For tests: ohms of a photocell now. */
    double getCell (int index) const                    { return 1.0 / target[(size_t) index]; }
    double getKelvins() const                           { return glow.kelvins; }

private:
    using Pair = dsp::circuit::Pair;
    using Netlist = dsp::circuit::Netlist;
    using Bjt = dsp::circuit::Bjt;
    using Load = dsp::circuit::Load;

    /** The filament: 28 V and 40 mA when it is new. Fitted together with the cells. */
    struct Filament
    {
        static constexpr double coldOhms = 70.9, room = 300.0;
        static constexpr double radiated = 5.85e-14;        // watts per kelvin to the fourth power
        static constexpr double stored = 8.25e-6;           // joules per kelvin

        static double siemens (double kelvins)              { return 1.0 / (coldOhms * std::pow (kelvins / room, 1.2)); }

        static double next (double kelvins, double watts, double seconds)
        {
            const auto square = kelvins * kelvins;
            return juce::jmax (room, kelvins + seconds * (watts - radiated * (square * square - room * room * room * room)) / stored);
        }
    };

    /** A photocell of cadmium sulphide. Light frees charges, and they are caught again: slowly when there are few of them. That
        is why it takes so long to get dark. Fitted to what Darabundit, Wedelich and Bischoff measured on a real Uni-Vibe.
        All conductances in microsiemens. */
    struct Cell
    {
        double light, recombination, floorOhms;
        static constexpr double dark = 0.12, order = 1.698;

        double next (double free, double brightness, double seconds) const
        {
            auto x = free;

            for (int i = 0; i < 4; ++i)
            {
                const auto caught = recombination * std::pow (x, order);
                x -= (x - free - seconds * (light * brightness - caught)) / (1.0 + seconds * order * caught / x);
                x = juce::jmax (x, 1.0e-6);
            }

            return x;
        }

        double siemens (double free) const                  { return 1.0 / (1.0e6 / (free + dark) + floorOhms); }
    };

    /** They are not alike, and sit in different places around the lamp. */
    static constexpr std::array<Cell, cells> cell { {
        { 9.0e4, 15.9, 8.9e3 }, { 4.01e5, 14.7, 5.4e3 }, { 4.30e5, 20.3, 5.9e3 }, { 1.86e6, 34.7, 5.2e3 } } };

    /** A voltage of a part that is solved later. It goes on in a straight line for one step. */
    struct Ahead
    {
        Pair next() const                                   { return last + last - before; }
        void add (Pair volts)                               { before = last; last = volts; }

        Pair last { 0.0 }, before { 0.0 };
    };

    struct Glow { double kelvins; std::array<double, cells> free; };

    //==============================================================================
    static void transistor (Netlist& n, int base, int collector, int emitter)
    {
        n.port (base, emitter, base, emitter);
        n.port (base, collector, collector, emitter);
    }

    /** Two transistors as a follower that also gives the signal upside down. The capacitor carries it to the other end of the
        resistor at the input, so that hardly any current flows there. */
    static void pair (Netlist& n, int base, int vcc, int collector, int emitter)
    {
        const auto bias = n.node(), inside = n.node();
        n.resistor (vcc, bias, 100.0e3);
        n.resistor (bias, ground, 47.0e3);
        n.resistor (bias, base, 100.0e3);
        n.capacitor (bias, emitter, 1.0e-6);
        transistor (n, base, vcc, inside);
        n.resistor (inside, ground, 1.0e9);                 // the matrix needs something here
        transistor (n, inside, collector, emitter);
        n.resistor (vcc, collector, 4.7e3);
        n.resistor (emitter, ground, 4.7e3);
    }

    /** One side comes through a capacitor, the other through a photocell. */
    static void turn (Netlist& n, int collector, int emitter, int next, double farads)
    {
        const auto a = n.node(), b = n.node();
        n.capacitor (collector, next, farads);
        n.capacitor (emitter, a, 1.0e-6);
        n.port (a, b);
        n.resistor (b, next, 4.7e3);
    }

    /** What the bias of the next pair takes. That is little as long as its emitter follows, and more when it clips. */
    static void loadOfNext (Netlist& n, int vcc, int next, int emitter)
    {
        const auto bias = n.node();
        n.capacitor (emitter, bias, 1.0e-6);
        n.resistor (vcc, bias, 100.0e3);
        n.resistor (bias, ground, 47.0e3);
        n.resistor (bias, next, 100.0e3);
        n.resistor (next, ground, 290.0e6);                 // its base
    }

    static void stage (Netlist& n, double farads)
    {
        const auto in = n.input(), nextEmitter = n.input(), vcc = n.supply (supplyVolts), c = n.node(), e = n.node(), next = n.node();
        pair (n, in, vcc, c, e);
        turn (n, c, e, next, farads);
        loadOfNext (n, vcc, next, nextEmitter);
        n.output (next);
        n.output (e);
    }

    //==============================================================================
    void set (const Controls& c)
    {
        guitar.set (front, c.source);
        last.setOhms (toMix, c.mode == chorus ? 1.0 : open);
        last.setOhms (toAlone, c.mode == chorus ? open : 1.0);
        last.setOhms (volumeTop, 100.0e3 * (1.0 - c.volume));
        last.setOhms (volumeBottom, 100.0e3 * c.volume);
        light.setOhms (intensityTop, 50.0e3 * (1.0 - c.intensity));
        light.setOhms (intensityBottom, 50.0e3 * c.intensity);
        canceled = c.speed < 0.005;
        setSpeed (c.speed);
    }

    void setSpeed (double speed)
    {
        const auto pot = 4.7e3 + 100.0e3 * dsp::circuit::audioTaper (1.0 - speed), ohms = pot * 220.0e3 / (pot + 220.0e3);
        light.setOhms (speedTop, ohms);
        light.setOhms (speedBottom, ohms);
        light.setOhms (cancel, canceled ? 1.0 : open);
        light.refresh();
    }

    /** Oscillator, lamp and cells move on. */
    void step (double volts)
    {
        const auto acrossLamp = light.process ({ Pair (volts) })[0].largest();
        const auto watts = acrossLamp * acrossLamp * Filament::siemens (glow.kelvins);
        glow.kelvins = Filament::next (glow.kelvins, watts, seconds);
        const auto brightness = std::exp (23570.0 * (1.0 / 1300.0 - 1.0 / glow.kelvins));       // of the light that the cells see

        for (size_t i = 0; i < cells; ++i)
            glow.free[i] = cell[i].next (glow.free[i], brightness, seconds);

        shine();
    }

    void run (double time, double volts)
    {
        for (auto steps = juce::roundToInt (time / seconds); --steps >= 0;)
            step (volts);
    }

    void shine()
    {
        std::get<lamp> (light.devices).siemens = Pair (Filament::siemens (glow.kelvins));

        for (size_t i = 0; ! held && i < cells; ++i)
            target[i] = cell[i].siemens (glow.free[i]);
    }

    void setCells()
    {
        std::get<3> (front.devices).siemens = Pair (now[0]);
        std::get<2> (second.devices).siemens = Pair (now[1]);
        std::get<2> (third.devices).siemens = Pair (now[2]);
        std::get<2> (last.devices).siemens = Pair (now[3]);
    }

    static constexpr int ground = Netlist::ground, lightInterval = 64;
    static constexpr double supplyVolts = 17.0, lampSupply = 21.0, open = 1.0e12;
    static constexpr double trimmerOhms = 58.0;             // for the light at rest, as measured
    static constexpr size_t lamp = 4;                       // among the devices
    static inline const Bjt c828 { 2.0e-14, 250.0, 5.0, 100.0 }, c539 { 2.0e-14, 400.0, 5.0, 100.0 };
    static inline const Bjt lampDriver { 3.0e-14, 200.0, 5.0, 1.0e9 };      // Q13, as it was when lamp and cells were fitted

    dsp::circuit::GuitarSource guitar;
    dsp::circuit::MultiSection<10, 3, 2, Bjt, Bjt, Bjt, Load> front { c539, c828, c828, {} };
    dsp::circuit::MultiSection<4, 2, 2, Bjt, Bjt, Load> second { c828, c828, {} }, third { c828, c828, {} };
    dsp::circuit::MultiSection<6, 2, 3, Bjt, Bjt, Load, Bjt> last { c828, c828, {}, c828 };
    dsp::circuit::MultiSection<5, 1, 2, Bjt, Bjt, dsp::circuit::DiodePair, Bjt, Load> light { c828, c828, dsp::circuit::DiodePair (dsp::circuit::DiodePair::silicon, 1, 1), lampDriver, {} };

    int toMix = 0, toAlone = 0, volumeTop = 0, volumeBottom = 0, speedTop = 0, speedBottom = 0, intensityTop = 0, intensityBottom = 0, cancel = 0;
    Glow glow {}, settled {};
    std::array<double, cells> now {}, target {}, perStep {};        // siemens
    std::array<Ahead, 3> emitters {}, restingEmitters {};           // of the second, third and fourth pair
    Pair mixed { 0.0 };
    double seconds = 0.0;                                           // from one step of the light to the next
    int untilLight = 0;
    bool canceled = false, held = false;
};
}
