// Measures the pedals that work with time: Turbina (flanger), Saudade (echo), Neblina (reverb) and Feitio (glitches).

#include "CircuitTesting.h"

#include "Feitio.h"
#include "Reverb.h"
#include "SaudadeCircuit.h"
#include "TurbinaCircuit.h"

namespace
{
using barulheira::Ambience;
using barulheira::Feitio;
using barulheira::MicroLooper;
using barulheira::Reverb;
using barulheira::SaudadeCircuit;
using barulheira::TurbinaCircuit;
using barulheira::dsp::circuit::Pair;

const Subject turbina { "turbina", { { "rate", 35.0f }, { "regen", 50.0f } }, { { "rate", 35.0f }, { "regen", 100.0f } }, {}, 4.0 };

const Subject saudade { "saudade",
                        { { "delay", 30.0f }, { "blend", 50.0f }, { "feedback", 50.0f }, { "mod", 0.0f } },
                        { { "delay", 0.0f }, { "blend", 100.0f }, { "feedback", 75.0f }, { "mod", 0.0f } }, {}, 4.0 };

const Settings neblina { { "decay", 50.0f }, { "predelay", 0.0f }, { "mix", 100.0f }, { "low", 100.0f }, { "high", 100.0f }, { "shimmer", 0.0f }, { "verb", 0.0f }, { "mod", 0.0f } };

/** A clock of 48 kHz, delay, no spread: everything that can be counted. */
const Settings feitio { { "time", 50.0f }, { "mix", 100.0f }, { "length", 100.0f }, { "wet_modify", 0.0f }, { "clock", 90.0f }, { "loop_modify", 72.0f },
                        { "wet_mode", 1.0f }, { "routing", 0.0f }, { "loop_mode", 1.0f }, { "freeze", 0.0f }, { "spread", 0.0f }, { "overdub", 0.0f }, { "wet_on", 1.0f }, { "loop_on", 0.0f } };

juce::String at (double rate)           { return " at " + juce::String (rate); }

void within (double value, double low, double high, const juce::String& what)
{
    check (value >= low && value <= high, what + ": " + juce::String (value, 3) + ", expected " + juce::String (low, 3) + " to " + juce::String (high, 3));
}

Buffer quiet (double rate, double seconds, int channels = 2)
{
    Buffer b (channels, (int) (rate * seconds));
    b.clear();
    return b;
}

/** Adds a short soft tone burst that starts at that time. */
void addBurst (Buffer& b, double rate, double start, double hz, double seconds, float level)
{
    const auto first = (int) (start * rate), count = (int) (seconds * rate);

    for (int i = 0; i < count && first + i < b.getNumSamples(); ++i)
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            b.addSample (ch, first + i, level * (float) (std::sin (juce::MathConstants<double>::twoPi * hz * i / rate) * std::pow (std::sin (juce::MathConstants<double>::pi * i / count), 2.0)));
}

/** Middle of the energy between two times, in seconds. */
double centre (const Buffer& b, double rate, double from, double to, int ch = 0)
{
    auto sum = 0.0, moment = 0.0;

    for (int i = (int) (from * rate); i < juce::jmin (b.getNumSamples(), (int) (to * rate)); ++i)
    {
        const auto e = juce::square ((double) b.getSample (ch, i));
        sum += e;
        moment += e * i / rate;
    }

    return moment / (sum + 1.0e-30);
}

double energyDb (const Buffer& b, double rate, double from, double to, int ch = 0)
{
    const auto first = (int) (from * rate), count = (int) (to * rate) - first;
    return toDb (b.getRMSLevel (ch, first, count));
}

/** The strongest frequency between two times. */
double pitch (const Buffer& b, double rate, double from, double to, int ch = 0)
{
    constexpr int order = 16, n = 1 << order;
    const auto first = (int) (from * rate), count = juce::jmin (n, (int) (to * rate) - first);
    std::vector<float> data (2 * n, 0.0f);

    for (int i = 0; i < count; ++i)
        data[(size_t) i] = b.getSample (ch, first + i) * (float) (0.5 - 0.5 * std::cos (juce::MathConstants<double>::twoPi * i / count));

    juce::dsp::FFT (order).performFrequencyOnlyForwardTransform (data.data(), true);
    const auto best = (int) std::distance (data.begin(), std::max_element (data.begin() + 2, data.begin() + n / 2));
    const auto a = (double) data[(size_t) best - 1], c = (double) data[(size_t) best + 1], m = (double) data[(size_t) best];
    return (best + 0.5 * (a - c) / (a - 2.0 * m + c)) * rate / n;
}

/** Changes one control in the middle of a low tone. No step may be much larger than those of the sound itself. */
void noClick (const juce::String& pedal, double rate, const Settings& before, const juce::String& id, float after)
{
    Rig rig (pedal, rate, 2, 64, before);
    auto audio = sine (rate, 2, 1.6, 110.0, -12.0);
    const auto change = (int) (0.8 * rate) / 64 * 64;
    rig.run (audio, 0, change);
    rig.apply ({ { id, after } });
    rig.run (audio, change);
    const auto steady = maxStep (audio, change / 2, change), changed = maxStep (audio, change - 1, change + (int) (0.3 * rate));
    const auto later = maxStep (audio, change + (int) (0.3 * rate), audio.getNumSamples());
    const auto limit = 1.5 * juce::jmax (steady, later) + 1.0 / (0.005 * rate);
    check (changed <= limit, pedal + " " + id + " to " + juce::String (after) + " does not click, step " + juce::String (changed, 5) + ", limit " + juce::String (limit, 5) + at (rate));
}

//==============================================================================
void turbinaChecks (double rate)
{
    separateSides (turbina, rate);
    delay (turbina, rate);
    quietSwitches (turbina, rate);
    turningKnobs (turbina, rate);
    silence ("turbina", rate, turbina.loudest);
    robustness ("turbina", rate, turbina.loudest);
    blockSizeIndependence ("turbina", rate, turbina.typical, 1.0e-6);
}

void turbinaCircuit (double)
{
    // What the manual says: 0.2 to 5.5 Hz, and up to 4 ms. The shortest delay follows from the clock that somebody measured.
    for (const auto& [knob, shortest, longest, hertz] : { std::tuple { 0.0, 0.389, 4.02, 0.18 }, { 0.5, 0.393, 3.85, 0.47 }, { 1.0, 0.622, 1.71, 5.67 } })
    {
        TurbinaCircuit circuit;
        circuit.prepare (192000.0, { knob, 0.5 });
        auto low = 1.0, high = 0.0, first = 0.0, last = 0.0, before = circuit.getDelay();
        auto turns = 0;
        auto falling = false;

        for (int i = 0; i < 192000 * (knob < 1.0 ? 24 : 6); ++i)
        {
            circuit.process (Pair (0.0));

            if (i % 32 != 0)
                continue;

            const auto now = circuit.getDelay();
            low = juce::jmin (low, now);
            high = juce::jmax (high, now);

            if (std::exchange (falling, now < before) && now > before)
            {
                last = i / 192000.0;
                if (turns++ == 0)
                    first = last;
            }

            before = now;
        }

        const auto name = "turbina at rate " + juce::String (knob) + ": ";
        checkNear (low * 1000.0, shortest, 0.04 * shortest, name + "shortest delay in ms, against SPICE");
        checkNear (high * 1000.0, longest, 0.04 * longest, name + "longest delay in ms, against SPICE");
        checkNear ((turns - 1) / (last - first), hertz, 0.04 * hertz, name + "sweeps per second, against SPICE");
    }

    // The clock stands still, which ngspice can follow.
    const std::map<juce::String, double> delays { { "guitar", 0.0015 }, { "full", 0.0007 }, { "hot", 0.0035 }, { "quiet", 0.0004 }, { "bass", 0.0025 } };
    circuitAgainstSpice<TurbinaCircuit> ("turbina", { { "guitar", { 0.5, 0.6 }, -42.0 }, { "full", { 0.5, 1.0 }, -48.0 }, { "hot", { 0.5, 0.5 }, -41.0 },
                                                      { "quiet", { 0.5, 0.8 }, -30.0 }, { "bass", { 0.5, 0.0 }, -58.0 } }, 1,
                                         [&] (TurbinaCircuit& c, const juce::String& name) { c.holdDelay (delays.at (name)); });
}

//==============================================================================
void saudadeChecks (double rate)
{
    separateSides (saudade, rate);
    delay (saudade, rate);
    quietSwitches (saudade, rate);
    turningKnobs (saudade, rate);
    silence ("saudade", rate, saudade.loudest);
    robustness ("saudade", rate, with (saudade.loudest, { { "feedback", 100.0f }, { "mod", 1.0f } }));
    blockSizeIndependence ("saudade", rate, with (saudade.typical, { { "mod", 1.0f } }), 1.0e-6);

    // The manual: 30 to 550 ms.
    for (const auto& [knob, milliseconds] : { std::pair (0.0f, 30.0), { 50.0f, 290.0 }, { 100.0f, 550.0 } })
    {
        Rig rig ("saudade", rate, 2, 512, { { "delay", knob }, { "blend", 100.0f }, { "feedback", 0.0f } });
        auto audio = quiet (rate, 0.8);
        addBurst (audio, rate, 0.1, 700.0, 0.02, 0.3f);
        rig.run (audio);
        checkNear (1000.0 * (centre (audio, rate, 0.0, 0.8) - 0.11) - 1000.0 * rig.plugin.getLatencySamples() / rate, milliseconds, 1.5, "delay of saudade in ms at " + juce::String (knob) + "%" + at (rate));
    }

    // Repeats: louder with more feedback, and without end at the end of the knob, but never beyond the supply.
    const auto tail = [rate] (float feedback)
    {
        Rig rig ("saudade", rate, 1, 512, { { "delay", 0.0f }, { "blend", 100.0f }, { "feedback", feedback } });
        auto audio = quiet (rate, 6.0, 1);
        addBurst (audio, rate, 0.1, 440.0, 0.05, 0.3f);
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 6.0f, "saudade stays inside its supply at feedback " + juce::String (feedback) + at (rate));
        return energyDb (audio, rate, 5.0, 6.0);
    };
    check (tail (50.0f) < -100.0, "repeats of saudade die away at half feedback" + at (rate));
    within (tail (100.0f), -20.0, 6.0, "saudade oscillates at full feedback, level in dB" + at (rate));

