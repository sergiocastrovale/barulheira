#pragma once

#include <juce_core/juce_core.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>

/** Building blocks for solving transistor pedal circuits in real time.

    A circuit is a chain: network, transistor stage, network, transistor stage, ...
    Every step is solved with Newton's method over the whole chain at once, the way SPICE
    does it, with trapezoidal integration for the capacitors. Like SPICE it takes small steps
    only where the signal moves fast. Units: volts, amperes, ohms.
*/
namespace barulheira::dsp::circuit
{
constexpr double thermalVoltage = 0.025852;     // 27 degrees C

/** Step sizes. "coarse" is one step per group of samples, "fine" is one step per sample.
    "resting" treats capacitors as open, which gives the voltages after a long silence. */
enum Step { coarse, fine, resting, stepSizes };

constexpr int groupSize = 4;

/** exp() for many values at once, accurate to 2e-10. Written so that compilers vectorise it. */
template <size_t N>
void fastExp (std::array<double, N>& values)
{
    constexpr double log2e = 1.4426950408889634, ln2 = 0.6931471805599453, shifter = 6755399441055744.0;    // 1.5 * 2^52

    for (auto& x : values)
    {
        const auto shifted = x * log2e + shifter;
        const auto r = x - (shifted - shifter) * ln2;
        const auto r2 = r * r, r4 = r2 * r2;
        const auto p = (1.0 + r) + r2 * (0.5 + r * (1.0 / 6.0))
                     + r4 * ((1.0 / 24.0 + r * (1.0 / 120.0)) + r2 * (1.0 / 720.0 + r * (1.0 / 5040.0)) + r4 * (1.0 / 40320.0));
        x = p * std::bit_cast<double> ((std::bit_cast<juce::uint64> (shifted) << 52) + 0x3ff0000000000000ull);
    }
}

/** Limits how far a junction may move in one Newton iteration (the classic SPICE rule). */
struct JunctionLimit
{
    JunctionLimit (double emission, double saturation)
        : vt (emission * thermalVoltage), critical (vt * std::log (vt / (juce::MathConstants<double>::sqrt2 * saturation))) {}

    double operator() (double next, double last) const
    {
        if (next <= critical || std::abs (next - last) <= 2.0 * vt)
            return next;

        if (last <= 0.0)
            return vt * std::log (std::max (next / vt, 1.0e-10));

        const auto step = 1.0 + (next - last) / vt;
        return step > 0.0 ? last + vt * std::log (step) : critical;
    }

    double vt, critical;
};

/** A capacitor, discretised with the trapezoidal rule: current = g * volts - history. */
struct Capacitor
{
    double farads = 0.0, volts = 0.0, amps = 0.0;
    std::array<double, stepSizes> g {};

    void setRate (double finestRate)
    {
        g = { 2.0 * farads * finestRate / groupSize, 2.0 * farads * finestRate, 1.0e-15 };
    }

    void settle (double v)                          { volts = v; amps = 0.0; }
    double history (Step step) const                { return step == resting ? 0.0 : g[step] * volts + amps; }
    void advance (double v, Step step)              { amps = g[step] * (v - volts) - amps; volts = v; }
};

//==============================================================================
/** Resistors and capacitors between two terminals, with up to three inner nodes.

    Seen from outside it is just a pair of linear equations, so the Newton loop never
    has to touch the inner nodes.
*/
class Network
{
public:
    static constexpr int left = 0, right = 1, firstInner = 2, maxInner = 3, maxCapacitors = 3, ground = 2 + maxInner;

    int resistor (int a, int b, double ohms)    { jassert (resistors < maxResistors); r[(size_t) resistors] = { a, b, 1.0 / ohms }; return resistors++; }
    void capacitor (int a, int b, double farads) { jassert (capacitors < maxCapacitors); auto& x = c[(size_t) capacitors++]; x.a = (size_t) a; x.b = (size_t) b; x.part.farads = farads; }
    void setOhms (int index, double ohms)       { r[(size_t) index].siemens = 1.0 / std::max (ohms, 1.0); }

    void prepare (double finestRate)
    {
        for (auto& x : c)
            x.part.setRate (finestRate);

        update();
    }

    /** Recomputes the terminal equations. Call after changing a resistor. */
    void update()
    {
        for (const auto step : { coarse, fine, resting })
            reduce (step);
    }

    void settle (double vLeft, double vRight)
    {
        const auto v = nodes (vLeft, vRight, resting);

        for (auto& x : c)
            x.part.settle (v[x.a] - v[x.b]);
    }

    /** Folds the capacitor memory into the constant terms. Call once per step. */
    void startStep (Step step)
    {
        const auto& m = reduced[step];
        std::array<double, size + 1> drive {};

        for (const auto& x : c)
        {
            const auto h = x.part.history (step);
            drive[x.a] += h;
            drive[x.b] -= h;
        }

        for (size_t n = 0; n < maxInner; ++n)
            innerDrive[n] = m.inverse[n][0] * drive[2] + m.inverse[n][1] * drive[3] + m.inverse[n][2] * drive[4];

        for (size_t p = 0; p < 2; ++p)
            constant[p] = -drive[p] - m.transfer[0][p] * drive[2] - m.transfer[1][p] * drive[3] - m.transfer[2][p] * drive[4];

        g = m.g;
    }

    /** Current flowing into a terminal = g[t][left] * vLeft + g[t][right] * vRight + constant[t]. */
    std::array<std::array<double, 2>, 2> g {};
    std::array<double, 2> constant {};

    double volts (int node, double vLeft, double vRight, Step step) const   { return nodes (vLeft, vRight, step)[(size_t) node]; }

    void finishStep (double vLeft, double vRight, Step step)
    {
        const auto v = nodes (vLeft, vRight, step);

        for (auto& x : c)
            x.part.advance (v[x.a] - v[x.b], step);
    }

private:
    static constexpr int size = 2 + maxInner, maxResistors = 6;

    struct Resistor { int a, b; double siemens; };
    struct Cap      { size_t a = (size_t) ground, b = (size_t) ground; Capacitor part; };
    struct Reduced
    {
        std::array<std::array<double, 2>, 2> g {};
        std::array<std::array<double, 2>, maxInner> transfer {};
        std::array<std::array<double, maxInner>, maxInner> inverse {};
    };

    std::array<double, size + 1> nodes (double vLeft, double vRight, Step step) const
    {
        const auto& t = reduced[step].transfer;
        return { vLeft, vRight,
                 t[0][0] * vLeft + t[0][1] * vRight + innerDrive[0],
                 t[1][0] * vLeft + t[1][1] * vRight + innerDrive[1],
                 t[2][0] * vLeft + t[2][1] * vRight + innerDrive[2], 0.0 };
    }

    void reduce (Step step)
    {
        // Conductance matrix. Unused inner nodes keep a 1 on the diagonal and stay at zero volts.
        std::array<std::array<double, size + 1>, size + 1> y {};

        const auto stamp = [&y] (size_t a, size_t b, double siemens)
        {
            y[a][a] += siemens;
            y[b][b] += siemens;
            y[a][b] -= siemens;
            y[b][a] -= siemens;
        };

        for (int i = 0; i < resistors; ++i)
            stamp ((size_t) r[(size_t) i].a, (size_t) r[(size_t) i].b, r[(size_t) i].siemens);

        for (const auto& x : c)
            stamp (x.a, x.b, x.part.g[step]);

        for (size_t n = 2; n < size; ++n)
            if (juce::exactlyEqual (y[n][n], 0.0))
                y[n][n] = 1.0;

        // Invert the inner part. It is diagonally dominant, so no pivoting is needed.
        auto& m = reduced[step];
        auto& inverse = m.inverse;
        std::array<std::array<double, maxInner>, maxInner> a {};
        inverse = {};

        for (size_t i = 0; i < maxInner; ++i)
        {
            inverse[i][i] = 1.0;
            for (size_t j = 0; j < maxInner; ++j)
                a[i][j] = y[i + 2][j + 2];
        }

        for (size_t k = 0; k < maxInner; ++k)
        {
            const auto scale = 1.0 / a[k][k];
            for (size_t j = 0; j < maxInner; ++j) { a[k][j] *= scale; inverse[k][j] *= scale; }

            for (size_t i = 0; i < maxInner; ++i)
            {
                if (i == k)
                    continue;

                const auto f = a[i][k];
                for (size_t j = 0; j < maxInner; ++j) { a[i][j] -= f * a[k][j]; inverse[i][j] -= f * inverse[k][j]; }
            }
        }

        for (size_t p = 0; p < 2; ++p)
        {
            for (size_t i = 0; i < maxInner; ++i)
                m.transfer[i][p] = -(inverse[i][0] * y[2][p] + inverse[i][1] * y[3][p] + inverse[i][2] * y[4][p]);

            for (size_t q = 0; q < 2; ++q)
                m.g[q][p] = y[q][p] + y[q][2] * m.transfer[0][p] + y[q][3] * m.transfer[1][p] + y[q][4] * m.transfer[2][p];
        }
    }