    // Modulation bends the pitch a little, both ways.
    Rig rig ("saudade", rate, 1, 512, { { "delay", 100.0f }, { "blend", 100.0f }, { "feedback", 0.0f }, { "mod", 1.0f } });
    auto audio = sine (rate, 1, 5.0, 500.0, -12.0);
    rig.run (audio);
    auto low = 1.0e6, high = 0.0;
    for (auto t = 1.0; t < 4.7; t += 0.1)
    {
        const auto now = pitch (audio, rate, t, t + 0.3);
        low = juce::jmin (low, now);
        high = juce::jmax (high, now);
    }
    within (1200.0 * std::log2 (high / 500.0), 20.0, 60.0, "modulation of saudade upwards in cents" + at (rate));
    within (-1200.0 * std::log2 (low / 500.0), 20.0, 60.0, "modulation of saudade downwards in cents" + at (rate));
}

void saudadeCircuit (double)
{
    circuitAgainstSpice<SaudadeCircuit> ("saudade", { { "guitar", { 0.0, 0.5, 0.6, false }, -44.0 }, { "wet", { 0.02, 1.0, 0.8, false }, -31.0 },
                                                      { "hot", { 0.0, 1.0, 0.3, false }, -46.0 }, { "quiet", { 0.01, 0.7, 0.0, false }, -34.0 } }, 1);

    // The Deluxe Memory Man's designer published in 1978 what a calibrated unit measures after its delay chips.
    const auto received = [] (double knob, double hz)
    {
        SaudadeCircuit circuit;
        circuit.prepare (192000.0, { knob, 0.5, 0.0, false });
        for (int i = 0; i < 192000 * 12 / 10; ++i)
            circuit.process (Pair (0.2 * std::sin (juce::MathConstants<double>::twoPi * hz * i / 192000.0)));
        return toDb (circuit.getReceivedLevel());
    };

    const auto longest = received (1.0, 700.0), shortest = received (0.0, 700.0);
    within (received (1.0, 2500.0) - longest, -2.5, 1.0, "longest delay, 2.5 kHz against 700 Hz, sheet: flat");
    within (received (1.0, 3200.0) - longest, -6.0, -2.0, "longest delay, 3.2 kHz against 700 Hz, sheet: -3 dB");
    within (received (0.0, 2500.0) - shortest, 1.0, 4.0, "shortest delay, 2.5 kHz against 700 Hz, sheet: +3 dB");
    check (received (0.0, 4500.0) - shortest < -8.0, "shortest delay rolls off above 3.5 kHz");
}