    int resistors = 0, capacitors = 0;
    std::array<Resistor, maxResistors> r {};
    std::array<Cap, maxCapacitors> c {};
    std::array<Reduced, stepSizes> reduced {};
    std::array<double, maxInner> innerDrive {};
};

//==============================================================================
/** An NPN common-emitter stage, optionally with diode clipping in its feedback path. */
class TransistorStage
{
public:
    struct Parts
    {
        double baseToGround, baseToSupply, feedback;    // ohms, 0 = not fitted
        double collector, emitter;                      // ohms
        double feedbackFarads;                          // treble-cut capacitor, 0 = not fitted
        double clipperFarads;                           // in series with the diode pair, 0 = no diodes
    };

    // 2N5089, the documented near equivalent of the original KT3102E.
    static constexpr double is = 5.911e-15, betaF = 1122.0, ise = 5.911e-15, ne = 1.394, earlyVolts = 62.37, betaR = 1.271;
    static constexpr double collectorBaseFarads = 2.5e-12;
    // 1N914 / 1N4148.
    static constexpr double diodeIs = 2.52e-9, diodeN = 1.752, diodeFarads = 4.0e-12;
    static constexpr double supply = 9.0;

    static constexpr size_t exponents = 4;

    explicit TransistorStage (Parts p) : parts (p)
    {
        const auto siemens = [] (double ohms) { return ohms > 0.0 ? 1.0 / ohms : 0.0; };
        gFeedback  = siemens (p.feedback);
        gCollector = siemens (p.collector);
        gEmitter   = siemens (p.emitter);
        gSupply    = siemens (p.baseToSupply);
        gBase      = siemens (p.baseToGround) + gSupply;
        clips      = p.clipperFarads > 0.0;

        // The clipping capacitor is a short circuit at the frequencies where picofarads matter,
        // so the diodes' own capacitance simply adds to the transistor's.
        strayFarads    = collectorBaseFarads + (clips ? 2.0 * diodeFarads : 0.0);
        treble.farads  = p.feedbackFarads + strayFarads;
        clipper.farads = p.clipperFarads;
    }

    void prepare (double finestRate)
    {
        rate = finestRate;
        treble.setRate (rate);
        clipper.setRate (rate);
        v = { 0.7, 4.5, 0.1, 4.5, 0.6, -3.8, 0.0 };     // a guess, close enough to find the resting point from
    }

    /** share: 1 = treble-cut capacitor fitted, 0 = lifted. Only the stray capacitance stays. */
    void setTrebleCut (double share)
    {
        treble.farads = parts.feedbackFarads * share + strayFarads;
        treble.setRate (rate);
    }

    void settle()
    {
        treble.settle (v.base - v.collector);
        clipper.settle (v.base - v.middle);
    }

    void startStep (Step step)
    {
        gTreble = treble.g[step];   hTreble = treble.history (step);
        gClipper = clipper.g[step]; hClipper = clipper.history (step);
    }

    void finishStep (Step step)
    {
        treble.advance (v.base - v.collector, step);
        clipper.advance (v.base - v.middle, step);
    }

    /** The exponentials needed next, limited to a range that cannot overflow. */
    void collectExponents (double* x) const
    {
        constexpr auto scale = 1.0 / thermalVoltage;
        x[0] = std::clamp (v.be * scale, -40.0, 80.0);
        x[1] = std::clamp (v.be * (scale / ne), -40.0, 80.0);
        x[2] = std::clamp (v.bc * scale, -40.0, 80.0);
        x[3] = std::min (std::abs (v.diodes) * (scale / diodeN), 80.0);
    }

    /** The stage as seen from its base and collector: g * (base, collector) = i. */
    struct Linear { double bb, bc, cb, cc, ib, ic; };

    /** Replaces the transistor and diodes by straight lines around the present voltages. */
    Linear linearise (const double* e)
    {
        // Transistor (Gummel-Poon with base leakage and Early effect).
        constexpr auto scale = 1.0 / thermalVoltage;
        const auto early = 1.0 - v.bc / earlyVolts;
        const auto forward = is * (e[0] - e[2]), reverse = is / betaR * (e[2] - 1.0);
        const auto ib = is / betaF * (e[0] - 1.0) + ise * (e[1] - 1.0) + reverse;
        const auto ic = forward * early - reverse;
        const auto gbBe = scale * (is / betaF * e[0] + ise / ne * e[1]), gbBc = scale * is / betaR * e[2];
        const auto gcBe = scale * is * e[0] * early, gcBc = -scale * is * e[2] * early - forward / earlyVolts - gbBc;
        const auto ib0 = ib - gbBe * v.be - gbBc * v.bc, ic0 = ic - gcBe * v.be - gcBc * v.bc;

        // Unknowns: base b, collector c, emitter e. Rows are current balances.
        const auto gf = gFeedback + gTreble;
        auto bb = gBase + gf + gbBe + gbBc,  bcol = -gf - gbBc,             bemi = -gbBe;
        auto cb = -gf + gcBe + gcBc,         cc = gCollector + gf - gcBc,   cemi = -gcBe;
        eb = -gbBe - gbBc - gcBe - gcBc;
        ec = gbBc + gcBc;
        ee = 1.0 / (gEmitter + gbBe + gcBe);
        re = ib0 + ic0;
        auto rb = gSupply * supply + hTreble - ib0;
        auto rc = gCollector * supply - hTreble - ic0;

        // The node between clipping capacitor and diodes, eliminated by hand.
        if (clips)
        {
            const auto down = 1.0 / e[3];
            gd  = diodeIs * (scale / diodeN) * (e[3] + down) + 1.0e-12;
            id0 = std::copysign (diodeIs * (e[3] - down), v.diodes) - gd * v.diodes;
            md  = 1.0 / (gClipper + gd);
            const auto gs = gClipper * gd * md;                             // capacitor and diodes in series
            const auto is0 = (gClipper * id0 - gd * hClipper) * md;         // current base -> collector at zero volts
            bb += gs; bcol -= gs; rb -= is0;
            cb -= gs; cc += gs;   rc += is0;
        }

        const auto kb = bemi * ee, kc = cemi * ee;
        return { bb - kb * eb, bcol - kb * ec, cb - kc * eb, cc - kc * ec, rb - kb * re, rc - kc * re };
    }

    /** Takes the solved voltages. Returns the largest change, including any step that was cut short. */
    double accept (double b, double c)
    {
        static const JunctionLimit limitTransistor (1.0, is), limitDiode (diodeN, diodeIs);
        const auto e = (re - eb * b - ec * c) * ee;

        auto change = std::max ({ std::abs (b - v.base), std::abs (c - v.collector), std::abs (e - v.emitter) });
        v.base = b; v.collector = c; v.emitter = e;

        const auto nextBe = limitTransistor (b - e, v.be), nextBc = limitTransistor (b - c, v.bc);
        change = std::max ({ change, std::abs (nextBe - (b - e)), std::abs (nextBc - (b - c)) });
        v.be = nextBe; v.bc = nextBc;

        if (clips)
        {
            const auto m = (gClipper * b - hClipper + gd * c - id0) * md;
            const auto wanted = m - c;
            const auto next = wanted >= 0.0 ?  limitDiode ( wanted, std::max ( v.diodes, 0.0))
                                            : -limitDiode (-wanted, std::max (-v.diodes, 0.0));
            change = std::max ({ change, std::abs (m - v.middle), std::abs (next - wanted) });
            v.middle = m; v.diodes = next;
        }

        return change;
    }

    struct Voltages { double base, collector, emitter, middle, be, bc, diodes; };
    Voltages v { 0.7, 4.5, 0.1, 4.5, 0.6, -3.8, 0.0 };

private:
    Parts parts;
    Capacitor treble, clipper;
    double rate = 192000.0;
    double gFeedback, gCollector, gEmitter, gSupply, gBase, strayFarads;
    double gTreble = 0.0, hTreble = 0.0, gClipper = 0.0, hClipper = 0.0;                                     // this step
    double eb = 0.0, ec = 0.0, ee = 0.0, re = 0.0, gd = 0.0, id0 = 0.0, md = 0.0;                            // kept between linearise() and accept()
    bool clips;
};

//==============================================================================
/** Solves networks[0], stages[0], networks[1], stages[1], ... networks[N] together.

    Each stage touches only its neighbours, so the equations form a tridiagonal system.
    The input drives the left side of the first network. The right side of the last one is
    grounded, and its first inner node is the output.
*/
template <size_t N>
class Chain
{
public:
    static constexpr int maxIterations = 24;
    static constexpr double tolerance = 5.0e-4;     // volts of movement in the last iteration; what remains after it is about 1000 times less

    /** When a collector moves further than this in one coarse step, the step is split up. */
    double fastVolts = 1.0e9;

    Chain (std::array<Network*, N + 1> n, std::array<TransistorStage*, N> s) : networks (n), stages (s) {}