//==============================================================================
/** Reverb time in one octave: seconds for 60 dB, from the first 25 dB after the sound stops. */
double decayTime (double rate, const Settings& changes, double hz, double expected)
{
    Rig rig ("neblina", rate, 2, 512, with (neblina, changes));
    const auto length = 0.4 + 0.5 * expected;
    auto audio = noise (2, (int) (rate * length), 0.5f);
    audio.clear ((int) (0.2 * rate), audio.getNumSamples() - (int) (0.2 * rate));
    rig.run (audio);

    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> band (juce::dsp::IIR::Coefficients<float>::makeBandPass (rate, (float) hz, 2.0f));
    band.prepare ({ rate, (juce::uint32) audio.getNumSamples(), 2 });
    juce::dsp::AudioBlock<float> block (audio);
    band.process (juce::dsp::ProcessContextReplacing<float> (block));

    // Energy from here to the end, less sensitive to single echoes than the level.
    const auto first = 0.25, second = 0.25 + 25.0 / 60.0 * expected, width = 0.04 + 0.05 * expected;
    const auto level = [&] (double t) { return juce::Decibels::gainToDecibels (audio.getRMSLevel (0, (int) (t * rate), (int) (width * rate)) + audio.getRMSLevel (1, (int) (t * rate), (int) (width * rate)), -200.0f); };
    return 60.0 * (second - first) / (level (first) - level (second));
}