    /** Finds the resting voltages, as if the pedal had been powered for a while. */
    void prepare (double finestRate)
    {
        for (auto* n : networks)
            n->prepare (finestRate);

        for (auto* s : stages)
            s->prepare (finestRate);

        start (resting);

        for (int i = 0; i < 200 && iterate (0.0) > 1.0e-10; ++i) {}

        for (size_t k = 0; k <= N; ++k)
            networks[k]->settle (leftOf (k, 0.0), rightOf (k));

        for (auto* s : stages)
            s->settle();

        outputVolts = 0.0;
        insideEdge = false;
    }

    /** Processes one group of samples in place, volts in and volts out. */
    void processGroup (double* samples)
    {
        std::array<TransistorStage::Voltages, N> before;
        for (size_t k = 0; k < N; ++k)
            before[k] = stages[k]->v;

        const auto last = outputVolts, input = samples[groupSize - 1];
        const auto isFast = [&]
        {
            for (size_t k = 0; k < N; ++k)
                if (std::abs (stages[k]->v.collector - before[k].collector) > fastVolts)
                    return true;

            return false;
        };

        // In the middle of an edge there is no point in trying a coarse step first.
        if (! insideEdge)
        {
            solve (input, coarse);
            insideEdge = isFast();
        }

        if (! insideEdge)
        {
            finish (input, coarse);

            for (int i = 0; i < groupSize; ++i)
                samples[i] = last + (outputVolts - last) * (i + 1) / groupSize;

            return;
        }

        for (size_t k = 0; k < N; ++k)
            stages[k]->v = before[k];

        for (int i = 0; i < groupSize; ++i)
        {
            solve (samples[i], fine);
            finish (samples[i], fine);
            samples[i] = outputVolts;
        }

        insideEdge = isFast();
    }

    double outputVolts = 0.0;
    bool insideEdge = false;
    int worstIterations = 0;        // for tests
    juce::int64 iterations = 0;

private:
    double leftOf (size_t k, double inputVolts) const   { return k == 0 ? inputVolts : stages[k - 1]->v.collector; }
    double rightOf (size_t k) const                     { return k == N ? 0.0 : stages[k]->v.base; }

    void start (Step step)
    {
        for (auto* n : networks)
            n->startStep (step);

        for (auto* s : stages)
            s->startStep (step);
    }

    void solve (double inputVolts, Step step)
    {
        start (step);

        auto count = 0;
        while (++count < maxIterations && iterate (inputVolts) >= tolerance) {}

        iterations += count;
        worstIterations = std::max (worstIterations, count);
    }

    void finish (double inputVolts, Step step)
    {
        outputVolts = networks[N]->volts (Network::firstInner, stages[N - 1]->v.collector, 0.0, step);

        for (size_t k = 0; k <= N; ++k)
            networks[k]->finishStep (leftOf (k, inputVolts), rightOf (k), step);

        for (auto* s : stages)
            s->finishStep (step);
    }

    /** One Newton iteration. Returns the largest voltage change. */
    double iterate (double inputVolts)
    {
        constexpr auto l = (size_t) Network::left, r = (size_t) Network::right;
        constexpr auto e = TransistorStage::exponents;
        std::array<double, e * N> exponents;

        for (size_t k = 0; k < N; ++k)
            stages[k]->collectExponents (exponents.data() + e * k);

        fastExp (exponents);

        std::array<double, 2 * N> upper, value;
        auto previousUpper = 0.0, previousValue = inputVolts;    // the input behaves like a solved row

        for (size_t k = 0; k < N; ++k)
        {
            const auto s = stages[k]->linearise (exponents.data() + e * k);
            const auto& before = *networks[k];
            const auto& after = *networks[k + 1];

            // Base row
            auto pivot = 1.0 / (s.bb + before.g[r][r] - before.g[r][l] * previousUpper);
            upper[2 * k] = s.bc * pivot;
            value[2 * k] = (s.ib - before.constant[r] - before.g[r][l] * previousValue) * pivot;

            // Collector row
            pivot = 1.0 / (s.cc + after.g[l][l] - s.cb * upper[2 * k]);
            previousUpper = upper[2 * k + 1] = after.g[l][r] * pivot;
            previousValue = value[2 * k + 1] = (s.ic - after.constant[l] - s.cb * value[2 * k]) * pivot;
        }

        auto change = 0.0, next = 0.0;

        for (size_t k = N; k-- > 0;)
        {
            const auto collector = value[2 * k + 1] - upper[2 * k + 1] * next;
            next = value[2 * k] - upper[2 * k] * collector;
            change = std::max (change, stages[k]->accept (next, collector));
        }

        return change;
    }

    std::array<Network*, N + 1> networks;
    std::array<TransistorStage*, N> stages;
};
}