void neblinaChecks (double rate)
{
    const auto loudest = with (neblina, { { "decay", 100.0f }, { "shimmer", 100.0f }, { "mod", 2.0f } });

    for (const auto verb : { 0.0f, 1.0f, 2.0f })
    {
        const auto name = juce::StringArray { "plate", "room", "spring" }[(int) verb];
        const Settings type { { "verb", verb } };
        silence ("neblina", rate, with (loudest, type));
        robustness ("neblina", rate, with (loudest, type));
        blockSizeIndependence ("neblina", rate, with (with (neblina, type), { { "shimmer", 50.0f }, { "mod", 1.0f }, { "mix", 50.0f } }), 1.0e-6);

        for (const auto decay : { 0.0f, 40.0f })
        {
            const auto wanted = (double) Reverb::decaySeconds ((int) verb, 0.01f * decay);
            const auto measured = decayTime (rate, with (type, { { "decay", decay } }), 1000.0, wanted);
            within (measured / wanted, 0.8, 1.25, name + ": decay against " + juce::String (wanted, 2) + " s" + at (rate));
        }

        // High and Low take away from the tail what they are named after.
        const auto wanted = (double) Reverb::decaySeconds ((int) verb, 0.5f);
        const auto highs = verb > 1.0f ? 2500.0 : 6000.0;
        const auto bright = decayTime (rate, type, highs, wanted), dark = decayTime (rate, with (type, { { "high", 0.0f } }), highs, 0.4 * wanted);
        check (dark < 0.6 * bright, name + ": High damps the highs, " + juce::String (dark, 2) + " s against " + juce::String (bright, 2) + " s" + at (rate));
        const auto full = decayTime (rate, type, 100.0, wanted), thin = decayTime (rate, with (type, { { "low", 0.0f } }), 100.0, 0.4 * wanted);
        check (thin < 0.75 * full, name + ": Low damps the lows, " + juce::String (thin, 2) + " s against " + juce::String (full, 2) + " s" + at (rate));

        // A long loud chord with everything at its end.
        Rig rig ("neblina", rate, 2, 512, with (loudest, type));
        auto audio = noise (2, (int) (rate * 8.0), 0.25f);
        for (const auto hz : { 110.0, 165.0, 440.0 })
            for (int ch = 0; ch < 2; ++ch)
                audio.addFrom (ch, 0, sine (rate, 1, 8.0, hz, -12.0), 0, 0, audio.getNumSamples());
        rig.run (audio);
        check (audio.getMagnitude (0, audio.getNumSamples()) < 6.0f, name + " stays in bounds with everything at its end, " + juce::String (audio.getMagnitude (0, audio.getNumSamples()), 2) + at (rate));

        // Both sides differ, so it sounds wide.
        auto product = 0.0;
        for (int i = audio.getNumSamples() / 2; i < audio.getNumSamples(); ++i)
            product += audio.getSample (0, i) * audio.getSample (1, i);
        const auto half = audio.getNumSamples() / 2;
        check (std::abs (product / half / (audio.getRMSLevel (0, half, half) * audio.getRMSLevel (1, half, half))) < 0.4, name + " is wide" + at (rate));
    }

    // Shimmer: an octave up, an octave and a fifth up, an octave down.
    for (const auto& [verb, ratio] : { std::pair (0.0f, 2.0), { 1.0f, 3.0 }, { 2.0f, 0.5 } })
    {
        const auto share = [&, verb = verb, ratio = ratio] (float amount)
        {
            auto sum = 0.0;
            for (const auto hz : { 311.0, 370.0, 466.0 })
            {
                Rig rig ("neblina", rate, 1, 512, with (neblina, { { "verb", verb }, { "shimmer", amount }, { "mod", 1.0f } }));
                auto audio = sine (rate, 1, 3.0, hz, -12.0);
                rig.run (audio);
                std::vector<float> data (1 << 17, 0.0f);
                const auto step = juce::jmax (1, juce::roundToInt (rate / 48000.0));
                for (int i = 0; i < 1 << 16; ++i)
                    data[(size_t) i] = audio.getSample (0, juce::jmax (0, audio.getNumSamples() - ((1 << 16) - i) * step)) * (float) std::pow (std::sin (juce::MathConstants<double>::pi * i / (1 << 16)), 2.0);
                juce::dsp::FFT (16).performFrequencyOnlyForwardTransform (data.data(), true);
                const auto power = [&] (double f)
                {
                    auto p = 0.0;
                    for (auto k = (int) (0.95 * f * step / rate * (1 << 16)); k < (int) (1.05 * f * step / rate * (1 << 16)); ++k)
                        p += juce::square ((double) data[(size_t) k]);
                    return p;
                };
                sum += 10.0 * std::log10 (power (hz * ratio) / power (hz)) / 3.0;
            }
            return sum;
        };

        const auto without = share (0.0f), much = share (100.0f);
        within (much, -20.0, 3.0, "shimmer x" + juce::String (ratio) + " against the note in dB" + at (rate));
        check (without < -45.0, "no shimmer when it is off, " + juce::String (without, 1) + " dB" + at (rate));
    }

    // Nothing of the reverb at the start of Mix, nothing else at its end, and the same amounts at three o'clock.
    const auto input = noise (2, (int) (0.3 * rate), 0.3f);
    auto dry = input;
    Rig ("neblina", rate, 2, 512, with (neblina, { { "mix", 0.0f } })).run (dry);
    check (maxDifference (dry, input) < 1.0e-6, "mix at 0% is the clean signal" + at (rate));

    auto click = quiet (rate, 0.5);
    for (int ch = 0; ch < 2; ++ch)
        click.setSample (ch, 100, 1.0f);
    auto wet = click;
    Rig ("neblina", rate, 2, 512, with (neblina, { { "predelay", 70.0f } })).run (wet);
    const auto before = (int) (Reverb::preDelaySeconds (0.7f) * rate);
    check (wet.getMagnitude (0, 100 + before - 8) < 1.0e-4f && wet.getMagnitude (100 + before - 8, (int) (0.02 * rate)) > 0.01f, "the pre-delay is what it should be" + at (rate));

    for (const auto& [id, to] : { std::pair ("verb", 2.0f), { "verb", 1.0f }, { "decay", 90.0f }, { "predelay", 80.0f }, { "shimmer", 100.0f }, { "mod", 2.0f }, { "on", 0.0f } })
        noClick ("neblina", rate, with (neblina, { { "predelay", 20.0f } }), id, to);
}

//==============================================================================
/** Records a burst, loops it and returns what the looper makes of it. The loop starts to play at "seconds". */
Buffer loopOf (double rate, const Settings& changes, double hz, double burstLength, double seconds, double after)
{
    Rig rig ("feitio", rate, 2, 64, with (with (feitio, { { "wet_on", 0.0f } }), changes));
    auto audio = quiet (rate, seconds + after);
    addBurst (audio, rate, seconds - 0.1 - burstLength, hz, burstLength, 0.3f);
    const auto start = (int) (seconds * rate) / 64 * 64;
    rig.run (audio, 0, start);
    rig.apply ({ { "loop_on", 1.0f } });
    rig.run (audio, start);
    return audio;
}

void feitioChecks (double rate)
{
    const auto loudest = with (feitio, { { "wet_modify", 100.0f }, { "routing", 1.0f }, { "loop_on", 1.0f }, { "overdub", 1.0f }, { "time", 10.0f }, { "mix", 50.0f } });
    silence ("feitio", rate, loudest);

    for (const auto wet : { 0.0f, 1.0f, 2.0f })
    {
        robustness ("feitio", rate, with (loudest, { { "wet_mode", wet }, { "loop_mode", wet } }));
        blockSizeIndependence ("feitio", rate, with (feitio, { { "wet_mode", wet }, { "wet_modify", 60.0f }, { "time", 20.0f }, { "spread", 1.0f }, { "clock", 40.0f } }), 1.0e-6);
    }

    // The clean signal goes around everything.
    const auto input = noise (2, (int) (0.3 * rate), 0.3f);
    auto dry = input;
    Rig ("feitio", rate, 2, 512, with (feitio, { { "mix", 0.0f } })).run (dry);
    check (maxDifference (dry, input) < 1.0e-6, "mix at 0% is the clean signal" + at (rate));

    // The clock sets every time: delays, and the length of a loop of 64000 samples.
    for (const auto& [knob, hertz] : { std::pair (100.0f, 64000.0), { 80.0f, 32000.0 }, { 60.0f, 16000.0 } })
    {
        check (juce::exactlyEqual (Feitio::clockRate (0.01f * knob), hertz), "clock at " + juce::String (knob) + "%");
        Rig rig ("feitio", rate, 2, 512, with (feitio, { { "clock", knob }, { "time", 40.0f } }));
        auto audio = quiet (rate, 1.0);
        addBurst (audio, rate, 0.05, 500.0, 0.02, 0.3f);
        rig.run (audio);
        checkNear (1000.0 * (centre (audio, rate, 0.0, 1.0) - 0.06), 1000.0 * Ambience::delayTicks (0.4f) / hertz, 1.0, "delay of feitio in ms with a clock of " + juce::String (hertz) + at (rate));

        const auto length = MicroLooper::loopTicks / hertz;
        const auto loop = loopOf (rate, { { "clock", knob } }, 500.0, 0.05, 0.5, 2.2 * length);
        const auto first = 0.5 + length - 0.125;
        checkNear (centre (loop, rate, first - 0.1, first + 0.1), first, 0.003, "first time around, in s, clock " + juce::String (hertz) + at (rate));
        checkNear (centre (loop, rate, first + length - 0.1, first + length + 0.1), first + length, 0.003, "second time around, in s, clock " + juce::String (hertz) + at (rate));
        check (energyDb (loop, rate, 0.51, first - 0.1) < -70.0, "the loop has nothing else in it" + at (rate));
    }

    // Tape speeds change the pitch, and stretching does not.
    for (const auto& [modify, ratio] : { std::pair (100.0f, 4.0), { 85.0f, 2.0 }, { 55.0f, 0.5 }, { 30.0f, 1.0 }, { 10.0f, 2.0 } })
    {
        const auto loop = loopOf (rate, { { "loop_modify", modify }, { "clock", 70.0f } }, 500.0, 2.0, 2.3, 3.0);
        checkNear (std::abs (MicroLooper::tapeSpeed (0.01f * modify)), ratio, 1.0e-6, "tape speed at " + juce::String (modify) + "%");
        auto loudestPart = 2.4;
        for (auto t = 2.4; t < 4.9; t += 0.1)
            if (energyDb (loop, rate, t, t + 0.3) > energyDb (loop, rate, loudestPart, loudestPart + 0.3))
                loudestPart = t;
        checkNear (pitch (loop, rate, loudestPart, loudestPart + 0.3), 500.0 * ratio, 12.0 * ratio, "pitch of the tape at " + juce::String (modify) + "%" + at (rate));
    }

    const auto stretched = loopOf (rate, { { "loop_mode", 2.0f }, { "loop_modify", 80.0f }, { "clock", 70.0f }, { "length", 60.0f } }, 500.0, 2.0, 2.3, 4.0);
    checkNear (pitch (stretched, rate, 5.0, 6.2), 500.0, 25.0, "stretching keeps the pitch" + at (rate));

    // A slower clock plays a loop deeper.
    {
        Rig rig ("feitio", rate, 2, 64, with (feitio, { { "clock", 100.0f }, { "wet_on", 0.0f } }));
        auto audio = sine (rate, 2, 2.4, 600.0, -12.0);
        const auto start = (int) (1.1 * rate) / 64 * 64;
        audio.clear (start, audio.getNumSamples() - start);
        rig.run (audio, 0, start);
        rig.apply ({ { "loop_on", 1.0f }, { "clock", 80.0f } });
        rig.run (audio, start);
        checkNear (pitch (audio, rate, 1.3, 2.3), 300.0, 4.0, "half the clock is half the pitch" + at (rate));
    }

    // Slip: speed in semitones, half speed in the middle.
    for (const auto& [modify, ratio] : { std::pair (50.0f, 0.5), { 75.0f, 1.0 }, { 100.0f, 2.0 }, { 0.0f, 2.0 } })
    {
        Rig rig ("feitio", rate, 2, 512, with (feitio, { { "wet_mode", 2.0f }, { "wet_modify", modify }, { "time", 100.0f } }));
        auto audio = sine (rate, 2, 2.0, 500.0, -12.0);
        rig.run (audio);
        checkNear (pitch (audio, rate, 1.0, 2.0), 500.0 * ratio, 0.012 * 500.0 * ratio + 3.0, "slip at " + juce::String (modify) + "%" + at (rate));
    }

    // Repeats: gone without feedback, for ever with all of it, and as loud after many as after one.
    for (const auto spread : { 0.0f, 1.0f })
    {
        Rig rig ("feitio", rate, 2, 512, with (feitio, { { "wet_modify", 100.0f }, { "time", 30.0f }, { "spread", spread } }));
        auto audio = quiet (rate, 6.0);
        addBurst (audio, rate, 0.05, 500.0, 0.04, 0.3f);
        rig.run (audio);
        checkNear (energyDb (audio, rate, 4.0, 6.0), energyDb (audio, rate, 1.0, 3.0), 0.5, "full feedback keeps its level, spread " + juce::String (spread) + at (rate));
        checkNear (energyDb (audio, rate, 1.0, 5.0, 0), energyDb (audio, rate, 1.0, 5.0, 1), 0.5, "both sides alike, spread " + juce::String (spread) + at (rate));
    }

    // Freezing keeps what is there and lets nothing new in.
    for (const auto wet : { 0.0f, 1.0f, 2.0f })
    {
        Rig rig ("feitio", rate, 2, 64, with (feitio, { { "wet_mode", wet }, { "wet_modify", 40.0f }, { "time", 40.0f } }));
        auto audio = sine (rate, 2, 5.0, 500.0, -20.0);
        const auto start = (int) (1.0 * rate) / 64 * 64;
        rig.run (audio, 0, start);
        rig.apply ({ { "freeze", 1.0f } });
        audio.clear (start + (int) (0.1 * rate), audio.getNumSamples() - start - (int) (0.1 * rate));
        rig.run (audio, start);
        const auto early = energyDb (audio, rate, 1.5, 2.5), late = energyDb (audio, rate, 4.0, 5.0);
        check (early > -50.0, "frozen sound is there, mode " + juce::String (wet) + ", " + juce::String (early, 1) + " dB" + at (rate));
        checkNear (late, early, 0.6, "frozen sound stays, mode " + juce::String (wet) + at (rate));
    }

    // Routing: a loop that goes through the wet channel is only heard through it.
    for (const auto route : { 0.0f, 1.0f, 2.0f })
    {
        const auto loop = loopOf (rate, { { "wet_on", 1.0f }, { "routing", route }, { "time", 40.0f }, { "wet_modify", 0.0f }, { "clock", 100.0f } }, 500.0, 0.05, 1.05, 1.0);
        // The burst comes around after 0.875 s, and once more after the delay if it goes through the wet channel.
        const auto direct = energyDb (loop, rate, 1.88, 1.96), echoed = energyDb (loop, rate, 1.96, 2.04);
        if (route < 0.5f)
            check (direct > -40.0, "the loop is heard directly" + at (rate));
        else
            check (echoed > direct + 20.0, "the loop is only heard through the delay, " + juce::String (direct, 1) + " and " + juce::String (echoed, 1) + " dB" + at (rate));
    }

    // Overdubbing adds to the loop, and what was there stays.
    {
        Rig rig ("feitio", rate, 2, 64, with (feitio, { { "clock", 100.0f }, { "wet_on", 0.0f } }));
        auto audio = quiet (rate, 4.3);
        addBurst (audio, rate, 0.6, 500.0, 0.05, 0.3f);
        addBurst (audio, rate, 1.3, 1000.0, 0.05, 0.3f);
        const auto start = (int) (1.1 * rate) / 64 * 64, stop = (int) (1.6 * rate) / 64 * 64;
        rig.run (audio, 0, start);
        rig.apply ({ { "loop_on", 1.0f }, { "overdub", 1.0f } });
        rig.run (audio, start, stop);
        rig.apply ({ { "overdub", 0.0f } });
        rig.run (audio, stop);
        checkNear (pitch (audio, rate, 3.27, 3.38), 1000.0, 40.0, "the new note goes round" + at (rate));
        checkNear (pitch (audio, rate, 3.57, 3.68), 500.0, 40.0, "the old note as well" + at (rate));
        checkNear (energyDb (audio, rate, 3.25, 3.40), energyDb (audio, rate, 3.55, 3.70), 1.0, "both as loud as they were played" + at (rate));
    }

    // Env: repeats a slice while it hears playing.
    {
        Rig rig ("feitio", rate, 2, 64, with (feitio, { { "clock", 100.0f }, { "wet_on", 0.0f }, { "loop_mode", 0.0f }, { "length", 40.0f }, { "loop_modify", 60.0f } }));
        const auto play = [&] (float level)
        {
            Buffer audio (2, (int) (2.6 * rate));
            // A rising tone tells which place of the loop is playing.
            for (int i = 0; i < audio.getNumSamples(); ++i)
                for (int ch = 0; ch < 2; ++ch)
                    audio.setSample (ch, i, i < 1.1 * rate ? 0.3f * (float) std::sin (juce::MathConstants<double>::twoPi * (300.0 + 400.0 * i / rate) * i / rate) : level * (float) std::sin (0.2 * i));
            const auto start = (int) (1.1 * rate) / 64 * 64;
            rig.apply ({ { "loop_on", 0.0f } });
            rig.run (audio, 0, start);
            rig.apply ({ { "loop_on", 1.0f } });
            rig.run (audio, start);
            return pitch (audio, rate, 1.55, 1.6) / pitch (audio, rate, 1.25, 1.3);
        };
        check (play (0.0f) > 1.2, "env goes on without playing" + at (rate));
        within (play (0.2f), 0.9, 1.1, "env stays where it is while playing" + at (rate));
    }

    for (const auto& [id, to] : { std::pair ("wet_mode", 0.0f), { "wet_mode", 2.0f }, { "time", 90.0f }, { "freeze", 1.0f }, { "spread", 1.0f }, { "wet_on", 0.0f }, { "loop_on", 1.0f }, { "routing", 2.0f } })
        noClick ("feitio", rate, with (feitio, { { "wet_modify", 50.0f }, { "mix", 60.0f } }), id, to);

    for (const auto& [id, to] : { std::pair ("loop_mode", 2.0f), { "loop_mode", 0.0f }, { "length", 40.0f }, { "loop_modify", 20.0f }, { "spread", 1.0f }, { "overdub", 1.0f }, { "loop_on", 0.0f } })
        noClick ("feitio", rate, with (feitio, { { "wet_on", 0.0f }, { "loop_on", 1.0f }, { "mix", 60.0f } }), id, to);
}

//==============================================================================
void cost (const juce::String& pedal, const std::vector<std::pair<juce::String, Settings>>& cases, double limit)
{
    for (const auto& [name, settings] : cases)
        processingCost (pedal, pedal + name, settings, limit);
}
}

std::vector<TestGroup> timePedalTests()
{
    const std::vector<double> rates { 44100.0, 48000.0, 96000.0, 192000.0 };

    return { { "Turbina", rates, turbinaChecks }, { "Turbina circuit", {}, turbinaCircuit },
             { "Saudade", rates, saudadeChecks }, { "Saudade circuit", {}, saudadeCircuit },
             { "Neblina", rates, neblinaChecks }, { "Feitio", rates, feitioChecks },
             { "Turbina cost", {}, [] (double) { cost ("turbina", { { "", turbina.typical } }, 5.0); } },
             { "Saudade cost", {}, [] (double) { cost ("saudade", { { "", with (saudade.typical, { { "mod", 1.0f } }) } }, 5.0); } },
             { "Neblina cost", {}, [] (double) { cost ("neblina", { { " plate", with (neblina, { { "shimmer", 50.0f }, { "mod", 2.0f } }) },
                                                                    { " room", with (neblina, { { "shimmer", 50.0f }, { "mod", 2.0f }, { "verb", 1.0f } }) },
                                                                    { " spring", with (neblina, { { "shimmer", 50.0f }, { "mod", 2.0f }, { "verb", 2.0f } }) } }, 3.0); } },
             { "Feitio cost", {}, [] (double) { cost ("feitio", { { " with everything on", with (feitio, { { "clock", 100.0f }, { "wet_mode", 0.0f }, { "loop_on", 1.0f }, { "overdub", 1.0f }, { "spread", 1.0f } }) } }, 3.0); } } };
}
