// Every amp by itself: its circuit against SPICE, its power, and what every part of the board must keep to.

#include "CircuitTesting.h"

#include "amps/altivo_103/Altivo103Circuit.h"
#include "amps/amparo_b15/AmparoB15Circuit.h"
#include "amps/amparo_svt/AmparoSVTCircuit.h"
#include "amps/angulo_530/Angulo530Circuit.h"
#include "amps/banco_2c/Banco2CCircuit.h"
#include "amps/banco_duplo/BancoDuploCircuit.h"
#include "amps/banco_quadruplo/BancoQuadruploCircuit.h"
#include "amps/banco_iii/BancoIIICircuit.h"
#include "amps/banco_iv/BancoIVCircuit.h"
#include "amps/banco_v/BancoVCircuit.h"
#include "amps/banco_estrelado/BancoEstreladoCircuit.h"
#include "amps/bom_silva/BomSilvaCircuit.h"
#include "amps/carvao_legado/CarvaoLegadoCircuit.h"
#include "amps/prateado_1484/Prateado1484Circuit.h"
#include "amps/supremo_6424/Supremo6424Circuit.h"
#include "amps/galego_800/Galego800Circuit.h"
#include "amps/politom_mini/PolitomMiniCircuit.h"
#include "amps/rendeiro_100/Rendeiro100Circuit.h"
#include "amps/sol_200s/Sol200SCircuit.h"
#include "amps/ervilha_5150/Ervilha5150Circuit.h"
#include "amps/feiticeiro_002/Feiticeiro002Circuit.h"
#include "amps/fenda_85/Fenda85Circuit.h"
#include "amps/fenda_baixista/FendaBaixistaCircuit.h"
#include "amps/fenda_baixista100/FendaBaixista100Circuit.h"
#include "amps/fenda_gemea/FendaGemeaCircuit.h"
#include "amps/fenda_palco/FendaPalcoCircuit.h"
#include "amps/fenda_principe/FendaPrincipeCircuit.h"
#include "amps/fenda_campea/FendaCampeaCircuit.h"
#include "amps/fenda_rei/FendaReiCircuit.h"
#include "amps/fenda_tweed/FendaTweedCircuit.h"
#include "amps/frito_be_100/FritoBE100Circuit.h"
#include "amps/gasoleo_vh4/GasoleoVH4Circuit.h"
#include "amps/helena_5150_3/Helena5150Circuit.h"
#include "amps/ida_mp1/IdaMP1Circuit.h"
#include "amps/laranja_120/Laranja120Circuit.h"
#include "amps/lenha_supergrupo/LenhaSupergrupoCircuit.h"
#include "amps/marechal_1959/Marechal1959Circuit.h"
#include "amps/marechal_1987/Marechal1987Circuit.h"
#include "amps/marechal_1992/Marechal1992Circuit.h"
#include "amps/marechal_45/Marechal45Circuit.h"
#include "amps/marechal_100/Marechal100Circuit.h"
#include "amps/marechal_tres/MarechalTresCircuit.h"
#include "amps/marechal_800_2203/Marechal2203Circuit.h"
#include "amps/marechal_800_2205/Marechal2205Circuit.h"
#include "amps/marechal_800_4140/Marechal4140Circuit.h"
#include "amps/lesma_147/Lesma147Circuit.h"
#include "amps/marechal_jubileu/MarechalJubileuCircuit.h"
#include "amps/marechal_jvm/MarechalJVMCircuit.h"
#include "amps/marechal_major/MarechalMajorCircuit.h"
#include "amps/orlando_jc_120/OrlandoJC120Circuit.h"
#include "amps/sol_beta/SolBetaCircuit.h"
#include "amps/sem_igual_30/SemIgual30Circuit.h"
#include "amps/shared/Blackfaces.h"
#include "amps/solnado_100/Solnado100Circuit.h"
#include "amps/voz_30/Voz30Circuit.h"
#include "dsp/Springs.h"

namespace
{
using namespace barulheira::dsp;
using circuit::Pair;

juce::String at (double rate)       { return " at " + juce::String (rate); }

//==============================================================================
struct Operation { double grid, screen, anode; };
struct Expected { double milliamps, tolerance, screenMilliamps, screenTolerance, slope, slopeTolerance; };

void triode (const juce::String& name, const circuit::TriodeType& type, double grid, double anode, double milliamps, double slope, double mu, double muTolerance = 0.1)
{
    const std::array<Pair, 2> v { Pair (grid), Pair (anode) };
    circuit::Slopes<2> s;
    circuit::Triode (type).evaluate (v.data(), s);
    const auto gm = s.slope[1][0].largest();
    checkNear (1000.0 * s.current[1].largest(), milliamps, 0.33 * milliamps, name + " plate current in mA");
    checkNear (1000.0 * gm, slope, 0.2 * slope, name + " transconductance in mA/V");
    checkNear (gm / s.slope[1][1].largest(), mu, muTolerance * mu, name + " amplification factor");
}

void pentode (const juce::String& name, const circuit::PentodeType& type, Operation o, Expected e)
{
    circuit::Pentodes tube (type, 1.0);
    const auto currents = [&] (double grid)
    {
        const std::array<Pair, 2> v { Pair (o.anode), Pair (o.screen) };
        circuit::Slopes<2> s;
        tube.grid = Pair (grid);
        tube.evaluate (v.data(), s);
        return std::array<double, 2> { 1000.0 * s.current[0].largest(), 1000.0 * s.current[1].largest() };
    };

    checkNear (currents (o.grid)[0], e.milliamps, e.tolerance, name + " anode current in mA");
    checkNear (currents (o.grid)[1], e.screenMilliamps, e.screenTolerance, name + " screen current in mA");
    checkNear ((currents (o.grid + 0.1)[0] - currents (o.grid - 0.1)[0]) / 0.2, e.slope, e.slopeTolerance, name + " transconductance in mA/V");
}

/** The tube models against the numbers that their data sheets give for typical use. */
void tubes (double)
{
    using circuit::TriodeType, circuit::PentodeType;

    // The ECC83 that the model was made from is a little weaker than the average, like many real ones.
    triode ("ECC83", TriodeType::ecc83(), -2.0, 250.0, 1.2, 1.6, 100.0);
    triode ("ECC81", TriodeType::ecc81(), -2.0, 250.0, 10.0, 5.5, 60.0);
    triode ("12AY7", TriodeType::tube12AY7(), -4.0, 250.0, 3.0, 1.75, 44.0);
    triode ("6SL7GT", TriodeType::tube6SL7(), -2.0, 250.0, 2.3, 1.6, 70.0, 0.12);          // its curves say 78 for less than 1 mA, where amps use it
    triode ("half of a 12AU7", TriodeType::tube12AU7(), -8.5, 250.0, 10.5, 2.2, 17.0);
    triode ("half of a 12BH7", TriodeType::tube12BH7(), -10.5, 250.0, 11.5, 3.1, 16.5);
    triode ("half of a 6CG7", TriodeType::tube6CG7(), -8.0, 250.0, 9.0, 2.6, 20.0);
    triode ("the triode in a 6AN8", TriodeType::tube6AN8(), -3.0, 150.0, 15.0, 4.5, 21.0);
    pentode ("EL34",   PentodeType::el34(),      { -13.5, 265.0, 250.0 }, { 100.0, 12.0, 14.9, 5.0, 11.0, 2.0 });
    pentode ("6L6GC",  PentodeType::tube6L6GC(), { -14.0, 250.0, 250.0 }, { 72.0, 8.0, 5.0, 2.0, 6.0, 0.8 });
    pentode ("5881",   PentodeType::tube5881(),  { -14.0, 250.0, 250.0 }, { 75.0, 5.0, 4.3, 1.5, 6.1, 0.6 });
    pentode ("6550",   PentodeType::tube6550(),  { -14.0, 250.0, 250.0 }, { 140.0, 8.0, 12.0, 5.0, 11.0, 1.0 });
    pentode ("6V6GT",  PentodeType::tube6V6GT(), { -12.5, 250.0, 250.0 }, { 45.0, 6.0, 4.5, 2.0, 4.1, 0.7 });
    pentode ("EL84",   PentodeType::el84(),      { -7.3, 250.0, 250.0 },  { 48.0, 6.0, 5.5, 2.0, 11.3, 2.0 });
    pentode ("6973",   PentodeType::tube6973(),  { -15.0, 250.0, 250.0 }, { 46.0, 3.5, 3.5, 1.5, 4.8, 0.8 });
    pentode ("the pentode in a 6AN8", PentodeType::tube6AN8(), { -3.0, 125.0, 125.0 }, { 1.4, 0.8, 0.4, 0.2, 2.7, 0.7 });
    pentode ("EF86",   PentodeType::ef86(),      { -2.0, 140.0, 250.0 },  { 3.0, 0.6, 0.6, 0.2, 2.0, 0.4 });
}

//==============================================================================
/** What the amp delivers to a resistor of 16 ohms, which is how its power is measured. Up to there the preamp and the
    crossing from one power tube to the other may distort by 12%, and beyond that the output tubes clip. */
template <typename Circuit, typename Controls>
void power (const juce::String& name, Controls&& controlsFor, double rated, juce::Range<double> clean, double most, int cycles = 60)
{
    constexpr circuit::SpeakerLoad resistor { 16.0, 16.0, 1.0e-6, 1.0e-6, 1.0e-3, 100.0, 1.0e-3, 1.0 };
    constexpr auto rate = Circuit::wantedRate;
    constexpr int cycle = 192;                      // 1 kHz
    const typename Circuit::Controls controls = controlsFor (&resistor);
    auto best = 0.0, highest = 0.0;

    Circuit amp;
    amp.prepare (rate, controls);

    for (auto level = 0.001; level < 1.5; level *= 1.25)
    {
        amp.reset (controls);
        auto s = 0.0, c = 0.0, total = 0.0;

        for (int i = 0; i < cycle * cycles; ++i)
        {
            const auto phase = juce::MathConstants<double>::twoPi * i / cycle;
            std::array<double, 2> volts;
            amp.process (Pair (level * std::sin (phase))).store (volts.data());
            const auto out = volts[0];

            if (i >= cycle * cycles / 2)
            {
                s += out * std::sin (phase);
                c += out * std::cos (phase);
                total += out * out;
            }
        }

        const auto n = cycle * cycles / 2.0;
        const auto watts = total / n / 16.0, tone = 2.0 * (s * s + c * c) / n / n / 16.0;
        highest = juce::jmax (highest, watts);
        if (std::sqrt (juce::jmax (0.0, watts - tone) / tone) < 0.12)
            best = juce::jmax (best, watts);
    }

    std::cout << name << ", sold as " << rated << " W: " << juce::String (best, 1) << " W with less than 12% distortion, " << juce::String (highest, 1) << " W at most" << std::endl;
    check (clean.contains (best), name + " has " + juce::String (best, 1) + " watts before it clips hard, sold as " + juce::String (rated));
    check (highest > 1.02 * best && highest < most, "more than that when it is overdriven: " + juce::String (highest, 1) + " W");
}

template <typename Rest>
void restsAt (const juce::String& name, const Rest& rest, std::vector<double> volts, double milliamps)
{
    for (size_t i = 0; i < volts.size(); ++i)
        checkNear (rest.supply[i], volts[i], 0.03 * volts[i], name + ", volts of supply " + juce::String (i) + " at rest");
    checkNear (1000.0 * rest.amperesPerTube, milliamps, 0.08 * milliamps, name + ", mA per power tube at rest");
}

using Load = const circuit::SpeakerLoad*;

/** Strong feedback that comes a step late can make a circuit oscillate far above what one hears, and no speaker is like the
    other. So every cabinet gets a short loud note, and soon after it nothing may move quickly any more. */
template <typename Circuit>
void calmWithEveryCabinet (const juce::String& name, const std::vector<typename Circuit::Controls>& settings)
{
    for (const auto rate : { 176400.0, 192000.0 })
    {
        Circuit amp;
        amp.prepare (rate, settings.front());
        auto worst = 0.0;
        juce::String where;

        for (const auto& cab : barulheira::cabTypes())
            for (size_t s = 0; s < settings.size(); ++s)
            {
                auto controls = settings[s];
                controls.speaker = &cab.load;
                amp.setControls (controls);
                amp.reset (controls);
                std::array<double, 3> last {};

                for (int i = 0; i < (int) (0.06 * rate); ++i)
                {
                    std::array<double, 2> volts;
                    amp.process (Pair (i < 0.01 * rate ? 0.3 * std::sin (juce::MathConstants<double>::twoPi * 440.0 * i / rate) : 0.0)).store (volts.data());
                    last = { volts[0], last[0], last[1] };

                    if (const auto bend = std::abs (last[0] - 2.0 * last[1] + last[2]); i > 0.055 * rate && ! (bend <= worst))
                    {
                        worst = bend;
                        where = cab.name + ", setting " + juce::String (s);
                    }
                }
            }

        std::cout << name << " after a note: moves by " << juce::String (1000.0 * worst, 3) << " mV per step at most, " << where << at (rate) << std::endl;
        check (worst < 0.05, name + " does not oscillate with any cabinet: " + juce::String (worst, 3) + " V, " + where + at (rate));
    }
}

void marechal2203Circuit (double)
{
    using C = Marechal2203Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.3, 1.0, 0.5, 0.5, 0.5, 0.5, false, nullptr });
    checkNear (amp.getRest().anodes, 470.0, 5.0, "volts at the anodes at rest");
    checkNear (1000.0 * amp.getRest().amperesPerTube, 35.0, 3.0, "mA per power tube at rest");
    power<C> ("Marechal2203", [] (Load r) { return C::Controls { 0.3, 1.0, 0.5, 0.5, 0.5, 0.5, false, r }; }, 100.0, { 90.0, 150.0 }, 220.0);
    circuitAgainstSpice<C> ("marechal_800_2203", { { "clean",  { 0.25, 0.5, 0.5, 0.5, 0.5, 0.5, false, nullptr }, -50.0 },
                                          { "crunch", { 0.5,  0.4, 0.5, 0.6, 0.6, 0.4, false, nullptr }, -47.5 },
                                          { "quiet",  { 0.4,  0.3, 0.3, 0.0, 1.0, 0.0, false, nullptr }, -32.0 },
                                          { "lead",   { 0.9,  0.7, 0.7, 0.8, 0.7, 0.7, false, nullptr }, -23.0 },
                                          { "full",   { 1.0,  1.0, 1.0, 1.0, 1.0, 1.0, false, nullptr }, -26.0 } }, 1);
}

void marechal2205Circuit (double)
{
    using C = Marechal2205Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, 0.5, true, nullptr });
    restsAt ("Marechal2205", amp.getRest(), { 367.0, 364.1, 298.8, 253.9 }, 37.8);         // Marshall's drawing of these 50 W amps has 367 and 365 V
    power<C> ("Marechal2205", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 0.0, 0.5, false, r }; }, 50.0, { 32.0, 50.0 }, 60.0);
    circuitAgainstSpice<C> ("marechal_800_2205", { { "normal", { 0.5, 0.6, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.7, 0.0, 0.5, false, nullptr }, -44.0 },
                                          { "crunch", { 0.9, 0.4, 0.7, 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 0.0, 0.8, false, nullptr }, -32.0 },
                                          { "boost",  { 0.5, 0.5, 0.5, 0.5, 0.5, 0.6, 0.5, 0.4, 0.7, 0.0, 0.5, true,  nullptr }, -23.0 },
                                          { "lead",   { 0.5, 0.5, 0.5, 1.0, 0.7, 0.7, 0.8, 0.6, 1.0, 0.0, 0.8, true,  nullptr }, -22.0 } }, 1);
}

void marechal4140Circuit (double)
{
    using C = Marechal4140Circuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0.0, false, false, 0.5, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr });
    restsAt ("Marechal4140", amp.getRest(), { 468.0, 466.0, 380.0, 348.0, 365.0 }, 38.1);     // 468 V is on Marshall's drawing
    power<C> ("Marechal4140", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0.0, false, false, 1.0, 0.5, 0.5, 0.5, 0.5, I::high1, r }; }, 120.0, { 105.0, 150.0 }, 220.0);
    circuitAgainstSpice<C> ("marechal_800_4140", { { "one",    { 0.4, 0.6, 0.5, 0.5, 0.0, false, false, 0.6, 0.0, 0.5, 0.5, 0.5, I::high1, nullptr }, -39.0 },
                                          { "bright", { 0.4, 0.7, 0.7, 0.3, 0.0, true, true, 0.7, 0.0, 0.5, 0.5, 0.5, I::high1, nullptr }, -45.0 },
                                          { "boost",  { 1.0, 0.7, 0.8, 0.4, 0.0, false, true, 1.0, 0.0, 0.5, 0.5, 0.5, I::high1, nullptr }, -28.0 },
                                          { "two",    { 0.0, 0.5, 0.5, 0.5, 0.0, false, false, 0.75, 0.5, 0.6, 0.65, 0.3, I::high2, nullptr }, -38.0 },
                                          { "loud",   { 0.0, 0.5, 0.5, 0.5, 0.0, false, false, 1.0, 1.0, 1.0, 1.0, 1.0, I::high2, nullptr }, -35.0 } }, 1);
    calmWithEveryCabinet<C> ("Marechal4140", { { 0.5, 0.5, 0.5, 0.5, 0.0, false, false, 1.0, 0.0, 0.5, 0.5, 0.5, I::high1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 0.0, true, true, 1.0, 1.0, 1.0, 1.0, 1.0, I::high1, nullptr },
                                               { 1.0, 1.0, 0.0, 0.0, 0.0, true, true, 1.0, 0.0, 0.5, 0.5, 0.5, I::high1, nullptr }, { 0.0, 0.5, 0.5, 0.5, 0.0, false, false, 0.0, 0.0, 0.5, 0.5, 0.5, I::high1, nullptr },
                                               { 0.0, 0.5, 0.5, 0.5, 0.0, false, false, 1.0, 1.0, 1.0, 0.0, 0.0, I::high2, nullptr }, { 1.0, 0.0, 0.0, 0.0, 0.0, false, true, 0.5, 1.0, 0.0, 0.0, 0.0, I::high1, nullptr },
                                               { 0.0, 0.5, 0.5, 0.5, 0.0, false, false, 0.9, 0.4, 0.6, 0.65, 0.3, I::high2, nullptr }, { 0.3, 1.0, 1.0, 1.0, 0.0, true, false, 0.8, 0.0, 0.5, 0.5, 0.5, I::low1, nullptr } });
}

void marechalJubileuCircuit (double)
{
    using C = MarechalJubileuCircuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, true, false, false, nullptr });
    restsAt ("MarechalJubileu", amp.getRest(), { 470.0, 467.2, 396.8, 355.6, 337.0 }, 39.5);   // the mains transformer of Marechal4140
    power<C> ("MarechalJubileu", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, false, false, false, r }; }, 100.0, { 100.0, 160.0 }, 220.0);
    power<C> ("MarechalJubileu, low power", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, false, false, true, r }; }, 50.0, { 45.0, 75.0 }, 110.0);
    circuitAgainstSpice<C> ("marechal_jubileu", { { "lead",   { 0.4, 0.5, 0.5, 0.6, 0.5, 0.5, 0.6, true, false, false, nullptr }, -34.0 },
                                         { "rhythm", { 0.6, 0.4, 0.7, 0.6, 0.7, 0.5, 0.5, false, false, false, nullptr }, -48.0 },
                                         { "clip",   { 0.5, 0.3, 0.5, 0.7, 0.6, 0.5, 0.7, false, true, false, nullptr }, -34.0 },
                                         { "low",    { 0.7, 0.4, 0.8, 0.7, 0.9, 0.7, 0.7, true, false, true, nullptr }, -37.0 },
                                         { "loud",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, true, false, false, nullptr }, -30.0 } }, 1);
    calmWithEveryCabinet<C> ("MarechalJubileu", { { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, true, false, false, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, true, false, false, nullptr },
                                                  { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, true, false, true, nullptr }, { 0.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, false, true, false, nullptr },
                                                  { 1.0, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, false, false, false, nullptr }, { 0.0, 0.5, 0.5, 0.5, 0.0, 0.5, 0.5, true, false, false, nullptr },
                                                  { 1.0, 0.5, 0.5, 0.5, 0.0, 0.5, 0.5, false, false, true, nullptr }, { 1.0, 0.0, 1.0, 1.0, 0.5, 1.0, 1.0, true, false, true, nullptr } });
}

void marechalMajorCircuit (double)
{
    using C = MarechalMajorCircuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, I::high1, nullptr });
    restsAt ("MarechalMajor", amp.getRest(), { 600.0, 558.8, 359.6, 337.3 }, 39.9);            // 600 V is written on a repairer's copy of the drawing
    power<C> ("MarechalMajor", [] (Load r) { return C::Controls { 0.0, 0.5, 0.5, 0.5, 0.0, 0.5, I::high2, r }; }, 200.0, { 190.0, 290.0 }, 420.0);
    circuitAgainstSpice<C> ("marechal_major", { { "bright", { 0.3, 0.5, 0.5, 0.6, 0.5, 0.0, I::high1, nullptr }, -45.0 },
                                       { "normal", { 0.8, 0.4, 0.6, 0.7, 0.0, 0.4, I::high2, nullptr }, -49.0 },
                                       { "middle", { 0.5, 0.2, 1.0, 0.5, 0.0, 0.7, I::high2, nullptr }, -42.0 },
                                       { "high",   { 1.0, 0.6, 0.7, 1.0, 1.0, 0.0, I::high1, nullptr }, -31.0 },
                                       { "loud",   { 0.0, 1.0, 1.0, 1.0, 0.0, 1.0, I::high2, nullptr }, -36.0 } }, 1);
    calmWithEveryCabinet<C> ("MarechalMajor", { { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                                { 1.0, 0.0, 0.0, 1.0, 1.0, 0.0, I::high1, nullptr }, { 0.0, 0.5, 0.5, 0.5, 0.0, 0.0, I::high1, nullptr },
                                                { 0.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, { 0.0, 0.0, 0.0, 1.0, 0.0, 1.0, I::high2, nullptr },
                                                { 1.0, 1.0, 1.0, 0.0, 0.0, 0.4, I::high2, nullptr }, { 0.0, 0.0, 1.0, 1.0, 0.3, 0.3, I::low1, nullptr } });
}

void fendaDuplaCircuit (double)
{
    using C = FendaDuplaCircuit;
    C amp;
    amp.prepare (C::wantedRate, { { 0.5, 0.5, 0.5, 0.5, 0.0, false }, 0.5, 0.0, nullptr });
    restsAt ("FendaDupla", amp.getRest(), { 460.0, 457.6, 444.9, 406.6 }, 24.7);
    power<C> ("FendaDupla", [] (Load r) { return C::Controls { { 0.5, 0.5, 0.5, 0.5, 0.0, false }, 0.5, 0.0, r }; }, 85.0, { 80.0, 120.0 }, 150.0);
    circuitAgainstSpice<C> ("fenda_dupla", { { "clean",  { { 0.3, 0.6, 0.5, 0.4, 0.0, false }, 0.5, 0.0, nullptr }, -42.0 },
                                       { "loud",   { { 0.5, 0.5, 0.7, 0.3, 0.0, false }, 0.5, 0.0, nullptr }, -38.5 },
                                       { "bright", { { 0.4, 1.0, 0.0, 0.0, 0.0, true  }, 0.5, 0.0, nullptr }, -37.5 },
                                       { "full",   { { 1.0, 1.0, 1.0, 1.0, 0.0, true  }, 0.5, 0.0, nullptr }, -31.0 } }, 1);
}

void fendaVibranteCircuit (double)
{
    using C = FendaVibranteCircuit;
    C amp;
    amp.prepare (C::wantedRate, { { 0.5, 0.5, 0.0, 0.5, 0.0, false }, 0.5, 0.0, nullptr });
    restsAt ("FendaVibrante", amp.getRest(), { 460.0, 458.0, 445.7, 407.4 }, 18.0);
    power<C> ("FendaVibrante", [] (Load r) { return C::Controls { { 0.5, 0.5, 0.0, 0.5, 0.0, false }, 0.5, 0.0, r }; }, 40.0, { 35.0, 60.0 }, 80.0);
    circuitAgainstSpice<C> ("fenda_vibrante", { { "clean", { { 0.3, 0.6, 0.5, 0.4, 0.0, false }, 0.5, 0.0, nullptr }, -45.0 },
                                         { "loud",  { { 0.5, 0.5, 0.7, 0.3, 0.0, false }, 0.5, 0.0, nullptr }, -40.5 },
                                         { "full",  { { 1.0, 1.0, 1.0, 1.0, 0.0, true  }, 0.5, 0.0, nullptr }, -35.5 } }, 1);
}

void fendaReiCircuit (double)
{
    using C = FendaReiCircuit;
    // Dwell, Mix, Tone, Volume, Treble, Bass, Middle, Speed, Intensity
    const C::Controls half { 0.0, 0.0, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, false, C::full, nullptr };
    C amp;
    amp.prepare (C::wantedRate, half);
    restsAt ("FendaRei", amp.getRest(), { 472.2, 467.0, 456.8, 371.2 }, 48.3);                  // the drawing has 465, 464 and 392 V
    power<C> ("FendaRei", [&] (Load r) { auto c = half; c.speaker = r; return c; }, 60.0, { 50.0, 85.0 }, 110.0);
    circuitAgainstSpice<C> ("fenda_rei", { { "clean",  { 0.0, 0.0, 0.5, 0.3, 0.6, 0.3, 0.5, 0.5, 0.0, false, C::full, nullptr }, -46.0 },
                                           { "record", { 0.0, 0.2, 0.3, 0.6, 0.6, 0.3, 0.5, 0.5, 0.0, true, C::full, nullptr }, -38.0 },
                                           { "mixed",  { 0.0, 0.7, 1.0, 0.5, 1.0, 0.0, 0.0, 0.5, 0.0, false, C::full, nullptr }, -42.5 },
                                           { "full",   { 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.5, 0.0, true, C::full, nullptr }, -28.5 } }, 1);
    calmWithEveryCabinet<C> ("FendaRei", { half, { 0.0, 0.0, 0.0, 1.0, 1.0, 1.0, 1.0, 0.5, 0.0, true, C::full, nullptr },
                                           { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5, 0.0, false, C::half, nullptr } });
}

void fendaPrincipeCircuit (double)
{
    using C = FendaPrincipeCircuit;
    C amp;
    amp.prepare (C::wantedRate, { { 0.5, 0.5, 0.0, 0.5, 0.0, false }, 0.5, 0.0, nullptr });
    restsAt ("FendaPrincipe", amp.getRest(), { 420.0, 406.9, 330.5, 254.1 }, 30.2);
    power<C> ("FendaPrincipe", [] (Load r) { return C::Controls { { 0.5, 0.5, 0.0, 0.5, 0.0, false }, 0.5, 0.0, r }; }, 12.0, { 12.0, 36.0 }, 50.0);
    circuitAgainstSpice<C> ("fenda_principe", { { "clean", { { 0.3, 0.6, 0.5, 0.4, 0.0, false }, 0.5, 0.0, nullptr }, -58.5 },
                                         { "loud",  { { 0.5, 0.5, 0.7, 0.3, 0.0, false }, 0.5, 0.0, nullptr }, -55.5 },
                                         { "full",  { { 1.0, 1.0, 1.0, 1.0, 0.0, false }, 0.5, 0.0, nullptr }, -36.0 } }, 1);
}

void voz30Circuit (double)
{
    using C = Voz30Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.0, 0.5, 0.5, 0.5, 0.5, C::topBoost, nullptr });
    restsAt ("Voz30", amp.getRest(), { 325.0, 319.9, 294.0, 280.8 }, 47.3);
    checkNear (amp.getRest().cathodes, 10.4, 0.5, "volts at the cathodes of the power tubes");
    power<C> ("Voz30", [] (Load r) { return C::Controls { 0.0, 0.5, 0.5, 0.5, 0.5, C::topBoost, r }; }, 30.0, { 25.0, 38.0 }, 60.0);
    circuitAgainstSpice<C> ("voz_30", { { "clean",  { 0.0, 0.35, 0.5, 0.5, 0.3, C::topBoost, nullptr }, -52.5 },
                                      { "loud",   { 0.0, 0.6,  0.6, 0.3, 0.0, C::topBoost, nullptr }, -49.5 },
                                      { "normal", { 0.6, 0.0,  0.5, 0.5, 0.5, C::normal,   nullptr }, -48.0 },
                                      { "full",   { 1.0, 1.0,  1.0, 1.0, 0.0, C::both,     nullptr }, -27.5 } }, 1);
}

void semIgual30Circuit (double)
{
    using C = SemIgual30Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 2, 0.5, 1.0, false, false, nullptr });
    restsAt ("SemIgual30", amp.getRest(), { 350.0, 339.1, 311.7, 318.2 }, 43.1);     // measured in a real one: 350, 338, 308, 317
    checkNear (amp.getRest().cathodes, 11.75, 0.6, "volts at the cathodes of the power tubes");
    power<C> ("SemIgual30", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.0, 0, 0.5, 1.0, false, false, r }; }, 30.0, { 28.0, 46.0 }, 75.0);
    power<C> ("SemIgual30 at half power", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.0, 0, 0.5, 1.0, false, true, r }; }, 15.0, { 13.0, 24.0 }, 40.0);
    circuitAgainstSpice<C> ("sem_igual_30", { { "clean",   { 0.35, 0.5, 0.5, 0.0, 0, 0.3, 1.0, false, false, nullptr }, -43.5 },
                                        { "loud",    { 0.6,  0.3, 0.6, 0.0, 0, 0.0, 0.6, false, false, nullptr }, -56.0 },
                                        { "pentode", { 0.0,  0.5, 0.5, 0.4, 3, 0.3, 1.0, true,  false, nullptr }, -40.0 },
                                        { "drive",   { 0.0,  0.5, 0.5, 0.8, 5, 0.0, 1.0, true,  true,  nullptr }, -30.0 } }, 1);
}

void solnado100Circuit (double)
{
    using C = Solnado100Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.7, 0.5, 0.5, 0.5, 0.5, 0.6, 0.5, 0.5, false, false, true, nullptr });
    restsAt ("Solnado100", amp.getRest(), { 497.0, 496.2, 382.0, 356.1, 364.5 }, 27.9);     // the drawing has 497, 495, 378, 350 and 359 V
    power<C> ("Solnado100", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, false, false, false, r }; }, 100.0, { 90.0, 160.0 }, 230.0);
    circuitAgainstSpice<C> ("solnado_100", { { "clean", { 0.7, 0.5, 0.5, 0.5, 0.5, 0.6, 0.5, 0.5, false, false, true, nullptr }, -42.5 },
                                       { "crunch", { 0.9, 0.5, 0.4, 0.7, 0.6, 0.8, 0.5, 0.8, false, true, false, nullptr }, -17.0 },
                                       { "lead", { 0.5, 0.4, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, true, true, false, nullptr }, -23.0 },
                                       { "full", { 0.5, 1.0, 0.6, 0.8, 0.7, 0.5, 1.0, 0.8, true, true, false, nullptr }, -13.0 } }, 1);
}

void ervilha5150Circuit (double)
{
    using C = Ervilha5150Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.6, 0.5, 0.5, 0.5, 0.5, 0.6, 0.5, 0.5, 0.5, false, false, true, nullptr });
    restsAt ("Ervilha5150", amp.getRest(), { 481.0, 474.5, 439.0, 315.3, 299.4 }, 26.4);
    power<C> ("Ervilha5150", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, 0.5, false, false, false, r }; }, 120.0, { 100.0, 170.0 }, 250.0);
    circuitAgainstSpice<C> ("ervilha_5150", { { "clean", { 0.6, 0.5, 0.5, 0.5, 0.5, 0.6, 0.5, 0.5, 0.5, false, false, true, nullptr }, -38.0 },
                                        { "crunch", { 0.8, 0.5, 0.4, 0.7, 0.6, 0.8, 0.5, 0.8, 0.3, false, true, false, nullptr }, -22.0 },
                                        { "lead", { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, true, false, false, nullptr }, -15.0 },
                                        { "full", { 0.5, 1.0, 0.6, 0.8, 0.7, 0.5, 1.0, 0.7, 0.9, true, false, false, nullptr }, -21.5 } }, 1);
}

void helena5150Circuit (double)
{
    using C = Helena5150Circuit;
    static constexpr C::Channel half { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5 };
    C amp;
    amp.prepare (C::wantedRate, { { C::Channel { 0.7, 0.5, 0.5, 0.5, 0.6, 0.5 }, half, half }, 0, nullptr });
    restsAt ("Helena5150", amp.getRest(), { 485.0, 476.9, 401.5, 340.9, 295.4 }, 20.1);
    power<C> ("Helena5150", [] (Load r) { return C::Controls { { C::Channel { 0.5, 0.5, 0.5, 0.5, 1.0, 0.5 }, half, half }, 0, r }; }, 100.0, { 90.0, 150.0 }, 230.0);
    circuitAgainstSpice<C> ("helena_5150_3", { { "clean", { { C::Channel { 0.7, 0.5, 0.5, 0.5, 0.6, 0.5 }, half, half }, 0, nullptr }, -36.0 },
                                        { "crunch", { { half, C::Channel { 0.7, 0.4, 0.7, 0.6, 0.8, 0.8 }, half }, 1, nullptr }, -32.5 },
                                        { "lead", { { half, half, C::Channel { 0.5, 0.5, 0.5, 0.5, 0.4, 0.5 } }, 2, nullptr }, -21.5 },
                                        { "full", { { half, half, C::Channel { 1.0, 0.6, 0.8, 0.7, 1.0, 0.9 } }, 2, nullptr }, -17.0 } }, 1);
}

void marechalJVMCircuit (double)
{
    using C = MarechalJVMCircuit;
    static constexpr C::Channel half { 0.5, 0.5, 0.5, 0.5, 0.5 };
    const auto set = [] (int channel, int mode, C::Channel knobs, double master, double presence, double resonance)
    {
        C::Controls c { { half, half, half, half }, { mode, mode, mode, mode }, channel, { master, master }, false, presence, resonance, nullptr };
        c.channels[(size_t) channel] = knobs;
        return c;
    };

    C amp;
    amp.prepare (C::wantedRate, set (C::clean, C::green, half, 0.5, 0.5, 0.5));
    restsAt ("MarechalJVM", amp.getRest(), { 460.0, 446.9, 365.0, 340.3, 287.9, 266.3, 254.6 }, 34.7);
    power<C> ("MarechalJVM", [&] (Load r) { auto c = set (C::clean, C::green, half, 1.0, 0.5, 0.5); c.speaker = r; return c; }, 100.0, { 85.0, 150.0 }, 230.0);
    circuitAgainstSpice<C> ("marechal_jvm", { { "clean",  set (C::clean, C::green, { 0.5, 0.5, 0.6, 0.5, 0.5 }, 0.4, 0.5, 0.5), -34.0 },
                                              { "pushed", set (C::clean, C::red, { 0.4, 0.4, 0.5, 0.7, 0.5 }, 0.4, 0.5, 0.7), -34.0 },
                                              { "crunch", set (C::crunch, C::orange, { 0.7, 0.5, 0.5, 0.5, 0.5 }, 0.5, 0.7, 0.5), -35.5 },
                                              { "lead",   set (C::od1, C::orange, { 0.5, 0.5, 0.5, 0.6, 0.5 }, 0.4, 0.5, 0.5), -21.5 },
                                              { "full",   set (C::od2, C::red, { 0.7, 0.8, 0.7, 0.4, 0.6 }, 0.8, 0.8, 0.8), -19.0 } }, 1);
    static constexpr C::Channel all { 1.0, 1.0, 1.0, 1.0, 1.0 };
    calmWithEveryCabinet<C> ("MarechalJVM", { set (C::od1, C::red, all, 1.0, 1.0, 1.0), set (C::od2, C::red, all, 1.0, 0.0, 0.0), set (C::clean, C::red, all, 1.0, 1.0, 0.0),
                                              set (C::crunch, C::green, half, 0.5, 0.0, 1.0) });
}

void gasoleoVH4Circuit (double)
{
    using C = GasoleoVH4Circuit;
    static constexpr C::Channel half { 0.5, 0.5, 0.5, 0.5, 0.5 };
    C amp;
    amp.prepare (C::wantedRate, { { half, half, half, half }, {}, 0, 0.5, 0.5, 0.5, nullptr });
    restsAt ("GasoleoVH4", amp.getRest(), { 463.0, 460.0, 380.0, 367.0 }, 29.0);
    power<C> ("GasoleoVH4", [] (Load r) { return C::Controls { { C::Channel { 0.4, 0.5, 0.5, 0.5, 0.5 }, half, half, half }, {}, 0, 1.0, 0.5, 0.5, r }; }, 100.0, { 85.0, 150.0 }, 230.0);
    circuitAgainstSpice<C> ("gasoleo_vh4", { { "one", { { C::Channel { 0.6, 0.5, 0.6, 0.5, 0.5 }, half, half, half }, { true, false }, 0, 0.6, 0.5, 0.5, nullptr }, -31.3 },
                                        { "two", { { half, C::Channel { 0.6, 0.6, 0.5, 0.6, 0.4 }, half, half }, {}, 1, 0.5, 0.7, 0.5, nullptr }, -27.4 },
                                        { "three", { { half, half, half, half }, {}, 2, 0.5, 0.5, 0.8, nullptr }, -27.8 },
                                        { "four", { { half, half, half, C::Channel { 0.5, 0.5, 0.5, 0.7, 0.5 } }, {}, 3, 0.4, 0.5, 0.5, nullptr }, -16.2 },
                                        { "full", { { half, half, C::Channel { 1.0, 1.0, 0.7, 0.8, 0.6 }, half }, {}, 2, 1.0, 0.9, 0.7, nullptr }, -19.2 } }, 1);
}

void banco2CCircuit (double)
{
    using C = Banco2CCircuit;
    static constexpr std::array<double, 5> flat { 0.5, 0.5, 0.5, 0.5, 0.5 }, smile { 0.8, 0.6, 0.25, 0.6, 0.75 };
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.6, 0.4, 0.5, 0.6, 0.5, 0.5, 0.5, flat, false, true, false, false, false, false, false, nullptr });
    restsAt ("Banco2C", amp.getRest(), { 480.0, 475.6, 417.3, 414.8 }, 30.8);
    power<C> ("Banco2C", [] (Load r) { return C::Controls { 0.4, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, 0.5, flat, false, false, false, false, false, false, false, r }; }, 100.0, { 85.0, 150.0 }, 230.0);
    circuitAgainstSpice<C> ("banco_2c", { { "clean", { 0.5, 0.6, 0.4, 0.5, 0.6, 0.5, 0.5, 0.5, flat, false, true, false, false, false, false, false, nullptr }, -42.0 },
                                        { "crunch", { 0.9, 0.7, 0.3, 0.5, 0.8, 0.5, 0.5, 0.7, smile, false, false, true, true, true, false, true, nullptr }, -31.5 },
                                        { "lead", { 0.7, 0.7, 0.2, 0.4, 0.5, 0.7, 0.5, 0.5, smile, true, false, true, false, false, true, true, nullptr }, -25.5 },
                                        { "full", { 1.0, 0.8, 0.4, 0.6, 1.0, 1.0, 1.0, 0.9, flat, true, true, true, true, true, true, true, nullptr }, -25.5 } }, 1);
}

void idaMP1Circuit (double)
{
    using C = IdaMP1Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.6, 0.0, 0.0, 0.0, 0.0, 0.4, false, 0.5, nullptr });
    restsAt ("IdaMP1", amp.getRest(), { 456.0, 453.0, 440.0 }, 23.4);
    power<C> ("IdaMP1", [] (Load r) { return C::Controls { 0.2, 0.4, 1.0, 0.0, 0.0, 0.0, 0.0, 0.7, true, 0.5, r }; }, 90.0, { 70.0, 135.0 }, 220.0);
    circuitAgainstSpice<C> ("ida_mp1", { { "clean", { 0.5, 0.3, 0.7, 6.0, 0.0, 4.0, 0.0, 0.5, true, 0.5, nullptr }, -35.0 },
                                         { "crunch", { 0.5, 0.4, 0.6, 0.0, -8.0, 0.0, 6.0, 0.5, false, 0.5, nullptr }, -27.0 },
                                         { "lead", { 0.8, 0.7, 0.6, 8.0, -6.0, 4.0, 4.0, 0.5, false, 0.7, nullptr }, -33.0 },
                                         { "full", { 1.0, 1.0, 1.0, 16.0, 12.0, -10.0, 12.0, 0.8, false, 0.9, nullptr }, -19.0 } }, 1);
    calmWithEveryCabinet<C> ("IdaMP1", { { 1.0, 1.0, 1.0, 16.0, 12.0, 16.0, 12.0, 1.0, false, 1.0, nullptr }, { 1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, true, 0.0, nullptr },
                                         { 0.5, 0.4, 0.5, 0.0, 0.0, 0.0, 0.0, 0.4, false, 1.0, nullptr }, { 0.5, 0.4, 0.5, 0.0, 0.0, 0.0, 0.0, 0.4, true, 0.5, nullptr } });
}

void angulo530Circuit (double)
{
    using C = Angulo530Circuit;
    using Channel = C::Controls::Channel;
    static constexpr Channel usual { 0.5, 0.5, 0.5, 0.5, 0.5 }, full { 1.0, 1.0, 1.0, 1.0, 1.0 };
    C amp;
    amp.prepare (C::wantedRate, { usual, usual, 0.5, 0.5, 0.5, C::clean, false, nullptr });
    restsAt ("Angulo530", amp.getRest(), { 456.0, 453.0, 440.0 }, 23.4);
    power<C> ("Angulo530", [] (Load r) { return C::Controls { { 0.3, 0.5, 0.5, 0.5, 1.0 }, usual, 0.5, 1.0, 0.5, C::clean, false, r }; }, 90.0, { 70.0, 135.0 }, 220.0);
    circuitAgainstSpice<C> ("angulo_530", { { "clean", { { 0.5, 0.4, 0.5, 0.6, 0.6 }, usual, 0.5, 0.5, 0.5, C::clean, true, nullptr }, -31.0 },
                                            { "crunch", { { 0.6, 0.5, 0.7, 0.5, 0.5 }, usual, 0.5, 0.5, 0.5, C::crunch, false, nullptr }, -23.0 },
                                            { "low_lead", { usual, { 0.6, 0.5, 0.4, 0.6, 0.6 }, 0.5, 0.5, 0.7, C::lowLead, false, nullptr }, -34.0 },
                                            { "high_lead", { usual, { 0.8, 0.6, 0.5, 0.7, 0.7 }, 0.8, 0.8, 0.9, C::highLead, false, nullptr }, -32.0 } }, 1);
    calmWithEveryCabinet<C> ("Angulo530", { { full, usual, 0.5, 1.0, 0.0, C::clean, true, nullptr }, { usual, usual, 0.5, 0.4, 0.0, C::crunch, false, nullptr },
                                            { usual, usual, 0.5, 0.4, 0.0, C::highLead, false, nullptr }, { usual, usual, 0.5, 0.4, 1.0, C::lowLead, false, nullptr } });
}

void bancoIIICircuit (double)
{
    using C = BancoIIICircuit;
    struct Knobs { double volume, treble, bass, middle, master, drive, leadMaster, presence; };
    struct Switches { bool two = false, lead = false, bright = false, trebleShift = false, bassShift = false, deep = false, leadBright = false, equalizer = false, half = false; };
    const auto set = [] (Knobs k, Switches s = {}, std::array<double, 5> sliders = { 0.5, 0.5, 0.5, 0.5, 0.5 })
    {
        return C::Controls { k.volume, k.treble, k.bass, k.middle, k.master, k.drive, k.leadMaster, 0.0, k.presence, sliders,
                             s.two, s.lead, s.bright, s.trebleShift, s.bassShift, s.deep, s.leadBright, s.equalizer, s.half, nullptr };
    };

    C amp;
    amp.prepare (C::wantedRate, set ({ 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5 }, { .lead = true }));
    restsAt ("BancoIII", amp.getRest(), { 480.0, 474.9, 403.2, 400.8 }, 33.9);
    const auto loud = [&] (Load r, bool half) { auto c = set ({ 0.6, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, 0.5 }, { .half = half }); c.speaker = r; return c; };
    power<C> ("BancoIII", [&] (Load r) { return loud (r, false); }, 85.0, { 75.0, 125.0 }, 190.0);
    power<C> ("BancoIII, class A", [&] (Load r) { return loud (r, true); }, 25.0, { 20.0, 40.0 }, 70.0);
    circuitAgainstSpice<C> ("banco_iii", { { "clean",  set ({ 0.5, 0.6, 0.4, 0.5, 0.6, 0.5, 0.5, 0.5 }), -33.5 },
                                           { "edge",   set ({ 0.9, 0.7, 0.3, 0.5, 0.7, 0.5, 0.5, 0.5 }, { .bright = true, .deep = true, .half = true }), -33.0 },
                                           { "crunch", set ({ 0.8, 0.7, 0.3, 0.5, 0.5, 0.5, 0.5, 0.5 }, { .two = true }), -27.5 },
                                           { "lead",   set ({ 0.7, 0.6, 0.2, 0.4, 0.5, 0.6, 0.5, 0.5 }, { .lead = true, .trebleShift = true, .leadBright = true, .equalizer = true }, { 0.8, 0.6, 0.25, 0.6, 0.75 }), -32.0 },
                                           { "both",   set ({ 0.6, 0.6, 0.3, 0.5, 0.5, 0.5, 0.5, 0.5 }, { .two = true, .lead = true, .bassShift = true }), -26.5 },
                                           { "full",   set ({ 1.0, 0.8, 0.5, 0.6, 1.0, 1.0, 1.0, 0.9 }, { .lead = true, .leadBright = true }), -29.0 } }, 1);

    // With everything at 10, the lead mode swings on at about 40 Hz, in SPICE too. At 8 it does not.
    static constexpr Knobs all { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 }, dark { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0 }, most { 0.8, 1.0, 0.5, 1.0, 0.8, 0.8, 0.8, 0.5 }, mostDark { 0.8, 1.0, 0.5, 1.0, 0.8, 0.8, 0.8, 0.0 };
    static constexpr Switches one { false, false, true, false, false, true }, oneShifted { false, false, true, true, true, true, false, true, true }, two { true, false, true, true, true, true, false, false, false },
                              lead { false, true, true, false, false, true, true }, leadShifted { false, true, true, true, true, true, true, true, true }, both { true, true, true, true, true, true, true, false, false };
    calmWithEveryCabinet<C> ("BancoIII", { set (all, one), set (dark, one), set (all, oneShifted), set (all, two), set (dark, two), set (most, lead), set (mostDark, lead), set (mostDark, leadShifted), set (most, both),
                                           set ({ 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0 }, both) });
}

void bancoIVCircuit (double)
{
    using C = BancoIVCircuit;
    // Of the mode that is on. The knobs of the others are at one half.
    struct Knobs { double gain, treble, middle, bass, presence, master, drive, level; };
    struct Switches { bool voice = false, bright = false, shift = false, midGain = false, equalizer = false, triode = false, half = false; };
    static constexpr Knobs half { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5 };
    const auto set = [] (int mode, Knobs k, Switches s = {}, std::array<double, 5> sliders = { 0.5, 0.5, 0.5, 0.5, 0.5 })
    {
        C::Controls c { { { { 0.5, 0.5, 0.5, 0.5 }, { 0.5, 0.5, 0.5, 0.5 }, { 0.5, 0.5, 0.5, 0.5 } } }, 0.5, 0.5, 0.5, 0.5, k.drive, k.level, 0.0, sliders, mode,
                        s.voice, s.voice, s.shift, s.voice, s.bright, s.shift, s.midGain, s.equalizer, s.triode, s.half, nullptr };
        c.channels[(size_t) mode] = { k.gain, k.treble, k.presence, k.master };
        (mode == C::leadMode ? c.leadBass : c.bass) = k.bass;
        (mode == C::leadMode ? c.leadMiddle : c.middle) = k.middle;
        return c;
    };

    C amp;
    amp.prepare (C::wantedRate, set (C::leadMode, half));
    restsAt ("BancoIV", amp.getRest(), { 447.5, 440.9, 385.4, 377.8 }, 41.3);
    const auto loud = [&] (Load r, Switches s) { auto k = half; k.master = k.level = 1.0; auto c = set (C::rhythmOne, k, s); c.speaker = r; return c; };
    power<C> ("BancoIV", [&] (Load r) { return loud (r, {}); }, 85.0, { 75.0, 125.0 }, 190.0);
    power<C> ("BancoIV, triode", [&] (Load r) { return loud (r, { .triode = true }); }, 70.0, { 60.0, 105.0 }, 160.0);
    circuitAgainstSpice<C> ("banco_iv", { { "clean",  set (C::rhythmOne, { 0.5, 0.6, 0.5, 0.4, 0.5, 0.6, 0.5, 0.6 }), -35.0 },
                                          { "edge",   set (C::rhythmOne, { 0.9, 0.7, 0.5, 0.3, 0.5, 0.7, 0.5, 0.7 }, { .voice = true, .half = true }), -25.5 },
                                          { "crunch", set (C::rhythmTwo, { 0.8, 0.7, 0.5, 0.3, 0.5, 0.5, 0.5, 0.5 }, { .voice = true }), -36.0 },
                                          { "mids",   set (C::rhythmTwo, { 0.6, 0.6, 0.5, 0.3, 0.5, 0.5, 0.5, 0.5 }, { .shift = true, .midGain = true, .triode = true }), -30.5 },
                                          { "lead",   set (C::leadMode, { 0.7, 0.6, 0.4, 0.2, 0.5, 0.5, 0.6, 0.5 }, { .voice = true, .bright = true, .equalizer = true }, { 0.8, 0.6, 0.25, 0.6, 0.75 }), -29.0 },
                                          { "full",   set (C::leadMode, { 1.0, 0.8, 0.6, 0.5, 0.9, 1.0, 1.0, 1.0 }, { .bright = true }), -38.0 } }, 1);

    static constexpr Knobs all { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 }, dark { 1.0, 1.0, 1.0, 1.0, 0.0, 1.0, 1.0, 1.0 };
    static constexpr Knobs shorter { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.3, 1.0 };         // or the note is still heard when this looks
    static constexpr Switches pulled { true, true, true, true, false, false, false }, sliding { true, true, false, false, true, true, true };
    calmWithEveryCabinet<C> ("BancoIV", { set (C::rhythmOne, all, pulled), set (C::rhythmOne, dark, sliding), set (C::rhythmTwo, all, pulled), set (C::rhythmTwo, dark, pulled), set (C::leadMode, all, pulled),
                                          set (C::leadMode, dark, pulled), set (C::leadMode, dark), set (C::leadMode, shorter, sliding, { 1.0, 1.0, 1.0, 1.0, 1.0 }), set (C::rhythmTwo, half) });
}

void bancoVCircuit (double)
{
    using C = BancoVCircuit;
    // Gain, master, presence, treble, middle, bass, reverb, mode, then voice, 45 watts, equalizer, its fixed curve, and the depth of that
    static constexpr C::Channel half { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, 0, false, false, false, false, 0.5 };
    const auto set = [] (int mode, C::Channel knobs, bool triode = false, std::array<double, 5> sliders = { 0.5, 0.5, 0.5, 0.5, 0.5 })
    {
        C::Controls c { { half, half, half }, mode / 3, sliders, triode, nullptr };
        knobs.mode = mode % 3;
        c.channels[(size_t) c.channel] = knobs;
        return c;
    };

    C amp;
    amp.prepare (C::wantedRate, set (C::fat, half));
    restsAt ("BancoV", amp.getRest(), { 447.5, 445.9, 373.1, 368.1 }, 41.5);
    amp.prepare (C::wantedRate, set (C::markFour, half));
    restsAt ("BancoV", amp.getRest(), { 447.5, 445.9, 409.8, 404.5 }, 41.5);
    power<C> ("BancoV", [&] (Load r) { auto k = half; k.master = 1.0; auto c = set (C::fat, k); c.speaker = r; return c; }, 90.0, { 80.0, 160.0 }, 230.0);
    circuitAgainstSpice<C> ("banco_v", { { "clean",  set (C::fat, { 0.5, 0.6, 0.5, 0.6, 0.5, 0.4, 0.0, 0, false, false, false, false, 0.5 }), -44.0 },
                                         { "tweed",  set (C::tweed, { 0.9, 0.7, 0.5, 0.7, 0.5, 0.3, 0.0, 0, true, true, false, false, 0.5 }), -21.5 },
                                         { "crunch", set (C::crunch, { 0.7, 0.5, 0.5, 0.6, 0.5, 0.4, 0.0, 0, false, false, false, false, 0.5 }), -38.0 },
                                         { "mark1",  set (C::markOne, { 0.7, 0.5, 0.5, 0.5, 0.5, 0.2, 0.0, 0, true, false, false, false, 0.5 }), -31.5 },
                                         { "iic",    set (C::twoC, { 0.7, 0.5, 0.5, 0.7, 0.4, 0.3, 0.0, 0, true, false, true, false, 0.5 }, true, { 0.8, 0.6, 0.25, 0.6, 0.75 }), -24.5 },
                                         { "iv",     set (C::markFour, { 0.6, 0.5, 0.5, 0.7, 0.4, 0.3, 0.0, 0, false, false, true, true, 0.7 }), -30.5 },
                                         { "full",   set (C::extreme, { 1.0, 1.0, 0.9, 0.8, 0.6, 0.5, 0.0, 0, true, false, false, false, 0.5 }), -29.0 } }, 1);
    static constexpr C::Channel all { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, 0, true, false, false, false, 1.0 }, lower { 1.0, 1.0, 0.0, 1.0, 1.0, 1.0, 0.0, 0, true, true, true, true, 1.0 },
                                 damped { 1.0, 0.4, 0.0, 1.0, 1.0, 0.4, 0.0, 0, true, false, false, false, 1.0 };
    calmWithEveryCabinet<C> ("BancoV", { set (C::fat, all), set (C::tweed, lower), set (C::markOne, all), set (C::markFour, all), set (C::extreme, all), set (C::twoC, all, true, { 1.0, 1.0, 1.0, 1.0, 1.0 }),
                                         set (C::crunch, half), set (C::markFour, damped) });
}

void bancoQuadruploCircuit (double)
{
    using C = BancoQuadruploCircuit;
    static constexpr std::array<double, 5> flat { 0.5, 0.5, 0.5, 0.5, 0.5 }, smile { 0.8, 0.6, 0.25, 0.6, 0.75 };
    static constexpr C::Channel usual { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, flat, false, false, false, false, false, QuadChannel::off };
    static constexpr C::Channel clean { 0.6, 0.6, 0.3, 0.5, 0.6, 0.5, 0.5, flat, true, false, true, false, false, QuadChannel::off },
                                lead { 0.67, 0.6, 0.3, 0.5, 0.5, 0.6, 0.4, smile, true, true, false, true, false, QuadChannel::inLead },
                                crunch { 0.9, 0.8, 0.5, 0.4, 0.6, 0.5, 0.5, smile, false, true, false, true, false, QuadChannel::inRhythm },
                                full { 1.0, 0.8, 0.5, 0.6, 1.0, 0.8, 0.8, flat, true, true, true, true, true, QuadChannel::inLead };
    C amp;
    amp.prepare (C::wantedRate, { { usual, usual }, C::rhythm1, 0.0, 0.4, 0.5, nullptr });
    restsAt ("BancoQuadruplo", amp.getRest(), { 456.0, 453.0, 433.0 }, 24.0);
    power<C> ("BancoQuadruplo", [] (Load r) { return C::Controls { { usual, usual }, C::rhythm1, 0.0, 0.4, 0.5, r }; }, 90.0, { 70.0, 135.0 }, 220.0);
    circuitAgainstSpice<C> ("banco_quadruplo", { { "rhythm1", { { clean, usual }, C::rhythm1, 0.0, 0.4, 0.5, nullptr }, -30.0 },
                                                 { "lead1", { { lead, usual }, C::lead1, 0.0, 0.4, 0.5, nullptr }, -20.0 },
                                                 { "rhythm2", { { usual, crunch }, C::rhythm2, 0.0, 0.4, 0.7, nullptr }, -19.0 },
                                                 { "lead2", { { usual, full }, C::lead2, 0.0, 0.8, 0.9, nullptr }, -18.0 } }, 1);
    calmWithEveryCabinet<C> ("BancoQuadruplo", { { { full, usual }, C::rhythm1, 0.0, 1.0, 1.0, nullptr }, { { usual, usual }, C::rhythm1, 0.0, 0.2, 0.0, nullptr },
                                                 { { usual, crunch }, C::rhythm2, 0.0, 0.6, 1.0, nullptr }, { { clean, usual }, C::rhythm1, 0.0, 1.0, 0.3, nullptr } });
}

void bancoEstreladoCircuit (double)
{
    using C = BancoEstreladoCircuit;
    static constexpr C::Channel usual { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0 };
    C amp;
    amp.prepare (C::wantedRate, { { C::Channel { 0.5, 0.6, 0.5, 0.4, 0.5, 0.5, 0.0 }, usual }, 0.5, false, false, 0, { false, false }, nullptr });
    restsAt ("BancoEstrelado", amp.getRest(), { 456.0, 454.8, 396.5, 319.4, 305.8 }, 26.4);
    power<C> ("BancoEstrelado", [] (Load r) { return C::Controls { { C::Channel { 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 0.0 }, usual }, 0.5, false, false, 0, { false, false }, r }; }, 100.0, { 85.0, 150.0 }, 220.0);
    power<C> ("BancoEstrelado at half power", [] (Load r) { return C::Controls { { C::Channel { 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 0.0 }, usual }, 0.5, false, false, 0, { true, false }, r }; }, 50.0, { 40.0, 80.0 }, 120.0);
    circuitAgainstSpice<C> ("banco_estrelado", { { "clean", { { C::Channel { 0.5, 0.6, 0.5, 0.4, 0.5, 0.5, 0.0 }, usual }, 0.5, false, false, 0, { false, false }, nullptr }, -33.0 },
                                          { "crunch", { { usual, C::Channel { 0.9, 0.7, 0.6, 0.3, 0.8, 0.6, 0.0 } }, 0.5, true, false, 2, { false, true }, nullptr }, -24.0 },
                                          { "lead", { { usual, C::Channel { 0.7, 0.7, 0.5, 0.3, 0.6, 0.4, 0.0 } }, 0.7, true, true, 1, { false, false }, nullptr }, -24.0 },
                                          { "full", { { usual, C::Channel { 1.0, 0.8, 0.8, 0.5, 1.0, 1.0, 0.0 } }, 1.0, true, true, 0, { false, false }, nullptr }, -21.0 } }, 1);
}

void feiticeiro002Circuit (double)
{
    using C = Feiticeiro002Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.6, 0.5, 0.4, 0.0, 0.0, 0.5, 4, 4, false, true, false, false, nullptr });
    restsAt ("Feiticeiro002", amp.getRest(), { 438.0, 435.0, 406.3, 341.6, 336.9, 388.9 }, 34.6);
    power<C> ("Feiticeiro002", [] (Load r) { return C::Controls { 0.4, 0.5, 0.5, 0.5, 0.0, 0.0, 1.0, 6, 6, false, false, false, false, r }; }, 100.0, { 85.0, 150.0 }, 220.0);
    circuitAgainstSpice<C> ("feiticeiro_002", { { "clean", { 0.5, 0.6, 0.5, 0.4, 0.0, 0.0, 0.5, 4, 4, false, true, false, false, nullptr }, -30.0 },
                                         { "mic", { 0.6, 0.5, 0.5, 0.6, 0.0, 0.0, 0.6, 2, 2, true, false, true, true, nullptr }, -32.0 },
                                         { "loud", { 0.7, 0.6, 0.6, 0.5, 0.0, 0.0, 0.7, 5, 5, true, false, false, false, nullptr }, -37.0 },
                                         { "full", { 1.0, 0.8, 0.7, 0.5, 0.0, 0.0, 1.0, 6, 6, true, true, false, true, nullptr }, -23.0 } }, 1);
}

void fritoBE100Circuit (double)
{
    using C = FritoBE100Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.6, 0.6, C::clean, C::bright100, C::normal, false, false, false, nullptr });
    restsAt ("FritoBE100", amp.getRest(), { 470.0, 469.0, 324.4, 272.8, 248.4 }, 31.9);
    power<C> ("FritoBE100", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 0.5, 0.5, C::clean, C::brightOff, C::normal, false, false, false, r }; }, 100.0, { 85.0, 150.0 }, 220.0);
    circuitAgainstSpice<C> ("frito_be_100", { { "clean", { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.6, 0.6, C::clean, C::bright100, C::normal, false, false, false, nullptr }, -41.0 },
                                        { "crunch", { 0.4, 0.4, 0.7, 0.6, 0.4, 0.5, 0.5, 0.5, 0.5, C::be, C::brightOff, C::full, false, true, false, nullptr }, -42.0 },
                                        { "lead", { 0.7, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, C::be, C::brightOff, C::dark, true, false, false, nullptr }, -32.0 },
                                        { "full", { 1.0, 0.6, 0.8, 0.7, 1.0, 0.8, 0.5, 0.5, 0.5, C::hbe, C::brightOff, C::normal, false, false, true, nullptr }, -30.0 } }, 1);
}

void bomSilvaCircuit (double)
{
    using C = BomSilvaCircuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.6, 0.4, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, false, true, false, false, nullptr });
    restsAt ("BomSilva", amp.getRest(), { 490.0, 488.3, 386.8, 317.2, 293.4 }, 33.9);
    power<C> ("BomSilva", [] (Load r) { return C::Controls { 0.4, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 0.5, false, false, false, false, r }; }, 80.0, { 75.0, 150.0 }, 220.0);
    circuitAgainstSpice<C> ("bom_silva", { { "clean", { 0.5, 0.6, 0.4, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, false, true, false, false, nullptr }, -38.0 },
                                        { "shift", { 0.5, 0.5, 0.5, 0.5, 0.5, 0.7, 0.5, 0.5, 0.4, 0.5, true, false, false, true, nullptr }, -30.0 },
                                        { "lead", { 0.5, 0.5, 0.5, 0.8, 0.6, 0.5, 0.5, 0.6, 0.5, 0.5, true, false, true, false, nullptr }, -29.0 },
                                        { "full", { 0.5, 0.5, 0.5, 1.0, 0.7, 0.8, 0.6, 1.0, 1.0, 0.8, true, false, false, false, nullptr }, -23.0 } }, 1);
}

void solBetaCircuit (double)
{
    using C = SolBetaCircuit;
    const auto a = [] (C::Channel channel, double master) { return C::Controls { { channel, C::Channel { 0.5, 0.5, 0.5, 0.5, 0.0, 0.5 } }, master, C::a }; };
    C amp;
    amp.prepare (C::wantedRate, a ({ 0.5, 0.5, 0.5, 0.5, 0.0, 0.5 }, 0.5));
    checkNear (amp.getRest()[0], 8.0, 0.2, "volts of the supply of the inverters, by the service manual");
    checkNear (amp.getRest()[1], 4.0, 0.1, "volts at the output of an inverter, by the service manual");

    // The manual gives the whole amp a gain of 120 dB with everything turned up.
    amp.prepare (C::wantedRate, a ({ 1.0, 1.0, 1.0, 1.0, 0.0, 1.0 }, 1.0));
    auto loudest = 0.0;
    for (int i = 0; i < 96000; ++i)
        if (const auto out = std::abs (amp.process (Pair (1.0e-6 * std::sin (juce::MathConstants<double>::twoPi * 2500.0 * i / C::wantedRate))).largest()); i > 48000)
            loudest = std::max (loudest, out);
    checkNear (toDb (loudest * 1.0e6), 120.0, 3.0, "gain of SolBeta with everything turned up, by the service manual");

    // The supply of the inverters rises when they are overdriven, because they draw less.
    for (int i = 0; i < 192000; ++i)
        amp.process (Pair (0.3 * std::sin (juce::MathConstants<double>::twoPi * 220.0 * i / C::wantedRate)));
    check (amp.getSupply() > 8.8 && amp.getSupply() < 13.0, "the supply of the inverters rises to " + juce::String (amp.getSupply(), 2) + " V");

    // It is measured into 4 ohms, and power() counts as if it were 16.
    power<C> ("SolBeta", [&] (Load) { return a ({ 0.0, 0.7, 0.7, 0.7, 0.0, 1.0 }, 1.0); }, 25.0, { 25.0, 50.0 }, 80.0);
    circuitAgainstSpice<C> ("sol_beta", { { "clean", a ({ 0.0, 0.6, 0.3, 0.7, 0.0, 0.7 }, 0.3), -43.0 },
                                        { "crunch", a ({ 0.4, 0.4, 0.6, 0.5, 0.0, 0.4 }, 0.2), -39.0 },
                                        { "lead", a ({ 0.8, 0.8, 0.1, 0.6, 0.0, 0.5 }, 0.3), -30.0 },
                                        { "full", a ({ 1.0, 1.0, 1.0, 1.0, 0.0, 1.0 }, 1.0), -18.0 } });
}

/** SPICE has only the first speaker. */
struct FirstSpeaker : OrlandoJC120Circuit
{
    circuit::Pair process (circuit::Pair in)
    {
        std::array<double, 2> volts;
        OrlandoJC120Circuit::process (in).store (volts.data());
        return circuit::Pair (volts[0]);
    }
};

void orlandoJC120Circuit (double)
{
    using C = FirstSpeaker;
    constexpr auto off = C::off;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, 0.0, 0.5, 0.5, true, false, false, false, off, false });
    checkNear (amp.getRest()[0], 13.2, 0.4, "volts at the source of Q2, by the service notes");
    checkNear (amp.getRest()[1], 6.27, 0.2, "volts at the collector of Q15, by the service notes");

    // It is measured into 8 ohms, and power() counts as if it were 16.
    power<C> ("OrlandoJC120", [] (Load) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, 0.0, 0.5, 0.5, true, false, false, false, off, false }; }, 30.0, { 27.0, 45.0 }, 75.0);
    circuitAgainstSpice<C> ("orlando_jc_120", { { "normal", { 0.4, 0.6, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, 0.0, 0.5, 0.5, false, true, false, false, off, false }, -42.0 },
                                       { "effect", { 0.5, 0.5, 0.5, 0.5, 0.4, 0.7, 0.7, 0.4, 0.0, 0.0, 0.5, 0.5, true, false, true, false, off, false }, -37.0 },
                                       { "distortion", { 0.5, 0.5, 0.5, 0.5, 0.3, 0.5, 0.5, 0.5, 0.7, 0.0, 0.5, 0.5, true, false, false, false, off, false }, -33.0 },
                                       { "full", { 1.0, 0.7, 0.8, 0.6, 0.5, 0.5, 0.5, 0.5, 0.0, 0.0, 0.5, 0.5, false, false, false, false, off, false }, -26.0 } }, 1);

    // The chorus, as long as something is heard. The service notes give a period of 1.2 s and the clock 2.5 to 12 us long, so 1.3 to 6.1 ms.
    amp.reset ({ 0.5, 0.5, 0.5, 0.5, 0.4, 0.5, 0.5, 0.5, 0.0, 0.0, 0.5, 0.5, true, false, false, false, C::chorus, false });
    const auto play = [&amp] (double seconds, double volts, auto&& each)
    {
        for (int i = 0; i < (int) (seconds * C::wantedRate); ++i)
        {
            amp.process (Pair (volts * std::sin (juce::MathConstants<double>::twoPi * 220.0 * i / C::wantedRate)));
            each (i / C::wantedRate, amp.getDelay());
        }
    };

    auto shortest = 1.0, longest = 0.0, last = 0.0;
    std::vector<double> rises;
    play (2.0, 0.05, [] (double, double) {});
    play (6.0, 0.05, [&] (double time, double late)
    {
        shortest = juce::jmin (shortest, late);
        longest = juce::jmax (longest, late);
        if (last > 0.0 && last < 0.003 && late >= 0.003)
            rises.push_back (time);
        last = late;
    });
    checkNear (1000.0 * shortest, 1.3, 0.2, "shortest delay of the chorus in ms");
    checkNear (1000.0 * longest, 6.1, 0.3, "longest delay of the chorus in ms");
    check (rises.size() > 2, "the chorus moves");
    checkNear (rises.size() < 2 ? 0.0 : (rises.back() - rises.front()) / (double) (rises.size() - 1), 1.2, 0.1, "seconds for one round of the chorus");

    play (2.0, 0.0, [] (double, double) {});
    shortest = 1.0;
    longest = 0.0;
    play (1.0, 0.0, [&] (double, double late) { shortest = juce::jmin (shortest, late); longest = juce::jmax (longest, late); });
    check (longest - shortest < 1.0e-4, "the chorus rests when nobody plays");
}

void marechal1959Circuit (double)
{
    using C = Marechal1959Circuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr });
    restsAt ("Marechal1959", amp.getRest(), { 480.0, 475.0, 320.0, 276.0, 250.0 }, 41.4);      // measured in a real one: 276 V at V2
    power<C> ("Marechal1959", [] (Load r) { return C::Controls { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, r }; }, 100.0, { 90.0, 150.0 }, 220.0);
    circuitAgainstSpice<C> ("marechal_1959", { { "clean",  { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr }, -46.0 },
                                      { "crunch", { 0.5, 0.0, 0.3, 0.7, 0.6, 0.4, I::high1, nullptr }, -31.0 },
                                      { "both",   { 0.6, 0.4, 0.4, 0.6, 0.6, 0.3, I::both, nullptr }, -29.0 },
                                      { "quiet",  { 0.6, 0.0, 0.2, 0.0, 1.0, 0.0, I::low1, nullptr }, -32.0 },
                                      { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -33.0 } }, 1);
    calmWithEveryCabinet<C> ("Marechal1959", { { 0.6, 0.0, 0.0, 0.0, 1.0, 0.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                               { 1.0, 0.0, 0.5, 0.5, 1.0, 0.0, I::high1, nullptr }, { 0.0, 1.0, 0.5, 0.5, 1.0, 0.0, I::high2, nullptr },
                                               { 0.3, 0.0, 0.5, 0.5, 0.0, 1.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr },
                                               { 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, I::both, nullptr }, { 1.0, 0.0, 0.5, 1.0, 1.0, 0.0, I::high1, nullptr } });
}

void marechal1987Circuit (double)
{
    using C = Marechal1987Circuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr });
    restsAt ("Marechal1987", amp.getRest(), { 440.0, 438.5, 307.6, 264.7, 248.2 }, 41.4);      // measured in a real one: 440 V. Marshall in 1981: 295, 260 and 250 V for the last three
    power<C> ("Marechal1987", [] (Load r) { return C::Controls { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, r }; }, 50.0, { 45.0, 90.0 }, 130.0);
    circuitAgainstSpice<C> ("marechal_1987", { { "clean",  { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr }, -52.0 },
                                      { "crunch", { 0.5, 0.0, 0.3, 0.7, 0.6, 0.4, I::high1, nullptr }, -39.0 },
                                      { "both",   { 0.6, 0.4, 0.4, 0.6, 0.6, 0.3, I::both, nullptr }, -36.0 },
                                      { "record", { 0.6, 0.0, 1.0, 1.0, 0.1, 0.0, I::high1, nullptr }, -30.0 },
                                      { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -39.0 } }, 1);
    calmWithEveryCabinet<C> ("Marechal1987", { { 0.6, 0.0, 0.0, 0.0, 1.0, 0.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                               { 1.0, 0.0, 0.5, 0.5, 1.0, 0.0, I::high1, nullptr }, { 0.6, 0.0, 1.0, 1.0, 0.1, 0.0, I::high1, nullptr },
                                               { 0.3, 0.0, 0.5, 0.5, 0.0, 1.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr },
                                               { 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, I::both, nullptr }, { 1.0, 0.0, 0.5, 1.0, 1.0, 0.0, I::high1, nullptr } });
}

void marechal1992Circuit (double)
{
    using C = Marechal1992Circuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr });
    restsAt ("Marechal1992", amp.getRest(), { 480.0, 477.2, 335.8, 289.7, 272.6 }, 41.4);
    power<C> ("Marechal1992", [] (Load r) { return C::Controls { 0.0, 0.4, 0.5, 0.5, 0.5, 0.5, I::high2, r }; }, 100.0, { 100.0, 170.0 }, 210.0);
    circuitAgainstSpice<C> ("marechal_1992", { { "clean",  { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr }, -50.0 },
                                      { "crunch", { 0.5, 0.0, 0.3, 0.7, 0.6, 0.4, I::high1, nullptr }, -47.0 },
                                      { "both",   { 0.6, 0.4, 0.4, 0.6, 0.6, 0.3, I::both, nullptr }, -41.0 },
                                      { "record", { 0.4, 0.55, 0.0, 1.0, 0.3, 0.45, I::both, nullptr }, -47.0 },
                                      { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -32.0 } }, 1);
    calmWithEveryCabinet<C> ("Marechal1992", { { 0.6, 0.0, 0.0, 0.0, 1.0, 0.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                               { 1.0, 0.0, 0.5, 0.5, 1.0, 0.0, I::high1, nullptr }, { 0.4, 0.55, 0.0, 1.0, 0.3, 0.45, I::both, nullptr },
                                               { 0.3, 0.0, 0.5, 0.5, 0.0, 1.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr },
                                               { 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, I::both, nullptr }, { 1.0, 0.0, 0.5, 1.0, 1.0, 0.0, I::high1, nullptr } });
}

void marechal45Circuit (double)
{
    using C = Marechal45Circuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr });
    restsAt ("Marechal45", amp.getRest(), { 446.8, 438.3, 373.0, 320.8, 320.8 }, 39.3);
    power<C> ("Marechal45", [] (Load r) { return C::Controls { 0.0, 0.4, 0.5, 0.5, 0.5, 0.5, I::high2, r }; }, 35.0, { 30.0, 50.0 }, 65.0);
    circuitAgainstSpice<C> ("marechal_45", { { "clean",  { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr }, -52.0 },
                                      { "crunch", { 0.5, 0.0, 0.3, 0.7, 0.6, 0.4, I::high1, nullptr }, -48.0 },
                                      { "both",   { 0.6, 0.4, 0.4, 0.6, 0.6, 0.3, I::both, nullptr }, -41.0 },
                                      { "record", { 0.6, 0.0, 0.3, 0.9, 0.7, 0.5, I::high1, nullptr }, -37.0 },
                                      { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -32.0 } }, 1);
    calmWithEveryCabinet<C> ("Marechal45", { { 0.6, 0.0, 0.0, 0.0, 1.0, 0.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                               { 1.0, 0.0, 0.5, 0.5, 1.0, 0.0, I::high1, nullptr }, { 0.6, 0.0, 0.3, 0.9, 0.7, 0.5, I::high1, nullptr },
                                               { 0.3, 0.0, 0.5, 0.5, 0.0, 1.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr },
                                               { 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, I::both, nullptr }, { 1.0, 0.0, 0.5, 1.0, 1.0, 0.0, I::high1, nullptr } });
}

void marechal100Circuit (double)
{
    using C = Marechal100Circuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr });
    restsAt ("Marechal100", amp.getRest(), { 560.0, 558.2, 474.7, 408.3, 408.3 }, 30.0);
    power<C> ("Marechal100", [] (Load r) { return C::Controls { 0.0, 0.4, 0.5, 0.5, 0.5, 0.5, I::high2, r }; }, 100.0, { 110.0, 175.0 }, 220.0);
    circuitAgainstSpice<C> ("marechal_100", { { "clean",  { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr }, -52.0 },
                                      { "crunch", { 0.5, 0.0, 0.3, 0.7, 0.6, 0.4, I::high1, nullptr }, -47.0 },
                                      { "both",   { 0.6, 0.4, 0.4, 0.6, 0.6, 0.3, I::both, nullptr }, -39.0 },
                                      { "record", { 0.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::high2, nullptr }, -32.0 },
                                      { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -31.0 } }, 1);
    calmWithEveryCabinet<C> ("Marechal100", { { 0.6, 0.0, 0.0, 0.0, 1.0, 0.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                               { 1.0, 0.0, 0.5, 0.5, 1.0, 0.0, I::high1, nullptr }, { 0.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::high2, nullptr },
                                               { 0.3, 0.0, 0.5, 0.5, 0.0, 1.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr },
                                               { 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, I::both, nullptr }, { 1.0, 0.0, 0.5, 1.0, 1.0, 0.0, I::high1, nullptr } });
}

void lenhaSupergrupoCircuit (double)
{
    using C = LenhaSupergrupoCircuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.0, 0.5, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr });
    restsAt ("LenhaSupergrupo", amp.getRest(), { 590.0, 583.0, 551.0, 407.0, 382.0 }, 29.8);     // measured in a real one: 590 V
    power<C> ("LenhaSupergrupo", [] (Load r) { return C::Controls { 0.0, 0.7, 0.5, 0.5, 0.5, 0.5, I::high2, r }; }, 100.0, { 90.0, 200.0 }, 270.0, 240);        // choke and capacitors swing for a while
    circuitAgainstSpice<C> ("lenha_supergrupo", { { "clean",  { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr }, -40.0 },
                                         { "crunch", { 0.5, 0.0, 0.3, 0.7, 0.6, 0.4, I::low1, nullptr }, -39.0 },
                                         { "both",   { 0.6, 0.4, 0.4, 0.6, 0.6, 0.3, I::both, nullptr }, -31.0 },
                                         { "record", { 0.0, 1.0, 0.0, 1.0, 1.0, 1.0, I::high2, nullptr }, -32.0 },
                                         { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -28.0 } }, 1);
    calmWithEveryCabinet<C> ("LenhaSupergrupo", { { 0.6, 0.0, 0.0, 0.0, 1.0, 0.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                                  { 1.0, 0.0, 0.5, 0.5, 1.0, 0.0, I::high1, nullptr }, { 0.0, 1.0, 0.0, 1.0, 1.0, 1.0, I::high2, nullptr },
                                                  { 0.3, 0.0, 0.5, 0.5, 0.0, 1.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr },
                                                  { 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, I::both, nullptr }, { 1.0, 0.0, 0.5, 1.0, 1.0, 0.0, I::high1, nullptr } });
}

void marechalTresCircuit (double)
{
    using C = MarechalTresCircuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, 0.5, true, false, nullptr });
    restsAt ("MarechalTres", amp.getRest(), { 480.0, 475.0, 337.0, 285.0, 262.0 }, 41.4);
    power<C> ("MarechalTres", [] (Load r) { return C::Controls { 0.0, 0.4, 0.0, 0.5, 0.5, 0.5, 0.5, 1.0, false, false, r }; }, 100.0, { 90.0, 150.0 }, 220.0);
    circuitAgainstSpice<C> ("marechal_tres", { { "clean",  { 0.0, 0.4, 0.0, 0.5, 0.5, 0.5, 0.5, 0.6, false, false, nullptr }, -43.0 },
                                               { "plain",  { 0.0, 0.7, 0.4, 0.4, 0.6, 0.6, 0.3, 1.0, false, true, nullptr }, -41.0 },
                                               { "crunch", { 0.3, 0.5, 0.0, 0.3, 0.7, 0.6, 0.4, 0.5, true, false, nullptr }, -46.0 },
                                               { "lead",   { 0.7, 0.7, 0.3, 0.4, 0.8, 0.6, 0.5, 0.3, true, true, nullptr }, -29.0 },
                                               { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, true, true, nullptr }, -23.0 },
                                               { "quiet",  { 0.5, 0.4, 0.0, 0.2, 0.0, 1.0, 0.0, 0.4, true, false, nullptr }, -33.0 } }, 1);
    calmWithEveryCabinet<C> ("MarechalTres", { { 0.6, 0.6, 0.0, 0.0, 0.0, 1.0, 0.0, 0.5, true, false, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, true, true, nullptr },
                                               { 1.0, 1.0, 0.0, 0.5, 0.5, 1.0, 0.0, 1.0, true, false, nullptr }, { 0.0, 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, 1.0, false, true, nullptr },
                                               { 0.5, 0.3, 0.0, 0.5, 0.5, 0.0, 1.0, 0.3, true, false, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, false, false, nullptr },
                                               { 1.0, 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, 1.0, true, true, nullptr }, { 0.8, 0.8, 0.0, 0.5, 1.0, 1.0, 0.3, 1.0, true, false, nullptr } });
}

void fendaBaixistaCircuit (double)
{
    using C = FendaBaixistaCircuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr });
    restsAt ("FendaBaixista", amp.getRest(), { 432.0, 430.0, 385.0, 325.0 }, 24.0);            // printed on the drawing
    power<C> ("FendaBaixista", [] (Load r) { return C::Controls { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, r }; }, 40.0, { 35.0, 55.0 }, 90.0);
    circuitAgainstSpice<C> ("fenda_baixista", { { "clean",  { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr }, -56.0 },
                                      { "crunch", { 0.6, 0.0, 0.6, 0.4, 0.7, 0.4, I::high1, nullptr }, -55.0 },
                                      { "both",   { 0.5, 0.6, 0.6, 0.3, 0.6, 0.3, I::both, nullptr }, -43.5 },
                                      { "quiet",  { 0.6, 0.0, 1.0, 0.2, 0.0, 0.0, I::low1, nullptr }, -43.0 },
                                      { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -24.5 } }, 1);
    calmWithEveryCabinet<C> ("FendaBaixista", { { 0.6, 0.0, 1.0, 0.2, 0.0, 0.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                                { 1.0, 0.0, 1.0, 0.0, 0.5, 0.0, I::high1, nullptr }, { 0.0, 1.0, 1.0, 0.5, 0.5, 0.0, I::high2, nullptr },
                                                { 0.3, 0.0, 0.0, 0.5, 0.5, 1.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr } });
}

void fendaTweedCircuit (double)
{
    using C = FendaTweedCircuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, I::high1, nullptr });
    restsAt ("FendaTweed", amp.getRest(), { 398.9, 343.6, 252.2 }, 43.9);
    checkNear (amp.getRest().cathodes, 21.95, 0.5, "volts at the cathodes of the power tubes");
    power<C> ("FendaTweed", [] (Load r) { return C::Controls { 0.0, 0.5, 0.5, I::high2, r }; }, 15.0, { 14.0, 24.0 }, 40.0);
    circuitAgainstSpice<C> ("fenda_tweed", { { "clean",  { 0.0, 0.3, 0.5, I::high2, nullptr }, -63.5 },
                                     { "crunch", { 0.6, 0.0, 0.6, I::high1, nullptr }, -53.5 },
                                     { "both",   { 0.5, 0.6, 0.3, I::both, nullptr }, -54.0 },
                                     { "quiet",  { 0.5, 0.0, 0.0, I::low1, nullptr }, -58.0 },
                                     { "full",   { 1.0, 1.0, 1.0, I::both, nullptr }, -44.0 } }, 1);
    calmWithEveryCabinet<C> ("FendaTweed", { { 0.6, 0.0, 1.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, I::both, nullptr }, { 1.0, 0.0, 1.0, I::high1, nullptr },
                                             { 0.0, 1.0, 0.5, I::high2, nullptr }, { 0.3, 0.0, 0.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, I::high1, nullptr } });
}

void fendaCampeaCircuit (double)
{
    using C = FendaCampeaCircuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, C::loud, nullptr });
    restsAt ("FendaCampea", amp.getRest(), { 338.5, 290.1, 253.0 }, 37.8);                     // Fender's layout has 340, 295 and 250 V
    checkNear (amp.getRest().cathodes, 17.8, 0.4, "volts at the cathode of the power tube");    // 18 V there
    power<C> ("FendaCampea", [] (Load r) { return C::Controls { 0.5, C::loud, r }; }, 5.0, { 3.5, 6.0 }, 10.0);
    circuitAgainstSpice<C> ("fenda_campea", { { "clean",  { 0.4, C::quiet, nullptr }, -68.0 },
                                              { "record", { 0.6, C::loud, nullptr }, -73.0 },
                                              { "quiet",  { 0.5, C::loud, nullptr }, -58.0 },
                                              { "full",   { 1.0, C::loud, nullptr }, -60.0 } }, 1);
    calmWithEveryCabinet<C> ("FendaCampea", { { 0.6, C::quiet, nullptr }, { 1.0, C::loud, nullptr }, { 0.3, C::loud, nullptr }, { 0.0, C::loud, nullptr } });
}

void fendaLuxoCircuit (double)
{
    using C = FendaLuxoCircuit;
    constexpr FenderChannel::Knobs all { 1.0, 1.0, 0.0, 1.0, false };
    const auto vibrato = [&] (double volume, double treble, double bass, int input = C::vibrato1, const FenderChannel::Knobs& normal = { 0.3, 0.5, 0.0, 0.5, false })
    {
        return C::Controls { { volume, treble, 0.0, bass, 0.0, true }, 0.5, 0.0, nullptr, normal, input };
    };

    C amp;
    amp.prepare (C::wantedRate, vibrato (0.5, 0.5, 0.5));
    restsAt ("FendaLuxo", amp.getRest(), { 432.8, 430.9, 340.4, 286.0 }, 35.6);
    power<C> ("FendaLuxo", [&] (Load r) { auto c = vibrato (0.5, 0.5, 0.5); c.speaker = r; return c; }, 22.0, { 22.0, 45.0 }, 60.0);
    circuitAgainstSpice<C> ("fenda_luxo", { { "clean",  vibrato (0.3, 0.6, 0.4), -42.5 },
                                    { "crunch", vibrato (0.6, 0.6, 0.3), -43.5 },
                                    { "normal", vibrato (0.0, 0.5, 0.5, C::normal1, { 0.55, 0.7, 0.0, 0.4, false }), -47.5 },
                                    { "quiet",  vibrato (0.5, 0.0, 0.0, C::vibrato2), -40.0 },
                                    { "full",   vibrato (1.0, 1.0, 1.0, C::vibrato1, all), -27.0 } }, 1);
}

void fendaPalcoCircuit (double)
{
    using C = FendaPalcoCircuit;
    constexpr FenderChannel::Knobs half { 0.5, 0.5, 0.5, 0.5, false }, all { 1.0, 1.0, 1.0, 1.0, true };
    const auto with = [] (const FenderChannel::Knobs& vibrato, int input, const FenderChannel::Knobs& normal = { 0.3, 0.5, 0.0, 0.5, false }) { return C::Controls { vibrato, normal, 0.5, 0.0, input, nullptr }; };

    C amp;
    amp.prepare (C::wantedRate, with (half, C::vibrato1));
    restsAt ("FendaPalco", amp.getRest(), { 450.0, 448.3, 438.5, 413.6 }, 21.9);
    power<C> ("FendaPalco", [&] (Load r) { auto c = with (half, C::vibrato1); c.speaker = r; return c; }, 85.0, { 85.0, 120.0 }, 150.0);
    circuitAgainstSpice<C> ("fenda_palco", { { "clean",  with ({ 0.4, 0.6, 0.5, 0.4, false }, C::vibrato1), -37.0 },
                                     { "loud",   with ({ 0.6, 0.5, 0.7, 0.3, false }, C::vibrato1), -33.0 },
                                     { "bright", with ({ 0.5, 1.0, 0.0, 0.0, true }, C::vibrato2), -34.0 },
                                     { "normal", with ({ 0.0, 0.5, 0.5, 0.5, false }, C::normal1, { 0.55, 0.7, 0.0, 0.4, true }), -40.5 },
                                     { "full",   with (all, C::vibrato1, all), -31.0 } }, 1);
    calmWithEveryCabinet<C> ("FendaPalco", { with (half, C::vibrato1), with (all, C::vibrato1, all), with (all, C::normal1, all), with ({ 0.0, 0.0, 0.0, 0.0, false }, C::vibrato2, { 0.0, 0.0, 0.0, 0.0, false }),
                                             with ({ 1.0, 1.0, 0.0, 0.0, true }, C::vibrato1), with ({ 1.0, 0.0, 1.0, 1.0, false }, C::vibrato1) });
}

void fendaGemeaCircuit (double)
{
    using C = FendaGemeaCircuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr });
    restsAt ("FendaGemea", amp.getRest(), { 397.0, 395.0, 355.0, 295.0, 295.0 }, 31.9);
    power<C> ("FendaGemea", [] (Load r) { return C::Controls { 0.0, 0.4, 0.5, 0.5, 0.5, 0.5, I::high2, r }; }, 69.0, { 65.0, 95.0 }, 130.0);
    circuitAgainstSpice<C> ("fenda_gemea", { { "clean",  { 0.0, 0.3, 0.5, 0.5, 0.5, 0.5, I::high2, nullptr }, -50.0 },
                                             { "crunch", { 0.5, 0.0, 0.3, 0.7, 0.6, 0.4, I::high1, nullptr }, -44.0 },
                                             { "both",   { 0.6, 0.4, 0.4, 0.6, 0.6, 0.3, I::both, nullptr }, -42.0 },
                                             { "record", { 0.8, 0.0, 0.4, 0.7, 0.6, 0.5, I::high1, nullptr }, -38.0 },
                                             { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -30.0 } }, 1);
    calmWithEveryCabinet<C> ("FendaGemea", { { 0.6, 0.0, 0.0, 0.0, 1.0, 0.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                             { 1.0, 0.0, 0.5, 0.5, 1.0, 0.0, I::high1, nullptr }, { 0.8, 0.0, 0.4, 0.7, 0.6, 0.5, I::high1, nullptr },
                                             { 0.3, 0.0, 0.5, 0.5, 0.0, 1.0, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr },
                                             { 1.0, 1.0, 0.5, 0.5, 1.0, 0.0, I::both, nullptr }, { 1.0, 0.0, 0.5, 1.0, 1.0, 0.0, I::high1, nullptr } });
}

void fendaBaixista100Circuit (double)
{
    using C = FendaBaixista100Circuit;
    constexpr C::Knobs half { 0.5, 0.5, 0.5, 0.5 }, all { 1.0, 1.0, 1.0, 1.0 }, none { 0.0, 0.0, 0.0, 0.0 }, idle { 0.3, 0.5, 0.5, 0.5 };

    C amp;
    amp.prepare (C::wantedRate, { half, half, false, false, 0.5, C::normal1, nullptr });
    restsAt ("FendaBaixista100", amp.getRest(), { 447.0, 445.7, 424.7, 377.7 }, 12.0);             // the drawing has 447, 430 and 375 V
    power<C> ("FendaBaixista100", [&] (Load r) { return C::Controls { idle, half, false, false, 1.0, C::bass1, r }; }, 100.0, { 80.0, 115.0 }, 150.0);
    circuitAgainstSpice<C> ("fenda_baixista100", { { "bass",   { idle, { 0.5, 0.5, 0.0, 0.5 }, false, false, 0.6, C::bass1, nullptr }, -52.0 },
                                     { "deep",   { idle, { 0.6, 0.7, 0.0, 0.3 }, false, true, 0.8, C::bass1, nullptr }, -51.5 },
                                     { "normal", { { 0.5, 0.6, 0.5, 0.4 }, idle, false, false, 0.6, C::normal1, nullptr }, -51.5 },
                                     { "bright", { { 0.4, 1.0, 0.0, 0.0 }, idle, true, false, 1.0, C::normal1, nullptr }, -40.0 },
                                     { "full",   { all, idle, true, false, 1.0, C::normal1, nullptr }, -34.0 } }, 1);
    calmWithEveryCabinet<C> ("FendaBaixista100", { { half, half, false, false, 0.5, C::normal1, nullptr }, { all, all, true, true, 1.0, C::normal1, nullptr }, { all, all, true, true, 1.0, C::bass1, nullptr },
                                                   { none, none, false, false, 0.0, C::normal2, nullptr }, { { 1.0, 1.0, 0.0, 0.0 }, none, true, false, 1.0, C::normal1, nullptr },
                                                   { none, { 1.0, 0.0, 0.0, 1.0 }, false, true, 1.0, C::bass1, nullptr } });
}

void prateado1484Circuit (double)
{
    using C = Prateado1484Circuit;
    static constexpr C::Channel half { 0.5, 0.5, 0.5 }, idle { 0.0, 0.5, 0.5 }, all { 1.0, 1.0, 1.0 }, none { 0.0, 0.0, 0.0 };
    C amp;
    amp.prepare (C::wantedRate, { half, half, 0.0, 0.5, 0.0, true, nullptr });
    restsAt ("Prateado1484", amp.getRest(), { 480.0, 339.9, 231.6, 159.4 }, 30.7);                 // the drawing has 480 and 340 V
    power<C> ("Prateado1484", [] (Load r) { return C::Controls { half, idle, 0.0, 0.5, 0.0, false, r }; }, 40.0, { 28.0, 45.0 }, 65.0);
    circuitAgainstSpice<C> ("prateado_1484", { { "one",    { { 0.4, 0.5, 0.5 }, idle, 0.0, 0.5, 0.0, false, nullptr }, -39.0 },
                                 { "two",    { idle, { 0.5, 0.4, 0.7 }, 0.0, 0.5, 0.0, true, nullptr }, -50.0 },
                                 { "crunch", { { 0.8, 0.3, 0.8 }, idle, 0.0, 0.5, 0.0, false, nullptr }, -45.5 },
                                 { "full",   { half, all, 0.0, 0.5, 0.0, true, nullptr }, -44.5 } }, 1);
    calmWithEveryCabinet<C> ("Prateado1484", { { half, half, 0.0, 0.5, 0.0, true, nullptr }, { all, all, 1.0, 1.0, 0.0, true, nullptr }, { all, all, 0.0, 0.5, 0.0, false, nullptr },
                                               { none, none, 0.0, 0.0, 0.0, false, nullptr }, { idle, { 1.0, 0.0, 1.0 }, 1.0, 0.5, 0.0, true, nullptr } });

    const auto cell = [&amp] (double strength)
    {
        amp.prepare (C::wantedRate, { idle, half, 0.0, 0.5, strength, true, nullptr });
        double lowest = 1.0e12, highest = 0.0;
        for (int i = 0; i < 2 * int (C::wantedRate); ++i)
        {
            amp.process (circuit::Pair (0.0));
            if (i > int (C::wantedRate))
                lowest = std::min (lowest, amp.getCellOhms()), highest = std::max (highest, amp.getCellOhms());
        }
        return std::pair (lowest, highest);
    };
    const auto [low, high] = cell (1.0);
    const auto [still, stillToo] = cell (0.0);
    check (high > 8.0 * low, "Prateado1484: the cell moves: " + juce::String (low / 1000.0, 0) + " to " + juce::String (high / 1000.0, 0) + "k");
    check (stillToo < 1.02 * still, "Prateado1484: the cell stands still without Strength: " + juce::String (still / 1000.0, 0) + " to " + juce::String (stillToo / 1000.0, 0) + "k");
}

void supremo6424Circuit (double)
{
    using C = Supremo6424Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, C::low2, nullptr });
    restsAt ("Supremo6424", amp.getRest(), { 352.7, 342.7, 289.8 }, 42.2);                 // the drawing has 352, 350 and 290 V
    checkNear (amp.getRest().cathodes, 22.7, 0.7, "Supremo6424: cathodes of the power tubes in V");         // 23 V on the drawing
    power<C> ("Supremo6424", [] (Load r) { return C::Controls { 1.0, 0.5, 0.0, 0.5, 0.5, 0.0, C::low1, r }; }, 16.0, { 13.0, 25.0 }, 30.0);
    circuitAgainstSpice<C> ("supremo_6424", { { "high",   { 0.6, 0.7, 0.0, 0.5, 0.5, 0.0, C::high1, nullptr }, -56.0 },
                                 { "low",    { 0.7, 0.4, 0.0, 0.5, 0.5, 0.0, C::low1, nullptr }, -64.0 },
                                 { "second", { 0.3, 0.5, 0.8, 0.8, 0.5, 0.0, C::low2, nullptr }, -64.0 },
                                 { "full",   { 1.0, 1.0, 1.0, 1.0, 0.5, 0.0, C::low1, nullptr }, -56.0 } }, 1);
    calmWithEveryCabinet<C> ("Supremo6424", { { 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, C::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, C::low2, nullptr },
                                              { 1.0, 0.0, 1.0, 0.0, 0.0, 0.0, C::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, C::high2, nullptr } });

    // SPICE with the parts of the drawing. The builder of one, with parts of his own, measured 2.83 to 8.53 waves per second.
    for (const auto& [speed, wanted] : { std::pair (0.0, 3.84), std::pair (1.0, 6.98) })
    {
        amp.prepare (C::wantedRate, { 0.0, 0.5, 0.0, 0.5, speed, 1.0, C::low2, nullptr });
        double lowest = 100.0, highest = 0.0, before = 0.0;
        int crossings = 0, firstCrossing = 0, lastCrossing = 0;
        const auto step = [&] { amp.process (circuit::Pair (0.0)); return amp.getTremoloVolts(); };
        for (int i = 0; i < int (C::wantedRate); ++i)
            before = step();
        for (int i = 0; i < int (C::wantedRate); ++i)
        {
            const auto volts = step();
            lowest = std::min (lowest, volts);
            highest = std::max (highest, volts);
        }
        for (int i = 0; i < 2 * int (C::wantedRate); ++i)
        {
            const auto volts = step(), middle = 0.5 * (lowest + highest);
            if (before < middle && volts >= middle)
            {
                lastCrossing = i;
                if (crossings++ == 0)
                    firstCrossing = i;
            }
            before = volts;
        }
        checkNear ((crossings - 1) * C::wantedRate / (lastCrossing - firstCrossing), wanted, 0.1 * wanted, "Supremo6424: waves per second of the tremolo");
        check (highest - lowest > 0.5, "Supremo6424: the tremolo moves the cathode: " + juce::String (lowest, 2) + " to " + juce::String (highest, 2) + " V");
    }
}

void sol200SCircuit (double)
{
    using C = Sol200SCircuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, false, false, nullptr });
    restsAt ("Sol200S", amp.getRest(), { 500.4, 479.7, 407.0, 306.3 }, 68.9);              // the drawing has 500, 480, 425 and 320 V, Dynaco's 70 mA
    const auto pentode = amp.getPentode();                                                  // the drawing has 75, 35 and 0.75 V
    checkNear (pentode[0], 72.0, 1.0, "Sol200S: anode of the pentode in V");
    checkNear (pentode[1], 33.8, 1.0, "Sol200S: screen of the pentode in V");
    checkNear (pentode[2], 0.76, 0.02, "Sol200S: cathode of the pentode in V");
    power<C> ("Sol200S", [] (Load r) { return C::Controls { 1.0, 0.5, 0.5, true, false, r }; }, 60.0, { 60.0, 80.0 }, 95.0);
    circuitAgainstSpice<C> ("sol_200s", { { "bass",   { 0.45, 0.5, 0.5, true, false, nullptr }, -40.0 },
                             { "bright", { 0.5, 0.3, 0.8, false, true, nullptr }, -33.5 },
                             { "loud",   { 0.75, 0.7, 0.5, true, false, nullptr }, -34.0 },
                             { "full",   { 1.0, 1.0, 1.0, true, true, nullptr }, -32.0 } }, 1);
    calmWithEveryCabinet<C> ("Sol200S", { { 0.5, 0.5, 0.5, false, false, nullptr }, { 1.0, 1.0, 1.0, true, true, nullptr },
                                          { 1.0, 0.0, 1.0, false, true, nullptr }, { 0.0, 0.0, 0.0, false, false, nullptr } });
}

void galego800Circuit (double)
{
    using C = Galego800Circuit;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, false, false, false, false, false });
    checkNear (amp.getRest()[0], 4.03, 0.1, "Galego800: volts across the field effect transistor");         // 6 V to ground on the drawing, 6.3 in SPICE
    checkNear (amp.getRest()[1], 82.7, 0.5, "Galego800: supply of the 300 W amplifier in V");
    checkNear (amp.getRest()[2], 59.6, 0.5, "Galego800: supply of the 100 W amplifier in V");

    // It is measured into 4 ohms, and power() counts as if it were 16.
    power<C> ("Galego800", [] (Load) { return C::Controls { 0.6, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.0, 1.0, false, false, false, false, false }; }, 75.0, { 65.0, 95.0 }, 180.0);
    circuitAgainstSpice<C> ("galego_800", { { "clean",   { 0.4, 0.6, 0.5, 0.5, 0.6, 0.3, 0.5, 0.0, 0.5, false, false, false, false, false }, -45.5 },
                                            { "contour", { 0.5, 0.5, 0.7, 0.3, 0.7, 0.4, 0.5, 0.0, 0.5, false, true, true, true, false }, -46.0 },
                                            { "biamp",   { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.6, 0.6, 0.5, false, false, false, false, true }, -36.0 },
                                            { "growl",   { 0.9, 0.5, 0.6, 0.6, 0.6, 1.0, 0.5, 0.0, 0.3, false, false, false, false, false }, -34.5 },
                                            { "full",    { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.5, 0.0, 1.0, true, false, false, false, false }, -20.0 } });
}

void rendeiro100Circuit (double)
{
    using C = Rendeiro100Circuit;
    constexpr auto half = 0.5, all = 1.0;
    C amp;
    amp.prepare (C::wantedRate, { half, half, half, half, half, half, half, half, 0.0, C::red, false, nullptr });
    checkNear (amp.getRest()[0], 12.76, 0.1, "Rendeiro100: volts across the first field effect transistor");    // 14 V on the drawing
    checkNear (amp.getRest()[1], 12.0, 0.1, "Rendeiro100: gate behind the tone controls in V");               // 14 V on the drawing, whose resistors give 12
    checkNear (amp.getRest()[2], 41.8, 0.1, "Rendeiro100: supply of the power amplifier in V");               // 40 V on the drawing

    // It is measured into 8 ohms, and power() counts as if it were 16.
    power<C> ("Rendeiro100", [] (Load r) { return C::Controls { 0.4, half, half, half, half, half, half, half, 0.0, C::green, false, r }; }, 40.0, { 40.0, 52.0 }, 72.0);
    circuitAgainstSpice<C> ("rendeiro_100", { { "green", { 0.6, 0.5, 0.5, 0.5, 0.6, 0.5, 0.5, 0.5, 0.0, C::green, false, nullptr }, -25.0 },
                                              { "red",   { 0.5, 0.5, 0.6, 0.2, 0.6, 0.4, 0.6, 0.6, 0.0, C::red, false, nullptr }, -25.5 },
                                              { "boost", { 0.5, 0.5, 0.8, 0.3, 0.6, 0.3, 0.6, 0.8, 0.0, C::red, true, nullptr }, -21.0 },
                                              { "full",  { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 0.0, C::both, false, nullptr }, -24.0 } });
    calmWithEveryCabinet<C> ("Rendeiro100", { { half, half, half, half, half, half, half, half, 0.0, C::red, false, nullptr }, { all, all, all, all, all, all, all, all, 0.0, C::both, false, nullptr },
                                              { all, all, all, all, 0.0, 0.0, 0.0, 0.0, 0.0, C::red, true, nullptr } });
}

void politomMiniCircuit (double)
{
    using C = PolitomMiniCircuit;
    constexpr auto half = 0.5, all = 1.0;
    C amp;
    amp.prepare (C::wantedRate, { half, half, half, half, half, half, 0.0, C::normal, false, true, nullptr });
    checkNear (amp.getSupply(), 33.97, 0.1, "PolitomMini: supply of the power amplifier in V");               // 33.5 V measured on a real one

    // It is measured into 8 ohms, and power() counts as if it were 16.
    power<C> ("PolitomMini", [] (Load r) { return C::Controls { half, half, half, half, half, half, 0.0, C::normal, false, true, r }; }, 30.0, { 30.0, 42.0 }, 56.0);
    circuitAgainstSpice<C> ("politom_mini", { { "clean", { 0.45, 0.6, 0.5, 0.4, 0.5, 0.5, 0.0, C::normal, false, true, nullptr }, -46.0 },
                                              { "brite", { 0.4, 0.4, 0.7, 0.7, 0.5, 0.5, 0.0, C::brite, false, true, nullptr }, -46.0 },
                                              { "dirty", { 0.5, 0.5, 0.6, 0.5, 0.6, 0.4, 0.0, C::normal, true, true, nullptr }, -42.0 },
                                              { "full",  { 1.0, 1.0, 1.0, 1.0, 0.5, 0.5, 0.0, C::dark, false, true, nullptr }, -29.0 } });
    calmWithEveryCabinet<C> ("PolitomMini", { { half, half, half, half, half, half, 0.0, C::normal, false, true, nullptr }, { all, all, all, all, all, all, 0.0, C::brite, false, true, nullptr },
                                              { all, all, all, all, all, all, 0.0, C::brite, true, true, nullptr } });
}

void fenda85Circuit (double)
{
    using C = Fenda85Circuit;
    constexpr auto half = 0.5, all = 1.0;
    const auto clean = [] (double volume, double treble, double middle, double bass, Load r = nullptr) { return C::Controls { volume, treble, middle, bass, 0.0, 0.5, 0.5, 0.5, 0.5, false, false, false, r }; };
    const auto lead = [] (double treble, double middle, double bass, double gain, double limiter, double presence, double volume, bool boost) { return C::Controls { 0.5, treble, middle, bass, 0.0, gain, limiter, presence, volume, true, boost, false, nullptr }; };

    C amp;
    amp.prepare (C::wantedRate, clean (half, half, half, half));
    checkNear (amp.getSupply(), 39.96, 0.1, "Fenda85: supply of the power amplifier in V");                    // the drawing has 40 V

    // It is measured into 8 ohms, and power() counts as if it were 16.
    power<C> ("Fenda85", [&] (Load r) { return clean (all, all, all, 0.0, r); }, 32.5, { 28.0, 42.0 }, 62.0);
    circuitAgainstSpice<C> ("fenda_85", { { "clean",   clean (0.5, 0.6, 0.4, 0.5), -48.0 },
                                          { "loud",    clean (1.0, 0.7, 0.7, 0.4), -41.0 },
                                          { "drive",   lead (0.5, 0.5, 0.5, 0.5, 0.0, 0.6, 0.3, false), -45.0 },
                                          { "limiter", lead (0.5, 0.5, 0.5, 0.8, 0.7, 0.5, 0.4, true), -38.0 },
                                          { "full",    lead (0.7, 0.8, 0.7, 1.0, 0.3, 0.5, 1.0, true), -31.0 } });
    calmWithEveryCabinet<C> ("Fenda85", { clean (half, half, half, half), clean (all, all, all, all), lead (all, all, all, all, 0.0, all, all, true), lead (all, 0.0, 0.0, all, all, all, all, false) });
}

void carvaoLegadoCircuit (double)
{
    using C = CarvaoLegadoCircuit;
    const auto lead = [] (double drive, double volume, double bass, double middle, double treble, double presence, double reverb = 0.0) { return C::Controls { drive, volume, bass, middle, treble, presence, 0.5, 0.5, 0.5, 0.5, false, reverb, true, nullptr }; };
    const auto clean = [] (double volume, double bass, double middle, double treble, bool presence, double reverb = 0.0) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, volume, bass, middle, treble, presence, reverb, false, nullptr }; };

    C amp;
    amp.prepare (C::wantedRate, lead (0.5, 0.5, 0.5, 0.5, 0.5, 0.5));
    restsAt ("CarvaoLegado", amp.getRest(), { 455.0, 447.1, 419.0, 386.8 }, 19.4);                 // the drawing has 455, 445, 415 and 385 V
    power<C> ("CarvaoLegado", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0.5, 1.0, 1.0, 0.5, 0.5, 0.5, false, 0.0, false, r }; }, 100.0, { 105.0, 140.0 }, 190.0);
    circuitAgainstSpice<C> ("carvao_legado", { { "clean",  clean (0.3, 0.5, 0.5, 0.5, false), -38.0 },
                                 { "loud",   clean (0.9, 0.3, 0.8, 0.6, true), -36.5 },
                                 { "crunch", lead (0.35, 0.1, 0.4, 0.6, 0.6, 0.5), -38.5 },
                                 { "lead",   lead (0.7, 0.3, 0.5, 0.5, 0.5, 0.8), -28.0 },
                                 { "full",   lead (1.0, 1.0, 1.0, 1.0, 1.0, 1.0), -27.0 } }, 1);
    calmWithEveryCabinet<C> ("CarvaoLegado", { lead (0.5, 0.5, 0.5, 0.5, 0.5, 0.5), lead (1.0, 1.0, 1.0, 1.0, 1.0, 1.0), clean (1.0, 1.0, 1.0, 1.0, true),
                                               lead (0.0, 0.0, 0.0, 0.0, 0.0, 0.0), lead (1.0, 0.3, 0.0, 0.0, 1.0, 1.0), clean (1.0, 1.0, 0.0, 1.0, true) });
}

void bancoDuploCircuit (double)
{
    using C = BancoDuploCircuit;
    static constexpr C::Channel half { 0.5, 0.5, 0.5, 0.5, 0.5, 0.5 };
    const auto orange = [] (const C::Channel& knobs, bool clean) { return C::Controls { knobs, half, false, clean, C::normal, false, nullptr }; };
    const auto red = [] (const C::Channel& knobs, C::Style style, bool silicon) { return C::Controls { half, knobs, true, false, style, silicon, nullptr }; };
    C amp;
    amp.prepare (C::wantedRate, red (half, C::normal, true));
    restsAt ("BancoDuplo with diodes", amp.getRest(), { 460.0, 454.0, 422.0, 406.0, 402.0 }, 26.0);         // those of the drawing
    amp.prepare (C::wantedRate, red (half, C::normal, false));
    restsAt ("BancoDuplo with rectifier tubes", amp.getRest(), { 432.0, 426.0, 396.0, 377.0, 377.0 }, 18.0);
    const auto playing = [&] (bool silicon) { return [&orange, silicon] (Load r) { auto c = orange ({ 0.5, 0.5, 0.5, 0.5, 0.5, 1.0 }, true); c.silicon = silicon; c.speaker = r; return c; }; };
    power<C> ("BancoDuplo with diodes", playing (true), 100.0, { 90.0, 125.0 }, 150.0);
    power<C> ("BancoDuplo with rectifier tubes", playing (false), 100.0, { 65.0, 100.0 }, 120.0);
    circuitAgainstSpice<C> ("banco_duplo", { { "clean",   orange ({ 0.6, 0.5, 0.5, 0.5, 0.5, 0.4 }, true), -42.0 },
                                     { "vintage", orange ({ 0.7, 0.6, 0.7, 0.4, 0.8, 0.6 }, false), -30.0 },
                                     { "modern",  red ({ 0.6, 0.5, 0.3, 0.5, 0.5, 0.4 }, C::normal, true), -37.0 },
                                     { "full",    red ({ 1.0, 0.7, 0.8, 0.6, 0.9, 1.0 }, C::redToVintage, false), -25.0 } }, 1);
}

void altivo103Circuit (double)
{
    using C = Altivo103Circuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.0, 0.5, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr });
    restsAt ("Altivo103", amp.getRest(), { 460.0, 456.0, 449.0, 354.0, 325.0 }, 44.6);          // the drawing has 460 V, and the others follow from its resistors
    power<C> ("Altivo103", [] (Load r) { return C::Controls { 0.7, 0.0, 0.5, 0.5, 0.5, 0.5, 0.8, I::high1, r }; }, 100.0, { 90.0, 140.0 }, 200.0);
    circuitAgainstSpice<C> ("altivo_103", { { "clean",  { 0.4, 0.0, 0.5, 0.5, 0.5, 0.5, 0.5, I::high1, nullptr }, -44.5 },
                                      { "bright", { 0.0, 0.7, 0.3, 0.7, 0.5, 0.8, 0.6, I::low2, nullptr }, -39.5 },
                                      { "both",   { 0.6, 0.6, 0.5, 0.5, 0.7, 0.3, 0.7, I::both, nullptr }, -43.0 },
                                      { "full",   { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr }, -23.0 } }, 1);
    calmWithEveryCabinet<C> ("Altivo103", { { 0.6, 0.0, 0.0, 1.0, 0.0, 0.0, 1.0, I::low1, nullptr }, { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, I::both, nullptr },
                                            { 1.0, 0.0, 0.5, 1.0, 0.5, 0.0, 1.0, I::high1, nullptr }, { 0.0, 1.0, 0.5, 1.0, 0.5, 1.0, 1.0, I::high2, nullptr },
                                            { 0.3, 0.0, 0.5, 0.0, 0.5, 1.0, 0.5, I::high1, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, I::high1, nullptr } });
}

void laranja120Circuit (double)
{
    using C = Laranja120Circuit;
    using I = C::Input;
    C amp;
    amp.prepare (C::wantedRate, { 0.5, 0.5, 0.5, 0.5, 0, I::high, nullptr });
    restsAt ("Laranja120", amp.getRest(), { 480.0, 470.0, 370.0, 330.0 }, 60.8);                // all on the drawing
    power<C> ("Laranja120", [] (Load r) { return C::Controls { 0.5, 0.5, 0.5, 0.5, 0, I::low, r }; }, 120.0, { 110.0, 160.0 }, 200.0);
    circuitAgainstSpice<C> ("laranja_120", { { "clean",  { 0.5, 0.5, 0.5, 0.4, 0, I::low, nullptr }, -42.0 },
                                             { "thin",   { 0.3, 0.8, 1.0, 0.6, 4, I::low, nullptr }, -38.0 },
                                             { "crunch", { 0.6, 0.6, 0.3, 0.6, 2, I::high, nullptr }, -44.0 },
                                             { "full",   { 1.0, 1.0, 1.0, 1.0, 0, I::high, nullptr }, -31.5 } }, 1);
    calmWithEveryCabinet<C> ("Laranja120", { { 0.0, 1.0, 1.0, 0.5, 0, I::low, nullptr }, { 1.0, 1.0, 1.0, 1.0, 0, I::high, nullptr }, { 0.5, 1.0, 0.0, 1.0, 5, I::high, nullptr },
                                             { 0.5, 0.0, 1.0, 1.0, 2, I::high, nullptr }, { 0.5, 0.5, 0.5, 0.3, 1, I::high, nullptr }, { 0.0, 0.0, 0.0, 0.0, 0, I::high, nullptr } });
}

void amparoB15Circuit (double)
{
    using C = AmparoB15Circuit;
    using I = C::Input;
    using Two = std::array<C::Channel, 2>;
    constexpr C::Channel off { 0.0, 0.5, 0.5 }, half { 0.5, 0.5, 0.5 }, all { 1.0, 1.0, 1.0 };
    C amp;
    amp.prepare (C::wantedRate, { Two { half, half }, I::bass, nullptr });
    restsAt ("AmparoB15", amp.getRest(), { 440.0, 425.0, 358.0, 369.0 }, 65.5);                 // the first is on the drawing
    checkNear (amp.getRest().cathodes, 32.8, 0.5, "volts at the cathodes of the power tubes");
    power<C> ("AmparoB15", [&] (Load r) { return C::Controls { Two { half, half }, I::bass, r }; }, 25.0, { 25.0, 45.0 }, 60.0);
    circuitAgainstSpice<C> ("amparo_b15", { { "clean",      { Two { C::Channel { 0.3, 0.5, 0.5 }, off }, I::bass, nullptr }, -51.5 },
                                            { "guitar",     { Two { C::Channel { 0.6, 0.8, 0.3 }, C::Channel { 0.0, 0.0, 1.0 } }, I::guitar, nullptr }, -49.5 },
                                            { "instrument", { Two { C::Channel { 0.5, 1.0, 0.0 }, C::Channel { 0.7, 0.3, 0.8 } }, I::instrument, nullptr }, -54.0 },
                                            { "full",       { Two { all, all }, I::bass, nullptr }, -27.5 } }, 1);
    calmWithEveryCabinet<C> ("AmparoB15", { { Two { C::Channel { 1.0, 1.0, 0.0 }, off }, I::bass, nullptr }, { Two { all, all }, I::bass, nullptr }, { Two { C::Channel { 1.0, 0.0, 1.0 }, all }, I::guitar, nullptr },
                                            { Two { off, C::Channel { 1.0, 1.0, 0.5 } }, I::instrument, nullptr }, { Two { C::Channel { 0.3, 0.5, 0.5 }, off }, I::bass, nullptr }, { Two { C::Channel { 0.0, 0.0, 0.0 }, off }, I::bass, nullptr } });
}

void amparoSVTCircuit (double)
{
    using C = AmparoSVTCircuit;
    using I = C::Input;
    constexpr C::Channel off { 0.0, 0.5, 0.5, false, 0 }, all { 1.0, 1.0, 1.0, true, 0 };
    C amp;
    amp.prepare (C::wantedRate, { off, off, 0.5, 1, I::normal1, nullptr });
    restsAt ("AmparoSVT", amp.getRest(), { 660.0, 452.0, 350.0, 298.0, 350.0, 342.0 }, 23.8);
    power<C> ("AmparoSVT", [&] (Load r) { return C::Controls { { 0.3, 0.5, 0.5, false, 0 }, off, 0.5, 1, I::normal1, r }; }, 300.0, { 300.0, 380.0 }, 530.0);
    circuitAgainstSpice<C> ("amparo_svt", { { "clean",    { { 0.12, 0.5, 0.5, false, 0 }, off, 0.5, 1, I::normal1, nullptr }, -43.0 },
                                            { "switches", { { 0.3, 0.3, 0.8, true, 1 }, off, 1.0, 1, I::bright1, nullptr }, -43.0 },
                                            { "two",      { off, { 0.35, 0.7, 0.6, true, 1 }, 0.5, 1, I::normal2, nullptr }, -38.5 },
                                            { "both",     { { 0.15, 0.5, 0.5, false, -1 }, { 0.2, 1.0, 0.5, false, 0 }, 0.2, 0, I::both, nullptr }, -42.0 },
                                            { "full",     { { 1.0, 1.0, 1.0, false, 0 }, { 1.0, 0.0, 1.0, false, 1 }, 0.7, 2, I::normal1, nullptr }, -39.0 } }, 1);
    calmWithEveryCabinet<C> ("AmparoSVT", { { all, off, 1.0, 2, I::normal1, nullptr }, { off, { 1.0, 1.0, 1.0, true, 1 }, 0.5, 1, I::normal2, nullptr }, { all, all, 0.0, 0, I::both, nullptr },
                                            { { 0.2, 0.5, 0.5, false, 0 }, off, 0.5, 1, I::normal1, nullptr }, { { 1.0, 0.0, 1.0, false, 1 }, off, 1.0, 0, I::bright1, nullptr }, { off, off, 0.5, 1, I::normal1, nullptr } });
}

/** Only the amplifier of the rotating speaker, with the preamp of ours in front, so that a guitar can drive it. */
struct WithPreamp : LesmaPower
{
    circuit::Pair process (circuit::Pair in)            { return LesmaPower::process (in * circuit::Pair (Lesma147Circuit::preampGain)); }
};

/** The amplifier alone against SPICE, and what turns alone against what was measured on real ones. */
void lesma147Circuit (double)
{
    using C = LesmaPower;
    constexpr auto rate = C::wantedRate;
    C amp;
    amp.prepare (rate, { 0.5 });
    const auto rest = amp.getRest();
    for (const auto& [what, volts, drawn, tolerance] : { std::tuple ("anodes", rest.anodes, 420.0, 0.02), { "screens", rest.screens, 310.0, 0.03 }, { "driver", rest.early, 260.0, 0.04 },
                                                         { "cathode of the driver", rest.cathode, 4.5, 0.06 }, { "anode of the driver", rest.plate, 115.0, 0.12 }, { "cathodes", rest.cathodes, 25.0, 0.03 } })
        checkNear (volts, drawn, tolerance * drawn, "Lesma147, volts at rest: " + juce::String (what));

    // Its own speaker is what it plays into.
    power<WithPreamp> ("Lesma147", [] (Load) { return C::Controls { 1.0 }; }, 40.0, { 35.0, 75.0 }, 110.0);
    circuitAgainstSpice<C> ("lesma_147", { { "quiet", { 0.5 }, -44.0 }, { "clean", { 0.7 }, -43.0 }, { "loud", { 1.0 }, -40.0 }, { "over", { 1.0 }, -43.0 }, { "high", { 0.8 }, -29.0 } }, 1);

    // Not through the plugin, because what turns puts more between the harmonics than aliasing does.
    for (const auto& [bin, limit] : { std::pair (227, -60.0), { 451, -50.0 } })
    {
        amp.setControls ({ 1.0 });
        amp.reset ({ 1.0 });
        const auto levels = harmonicsOf (amp, bin, 6.0, 3);
        const auto db = levels.back() - levels.front();
        std::cout << "Lesma147: aliasing of " << juce::String (bin * rate / 32768.0, 0) << " Hz " << juce::String (db, 1) << " dB" << std::endl;
        check (db < limit, "aliasing of the amplifier of Lesma147: " + juce::String (db, 1) + " dB");
    }

    // How fast it turns, by the maker's manual: per minute, slow and fast, and how long it takes.
    LesmaCabinet cabinet;
    const auto turn = [&] (double seconds) { for (int i = 0; i < (int) (seconds * rate); ++i) cabinet.process (Pair (0.0)); };
    cabinet.prepare (rate, { false, true });
    checkNear (60.0 * cabinet.getSpeeds()[0], 44.0, 1.0, "the horn at Slow, turns per minute");
    checkNear (60.0 * cabinet.getSpeeds()[1], 42.0, 1.0, "the drum at Slow, turns per minute");
    cabinet.setControls ({ true, true });
    turn (1.8);
    checkNear (60.0 * cabinet.getSpeeds()[0], 0.95 * 402.0, 12.0, "the horn after 1.8 s of Fast");
    check (60.0 * cabinet.getSpeeds()[1] < 250.0, "the heavy drum is not there yet");
    turn (18.0);
    checkNear (60.0 * cabinet.getSpeeds()[1], 372.0, 2.0, "the drum at Fast, turns per minute");

    // What bends the pitch: sound of a horn that points away arrives 1.05 ms later, as measured.
    auto nearest = 1.0, farthest = 0.0;
    for (int i = 0; i < (int) (0.2 * rate); ++i)
    {
        cabinet.process (Pair (0.0));
        nearest = juce::jmin (nearest, cabinet.getDelay());
        farthest = juce::jmax (farthest, cabinet.getDelay());
    }
    checkNear (1000.0 * (farthest - nearest), 1.05, 0.05, "Lesma147, by how many ms the way from the horn changes");

    // How much louder and softer a tone gets while everything turns. In dB.
    auto sidesAgree = true;
    const auto swing = [&] (double hz)
    {
        LesmaCabinet c;
        c.prepare (rate, { true, true });
        std::vector<double> loudness;
        auto sum = 0.0;
        const auto window = (int) (juce::jmax (1.0, std::round (hz / 100.0)) * rate / hz);
        std::array<double, 2> v;

        for (int i = 0; i < (int) (3.0 * rate); ++i)
        {
            c.process (Pair (std::sin (juce::MathConstants<double>::twoPi * hz * i / rate))).store (v.data());
            sidesAgree = sidesAgree && juce::exactlyEqual (v[0], v[1]);
            sum += v[0] * v[0];
            if ((i + 1) % window == 0)
                loudness.push_back (toDb (std::sqrt (2.0 * std::exchange (sum, 0.0) / window)));
        }

        const auto [least, most] = std::minmax_element (loudness.begin() + (int) loudness.size() / 6, loudness.end());
        return *most - *least;
    };

    const auto low = swing (60.0), drum = swing (400.0), horn = swing (2000.0);
    std::cout << "Lesma147 swells by " << juce::String (low, 1) << " dB at 60 Hz, " << juce::String (drum, 1) << " dB at 400 Hz and " << juce::String (horn, 1) << " dB at 2 kHz" << std::endl;
    check (sidesAgree, "one microphone gives the same on both sides");
    check (low < 2.5, "the lowest tones hardly swell");
    check (drum > 3.0 && drum < 12.0, "the drum swells");
    check (horn > 9.0, "the horn swells more");
}

/** An amp with two speakers uses both sides only while it has them to itself. */
void twoSpeakers (double)
{
    constexpr auto rate = 48000.0;
    constexpr int length = 48000;
    const auto play = [&] (barulheira::AmpRig::Choices amps, const Settings& settings, int channels, double hz = 330.0)
    {
        auto audio = sine (rate, channels, 1.0, hz, -26.0);
        Rig rig ({}, rate, channels, 128, settings);
        rig.plugin.setBoard ({ barulheira::AmpRig::id }, amps);
        rig.plugin.prepareToPlay (rate, 128);
        rig.run (audio);
        return audio;
    };
    const auto width = [&] (const Buffer& audio)
    {
        Buffer difference (1, length);
        difference.copyFrom (0, 0, audio, 0, 0, length);
        difference.addFrom (0, 0, audio, 1, 0, length, -1.0f);
        return toDb (difference.getRMSLevel (0, length / 2, length / 2) / audio.getRMSLevel (0, length / 2, length / 2));
    };

    const juce::String cab ("oxford_2x12");
    const auto one = Rig::ampAt ("amp1_orlando_jc_120", cab);
    const barulheira::AmpRig::Choices two { one[0], Rig::ampAt ("amp2_fenda_dupla", cab)[1] };
    const Settings chorus { { "amp1_orlando_jc_120_effect", 2.0f }, { "mono", 0.0f } }, none { { "amp1_orlando_jc_120_effect", 1.0f }, { "mono", 0.0f } };

    check (width (play (one, chorus, 2)) > -6.0, "the chorus of OrlandoJC120 is wide");

    // The wavering side has a chip of its own that can be too loud. It should bend then, not fall silent.
    for (const auto db : { -20.0, -6.0, 0.0 })
        for (const auto hz : { 110.0, 1000.0 })
        {
            auto audio = sine (rate, 2, 1.0, hz, db);
            Rig rig ({}, rate, 2, 128, chorus);
            rig.plugin.setBoard ({ barulheira::AmpRig::id }, one);
            rig.plugin.prepareToPlay (rate, 128);
            rig.run (audio);
            const auto left = toDb (audio.getRMSLevel (0, length / 2, length / 2)), right = toDb (audio.getRMSLevel (1, length / 2, length / 2));
            checkNear (right, left, 4.0, "both speakers of OrlandoJC120 are about as loud at " + juce::String (hz) + " Hz, " + juce::String (db) + " dB");
        }
    check (width (play (one, with (chorus, { { "mono", 1.0f } }), 2)) > -6.0, "also from a guitar that is mono");
    const auto plain = width (play (one, none, 2));
    check (plain < -25.0, "without it both speakers play almost the same: " + juce::String (plain, 1) + " dB");

    // A rotating speaker with two microphones is wide, most of all where its horn plays. With one it is not at all.
    const Settings microphones { { "amp1_lesma_147_stereo", 1.0f }, { "mono", 0.0f } };
    const auto rotating = Rig::ampAt ("amp1_lesma_147", {});
    const auto alone = width (play (rotating, microphones, 2, 2000.0)), beside147 = width (play ({ rotating[0], two[1] }, microphones, 2, 2000.0));
    std::cout << "Lesma147, width: " << juce::String (alone, 1) << " dB, beside another amp " << juce::String (beside147, 1) << " dB" << std::endl;
    check (alone > -12.0, "two microphones make Lesma147 wide");
    check (width (play (rotating, with (microphones, { { "amp1_lesma_147_stereo", 0.0f } }), 2)) < -100.0, "one does not");
    check (beside147 > -20.0, "also beside another amp");

    // Side by side with another amp its own two speakers are heard together, like on a mono track.
    const auto beside = play (two, with (chorus, { { "amp1_pan", -100.0f }, { "amp2_pan", 100.0f } }), 2), single = play (one, chorus, 1);
    check (std::abs (toDb (beside.getRMSLevel (0, length / 2, length / 2) / single.getRMSLevel (0, length / 2, length / 2))) < 0.1, "beside another amp it mixes its speakers");
    check (width (play (two, with (chorus, { { "mono", 1.0f } }), 2)) < -100.0, "in a row with another amp both sides are the same");
}

//==============================================================================
/** The springs against what is published about them. */
void springs (double)
{
    for (const auto& [name, type, shortest, longest] : { std::tuple ("Springs", SpringTank::large, 2.3, 4.0), { "Medium springs", SpringTank::medium, 1.75, 3.0 } })
    for (const auto rate : { 44100.0, 48000.0 })
    {
        SpringTank tank (type);
        tank.prepare (rate);
        std::vector<double> answer ((size_t) (6.0 * rate));
        for (size_t i = 0; i < answer.size(); ++i)
        {
            std::array<double, 2> v;
            tank.process (Pair (i == 0 ? 1.0 : 0.0)).store (v.data());
            answer[i] = v[0];
        }

        // 90 mA in give 12 to 16 mV out, over the range that the springs carry.
        constexpr int tones = 200;
        auto level = 0.0;
        for (int t = 0; t < tones; ++t)
        {
            const auto turn = std::polar (1.0, -juce::MathConstants<double>::twoPi * 150.0 * std::pow (30.0, (t + 0.5) / tones) / rate);
            std::complex<double> sum, phase (1.0);
            for (const auto a : answer)
            {
                sum += a * phase;
                phase *= turn;
            }
            level += 90.0 * std::abs (sum) / tones;
        }

        auto left = 0.0;
        for (const auto a : answer)
            left += a * a;
        const auto all = left;
        size_t fast = 0, slow = 0;
        for (size_t i = 0; i < answer.size(); ++i)
        {
            left -= answer[i] * answer[i];
            if (left > 0.316 * all)         fast = i;       // -5 dB
            if (left > 3.16e-4 * all)       slow = i;       // -35 dB
        }
        const auto decay = 2.0 * (double) (slow - fast) / rate;

        std::cout << name << ": " << juce::String (level, 1) << " mV from 90 mA, gone after " << juce::String (decay, 2) << " s" << at (rate) << std::endl;
        check (level > 11.0 && level < 17.0, "the springs give " + juce::String (level, 1) + " mV" + at (rate));
        // The maker says 2.75 to 4 s for "long" and 1.75 to 3 s for "medium". All pitches at once are a little shorter.
        check (decay > shortest && decay < longest, juce::String (name) + ", decay: " + juce::String (decay, 2) + " s" + at (rate));
    }
}

/** How often per second the sound swells. */
double swells (const juce::String& id, double speed, bool springs)
{
    constexpr auto rate = 48000.0;
    constexpr int block = 480;
    auto audio = sine (rate, 1, 6.0, 330.0, -40.0);
    Settings knobs { { "volume", 30.0f }, { "intensity", 100.0f }, { "speed", (float) speed } };
    if (springs)
        knobs[id.endsWith ("rei") ? "mix" : "reverb"] = 0.0f;
    Rig (id, rate, 1, 128, knobs).run (audio);

    std::vector<double> loudness;
    for (int i = (int) (2.0 * rate); i + block <= audio.getNumSamples(); i += block)
        loudness.push_back (audio.getRMSLevel (0, i, block));

    const auto [least, most] = std::minmax_element (loudness.begin(), loudness.end());
    const auto middle = 0.5 * (*least + *most), edge = 0.1 * (*most - *least);
    check (*least < 0.6 * *most, id + " swells: from " + juce::String (toDb (*least), 1) + " to " + juce::String (toDb (*most), 1) + " dB");

    auto up = loudness[0] > middle;
    std::vector<size_t> rises;
    for (size_t i = 0; i < loudness.size(); ++i)
    {
        if (up && loudness[i] < middle - edge)
            up = false;
        else if (! up && loudness[i] > middle + edge)
        {
            up = true;
            rises.push_back (i);
        }
    }

    return rises.size() < 2 ? 0.0 : (double) (rises.size() - 1) * rate / block / (double) (rises.back() - rises.front());
}

void tremolos (double)
{
    // Speeds as the same oscillators have them in SPICE.
    for (const auto& [id, slow, fast] : std::vector<std::tuple<juce::String, double, double>> { { "amp1_fenda_dupla", 3.7, 11.1 }, { "amp1_fenda_vibrante", 3.7, 11.1 }, { "amp1_fenda_luxo", 3.7, 11.1 }, { "amp1_fenda_palco", 3.7, 11.1 }, { "amp1_fenda_principe", 3.5, 9.3 }, { "amp1_fenda_rei", 3.2, 7.9 } })
    {
        const auto springs = id != "amp1_fenda_palco";
        const auto slowest = swells (id, 0.0, springs), fastest = swells (id, 100.0, springs);
        std::cout << id << ": tremolo from " << juce::String (slowest, 1) << " to " << juce::String (fastest, 1) << " Hz" << std::endl;
        checkNear (slowest, slow, 0.15 * slow, id + ", slowest tremolo in Hz");
        checkNear (fastest, fast, 0.15 * fast, id + ", fastest tremolo in Hz");
    }
}

//==============================================================================
struct AmpTest
{
    juce::String name;
    void (*circuit) (double);
    Subject subject;
    Settings driven;                                        // for aliasing: overdriven, as in use
    struct Switch
    {
        juce::String id;
        float value;                                        // what it is changed to
        Settings around {};                                 // where that matters
        double limitDb = -60.0;                             // of the click
        double hertz = 220.0;                               // of a tone that hears it
    };
    std::vector<Switch> switches;
};

const std::vector<AmpTest>& ampsToTest()
{
    static const std::vector<AmpTest> tests {
        { "Marechal2203", marechal2203Circuit,
          { "amp1_marechal_800_2203", { { "gain", 50.0f } }, { { "gain", 100.0f }, { "master", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f } },
            { { 440.0, -60.0 }, { 1318.5, -36.0 }, { 2637.0, -32.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "gain", 85.0f }, { "master", 40.0f } }, { { "low", 1.0f, {}, -25.0 } } },     // the grid of the next tube then rests elsewhere, so a real amp thumps too
        { "Marechal2205", marechal2205Circuit,
          { "amp1_marechal_800_2205", {}, { { "gain", 100.0f }, { "boost_volume", 100.0f }, { "boost_bass", 100.0f }, { "boost_middle", 100.0f }, { "boost_treble", 100.0f }, { "volume", 100.0f }, { "bass", 100.0f },
                                     { "treble", 100.0f }, { "master", 100.0f }, { "reverb", 100.0f }, { "presence", 100.0f } },
            { { 440.0, -65.0 }, { 1318.5, -48.0 }, { 2637.0, -35.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "gain", 80.0f }, { "boost_volume", 60.0f }, { "master", 60.0f }, { "reverb", 0.0f } }, { { "boost", 0.0f } } },
        { "Marechal4140", marechal4140Circuit,
          { "amp1_marechal_800_4140", {}, { { "volume1", 100.0f }, { "treble1", 100.0f }, { "middle1", 100.0f }, { "bass1", 100.0f }, { "reverb", 100.0f }, { "bright", 1.0f }, { "boost", 1.0f }, { "master", 100.0f },
                                            { "volume2", 100.0f }, { "treble2", 100.0f }, { "middle2", 100.0f }, { "bass2", 100.0f }, { "input", 0.0f } },
            { { 440.0, -65.0 }, { 1318.5, -48.0 }, { 2637.0, -35.0 } }, 25.0, 1, -60.0, 9.0 },
          { { "volume2", 80.0f }, { "master", 100.0f }, { "reverb", 0.0f } }, { { "bright", 1.0f, { { "input", 0.0f } } , -60.0, 2000.0 }, { "boost", 1.0f, { { "input", 0.0f } } }, { "input", 0.0f }, { "input", 3.0f } } },
        { "MarechalJubileu", marechalJubileuCircuit,
          { "amp1_marechal_jubileu", {}, { { "presence", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "master", 100.0f }, { "lead_master", 100.0f }, { "gain", 100.0f }, { "lead", 1.0f } },
            { { 440.0, -54.0 }, { 1318.5, -48.0 }, { 2637.0, -35.0 } }, 25.0, 1, -60.0, 9.0 },
          { { "gain", 80.0f }, { "lead_master", 70.0f }, { "master", 70.0f }, { "lead", 1.0f } }, { { "lead", 0.0f }, { "clip", 1.0f, { { "lead", 0.0f } } }, { "low", 1.0f } } },
        { "MarechalMajor", marechalMajorCircuit,
          { "amp1_marechal_major", {}, { { "presence", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "volume1", 100.0f }, { "volume2", 100.0f }, { "input", 4.0f } },
            { { 440.0, -65.0 }, { 1318.5, -48.0 }, { 2637.0, -33.0 } }, 25.0, 1, -60.0, 9.0 },
          { { "volume1", 100.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 4.0f, {}, -45.0 } } },      // that cable as in Marechal1959
        { "FendaDupla", fendaDuplaCircuit,
          { "amp1_fenda_dupla", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "bass", 100.0f }, { "reverb", 100.0f }, { "bright", 1.0f } },
            { { 440.0, -85.0 }, { 1318.5, -65.0 }, { 2637.0, -50.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 70.0f }, { "reverb", 0.0f } }, { { "bright", 1.0f } } },
        { "FendaVibrante", fendaVibranteCircuit,
          { "amp1_fenda_vibrante", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "reverb", 100.0f }, { "bright", 1.0f } },
            { { 440.0, -75.0 }, { 1318.5, -59.0 }, { 2637.0, -51.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 70.0f }, { "reverb", 0.0f } }, { { "bright", 1.0f } } },
        { "FendaRei", fendaReiCircuit,
          { "amp1_fenda_rei", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "dwell", 100.0f }, { "mix", 100.0f }, { "tone", 100.0f }, { "fat", 1.0f } },
            { { 440.0, -60.0 }, { 1318.5, -44.0 }, { 2637.0, -34.0 } }, 25.0, 1, -60.0, 6.0 },
          { { "volume", 70.0f }, { "mix", 0.0f } }, { { "fat", 1.0f }, { "input", 1.0f } } },
        { "FendaPrincipe", fendaPrincipeCircuit,
          { "amp1_fenda_principe", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "reverb", 100.0f } },
            { { 440.0, -75.0 }, { 1318.5, -57.0 }, { 2637.0, -45.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 80.0f }, { "reverb", 0.0f } }, {} },
        { "Voz30", voz30Circuit,
          { "amp1_voz_30", {}, { { "normal", 100.0f }, { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "cut", 0.0f }, { "channel", 1.0f } },
            { { 440.0, -60.0 }, { 1318.5, -47.0 }, { 2637.0, -30.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "volume", 80.0f } }, { { "channel", 0.0f }, { "channel", 1.0f } } },
        { "SemIgual30", semIgual30Circuit,
          { "amp1_sem_igual_30", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "volume2", 100.0f }, { "tone", 5.0f }, { "cut", 0.0f }, { "master", 100.0f } },
            { { 440.0, -72.0 }, { 1318.5, -52.0 }, { 2637.0, -32.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "volume", 80.0f }, { "master", 70.0f } }, { { "first", 0.0f }, { "half", 1.0f }, { "tone", 5.0f, { { "first", 0.0f } } } } },
        { "Solnado100", solnado100Circuit,
          { "amp1_solnado_100", {}, { { "normal", 100.0f }, { "overdrive", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "normal_master", 100.0f },
                            { "overdrive_master", 100.0f }, { "presence", 100.0f } },
            { { 440.0, -32.0 }, { 1318.5, -30.5 }, { 2637.0, -28.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "overdrive", 70.0f }, { "overdrive_master", 40.0f } }, { { "lead", 0.0f, {}, -52.0 }, { "crunch", 0.0f, { { "lead", 0.0f } } }, { "bright", 1.0f, { { "lead", 0.0f } } } } },
        { "Ervilha5150", ervilha5150Circuit,
          { "amp1_ervilha_5150", {}, { { "rhythm", 100.0f }, { "lead", 100.0f }, { "low", 100.0f }, { "middle", 100.0f }, { "high", 100.0f }, { "rhythm_post", 100.0f }, { "lead_post", 100.0f },
                             { "resonance", 100.0f }, { "presence", 100.0f } },
            { { 440.0, -34.5 }, { 1318.5, -31.0 }, { 2637.0, -28.5 } }, 25.0, 1, -60.0, 5.0 },
          { { "lead", 60.0f }, { "lead_post", 40.0f } }, { { "lead_channel", 0.0f, {}, -49.0 }, { "crunch", 0.0f, { { "lead_channel", 0.0f } } }, { "bright", 1.0f, { { "lead_channel", 0.0f } } } } },
        { "Helena5150", helena5150Circuit,
          { "amp1_helena_5150_3", {}, { { "gain1", 100.0f }, { "low1", 100.0f }, { "middle1", 100.0f }, { "high1", 100.0f }, { "volume1", 100.0f }, { "presence1", 100.0f }, { "gain2", 100.0f },
                             { "low2", 100.0f }, { "middle2", 100.0f }, { "high2", 100.0f }, { "volume2", 100.0f }, { "presence2", 100.0f }, { "gain3", 100.0f }, { "low3", 100.0f },
                             { "middle3", 100.0f }, { "high3", 100.0f }, { "volume3", 100.0f }, { "presence3", 100.0f }, { "channel", 2.0f } },
            { { 440.0, -39.5 }, { 1318.5, -32.5 }, { 2637.0, -30.5 } }, 25.0, 1, -60.0, 11.0 },
          { { "channel", 2.0f }, { "gain3", 60.0f }, { "volume3", 40.0f } }, { { "channel", 0.0f, {}, -55.0 }, { "channel", 2.0f } } },
        { "MarechalJVM", marechalJVMCircuit,
          { "amp1_marechal_jvm", {}, { { "gain4", 100.0f }, { "volume4", 100.0f }, { "treble4", 100.0f }, { "middle4", 100.0f }, { "bass4", 100.0f }, { "master1", 100.0f }, { "presence", 100.0f }, { "resonance", 100.0f }, { "channel", 3.0f }, { "mode4", 2.0f } },
            { { 440.0, -34.5 }, { 1318.5, -28.0 }, { 2637.0, -25.5 } }, 25.0, 1, -60.0, 11.0 },
          { { "channel", 3.0f }, { "mode4", 2.0f }, { "gain4", 60.0f }, { "volume4", 40.0f } },
          { { "channel", 0.0f, {}, -44.0 }, { "channel", 1.0f, {}, -44.0 }, { "channel", 3.0f, {}, -44.0 }, { "mode3", 0.0f }, { "mode3", 2.0f, {}, -44.0 }, { "mode4", 2.0f, { { "channel", 3.0f } }, -44.0 }, { "second", 1.0f } } },
        { "GasoleoVH4", gasoleoVH4Circuit,
          { "amp1_gasoleo_vh4", {}, { { "gain1", 100.0f }, { "volume1", 100.0f }, { "treble1", 100.0f }, { "middle1", 100.0f }, { "bass1", 100.0f }, { "gain2", 100.0f }, { "volume2", 100.0f }, { "treble2", 100.0f }, { "middle2", 100.0f }, { "bass2", 100.0f }, { "gain3", 100.0f }, { "volume3", 100.0f }, { "treble3", 100.0f }, { "middle3", 100.0f }, { "bass3", 100.0f }, { "gain4", 100.0f }, { "volume4", 100.0f }, { "treble4", 100.0f }, { "middle4", 100.0f }, { "bass4", 100.0f }, { "master", 100.0f }, { "presence", 100.0f }, { "deep", 100.0f }, { "channel", 3.0f } },
            { { 440.0, -34.5 }, { 1318.5, -28.0 }, { 2637.0, -25.5 } }, 25.0, 1, -60.0, 11.0 },
          { { "channel", 3.0f }, { "gain4", 60.0f }, { "volume4", 40.0f } }, { { "channel", 0.0f, {}, -44.0 }, { "channel", 1.0f, {}, -44.0 }, { "channel", 3.0f, {}, -44.0 }, { "bright1", 1.0f, { { "channel", 0.0f } } }, { "bright2", 1.0f, { { "channel", 1.0f } } } } },
        { "Banco2C", banco2CCircuit,
          { "amp1_banco_2c", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "master", 100.0f }, { "lead_drive", 70.0f }, { "lead_master", 100.0f },
                             { "presence", 100.0f }, { "eq80", 100.0f }, { "eq240", 100.0f }, { "eq750", 100.0f }, { "eq2200", 100.0f }, { "eq6600", 100.0f } },
            { { 440.0, -34.5 }, { 1318.5, -32.0 }, { 2637.0, -28.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "lead_drive", 70.0f }, { "lead_master", 50.0f }, { "master", 50.0f } }, { { "lead", 0.0f, {}, -56.0 }, { "bright", 1.0f }, { "treble_shift", 1.0f }, { "bass_shift", 1.0f }, { "deep", 1.0f }, { "lead_bright", 1.0f }, { "equalizer", 0.0f } } },
        { "IdaMP1", idaMP1Circuit,
          { "amp1_ida_mp1", {}, { { "od1", 100.0f }, { "od2", 100.0f }, { "master", 100.0f }, { "bass", 100.0f }, { "mid", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "output", 100.0f }, { "power_presence", 100.0f } },
            { { 440.0, -65.0 }, { 1318.5, -48.0 }, { 2637.0, -42.0 } }, 25.0, 1, -60.0, 11.0 },
          { { "od1", 60.0f } }, { { "voicing", 1.0f, {}, -70.0 } } },
        { "Angulo530", angulo530Circuit,
          { "amp1_angulo_530", {}, { { "clean_gain", 100.0f }, { "clean_bass", 100.0f }, { "clean_middle", 100.0f }, { "clean_treble", 100.0f }, { "clean_volume", 100.0f }, { "lead_gain", 100.0f }, { "lead_bass", 100.0f }, { "lead_middle", 100.0f }, { "lead_treble", 100.0f }, { "post_treble", 100.0f }, { "lead_volume", 100.0f }, { "output", 100.0f }, { "power_presence", 100.0f }, { "sound", 3.0f } },
            { { 440.0, -36.0 }, { 1318.5, -32.5 }, { 2637.0, -29.5 } }, 25.0, 1, -60.0, 11.0 },
          { { "lead_gain", 60.0f } }, { { "sound", 0.0f, {}, -40.0 }, { "sound", 1.0f, {}, -40.0 }, { "sound", 2.0f, {}, -40.0 }, { "bright", 1.0f, { { "sound", 0.0f } } } } },
        { "BancoIII", bancoIIICircuit,
          { "amp1_banco_iii", {}, { { "volume", 80.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "lead_drive", 80.0f }, { "lead_master", 80.0f }, { "master", 80.0f }, { "presence", 100.0f }, { "equalizer", 0.0f } },
            { { 440.0, -52.5 }, { 1318.5, -39.0 }, { 2637.0, -35.0 } }, 25.0, 1, -60.0, 13.0 },
          { { "lead", 1.0f } },
          { { "lead", 0.0f, {}, -44.0 }, { "rhythm_two", 1.0f, {}, -44.0 }, { "rhythm_two", 1.0f, { { "lead", 0.0f } }, -44.0 }, { "bright", 1.0f, {}, -44.0 }, { "treble_shift", 1.0f, {}, -44.0 },
            { "bass_shift", 1.0f, {}, -44.0 }, { "deep", 1.0f, {}, -44.0 }, { "lead_bright", 1.0f, {}, -44.0 }, { "equalizer", 0.0f, {}, -44.0 }, { "full_power", 0.0f, {}, -44.0 } } },
        { "BancoIV", bancoIVCircuit,
          { "amp1_banco_iv", {}, { { "lead_gain", 100.0f }, { "lead_drive", 100.0f }, { "equalizer", 0.0f }, { "mode", 2.0f } },
            { { 440.0, -58.0 }, { 1318.5, -35.5 }, { 2637.0, -32.0 } }, 25.0, 1, -60.0, 13.0 },
          { { "mode", 2.0f } },
          { { "mode", 0.0f, {}, -44.0 }, { "mode", 1.0f, {}, -44.0 }, { "lead_fat", 0.0f, {}, -44.0 }, { "lead_bright", 0.0f, {}, -44.0 }, { "shift3", 1.0f, {}, -44.0 }, { "mid_gain", 1.0f, {}, -44.0 },
            { "equalizer", 0.0f, {}, -44.0 }, { "pentode", 1.0f, {}, -44.0 }, { "class_a", 1.0f, {}, -44.0 }, { "bright1", 1.0f, { { "mode", 0.0f } }, -44.0 }, { "fat2", 0.0f, { { "mode", 1.0f } }, -44.0 }, { "shift2", 1.0f, { { "mode", 1.0f } }, -44.0 } } },
        { "BancoV", bancoVCircuit,
          { "amp1_banco_v", {}, { { "gain3", 70.0f }, { "voice3", 1.0f }, { "eq3", 0.0f }, { "mode3", 1.0f }, { "channel", 2.0f } },
            { { 440.0, -34.5 }, { 1318.5, -28.0 }, { 2637.0, -25.5 } }, 25.0, 1, -60.0, 13.0 },
          { { "channel", 2.0f }, { "gain3", 60.0f }, { "master3", 40.0f } },
          { { "channel", 0.0f, {}, -44.0 }, { "channel", 1.0f, {}, -44.0 }, { "mode3", 0.0f, {}, -44.0 }, { "mode3", 2.0f, {}, -44.0 }, { "voice3", 1.0f, {}, -44.0 }, { "half3", 1.0f, {}, -44.0 },
            { "eq3", 0.0f, {}, -44.0 }, { "curve3", 1.0f, {}, -44.0 }, { "triode", 1.0f, {}, -44.0 } } },
        { "BancoQuadruplo", bancoQuadruploCircuit,
          { "amp1_banco_quadruplo", {}, { { "volume1", 100.0f }, { "treble1", 100.0f }, { "bass1", 100.0f }, { "middle1", 100.0f }, { "master1", 100.0f }, { "lead_drive1", 100.0f }, { "lead_master1", 100.0f }, { "eq80_1", 100.0f }, { "eq240_1", 100.0f }, { "eq750_1", 100.0f }, { "eq2200_1", 100.0f }, { "eq6600_1", 100.0f }, { "volume2", 100.0f }, { "treble2", 100.0f }, { "bass2", 100.0f }, { "middle2", 100.0f }, { "master2", 100.0f }, { "lead_drive2", 70.0f }, { "lead_master2", 100.0f }, { "eq80_2", 100.0f }, { "eq240_2", 100.0f }, { "eq750_2", 100.0f }, { "eq2200_2", 100.0f }, { "eq6600_2", 100.0f }, { "output", 100.0f }, { "presence", 100.0f }, { "mode", 3.0f } },
            { { 440.0, -44.0 }, { 1318.5, -42.0 }, { 2637.0, -41.0 } }, 30.0, 1, -60.0, 15.0 },
          { { "mode", 3.0f }, { "output", 40.0f } }, { { "mode", 0.0f }, { "mode", 2.0f }, { "mode", 3.0f, {}, -34.0 }, { "bright1", 0.0f, { { "mode", 0.0f } } }, { "treble_shift1", 1.0f, { { "mode", 2.0f } } },
            { "bass_shift1", 1.0f, { { "mode", 0.0f } } }, { "deep1", 0.0f, { { "mode", 0.0f } } }, { "lead_bright1", 1.0f, { { "mode", 2.0f } } }, { "equalizer1", 1.0f, { { "mode", 2.0f } } }, { "treble_shift2", 1.0f, { { "mode", 1.0f } } },
            { "equalizer2", 1.0f, { { "mode", 1.0f } } } } },
        { "BancoEstrelado", bancoEstreladoCircuit,
          { "amp1_banco_estrelado", {}, { { "gain1", 100.0f }, { "treble1", 100.0f }, { "middle1", 100.0f }, { "bass1", 100.0f }, { "presence1", 100.0f }, { "master1", 100.0f }, { "reverb1", 100.0f },
                               { "gain2", 100.0f }, { "treble2", 100.0f }, { "middle2", 100.0f }, { "bass2", 100.0f }, { "presence2", 100.0f }, { "master2", 100.0f }, { "reverb2", 100.0f },
                               { "drive", 100.0f }, { "second", 1.0f } },
            { { 440.0, -70.0 }, { 1318.5, -48.0 }, { 2637.0, -35.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "second", 1.0f }, { "gain2", 60.0f }, { "drive", 70.0f }, { "master2", 50.0f }, { "reverb1", 0.0f }, { "reverb2", 0.0f } }, { { "second", 1.0f }, { "drive_on", 0.0f, { { "second", 1.0f } }, -54.0 }, { "thick", 2.0f, { { "second", 1.0f } } }, { "half1", 1.0f } } },
        { "Feiticeiro002", feiticeiro002Circuit,
          { "amp1_feiticeiro_002", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "bass", 100.0f }, { "reverb_send", 100.0f }, { "reverb_return", 100.0f }, { "level", 100.0f }, { "high", 6.0f }, { "low", 6.0f }, { "bright", 1.0f } },
            { { 440.0, -90.0 }, { 1318.5, -61.0 }, { 2637.0, -42.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 80.0f }, { "level", 80.0f }, { "reverb_send", 0.0f } }, { { "bright", 1.0f }, { "deep", 1.0f, {}, -45.0 }, { "microphone", 1.0f }, { "mid", 1.0f }, { "high", 6.0f }, { "low", 0.0f } } },
        { "FritoBE100", fritoBE100Circuit,
          { "amp1_frito_be_100", {}, { { "gain", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "master", 100.0f }, { "presence", 100.0f }, { "clean_volume", 100.0f }, { "clean_bass", 100.0f }, { "clean_treble", 100.0f }, { "channel", 2.0f } },
            { { 440.0, -56.0 }, { 1318.5, -49.0 }, { 2637.0, -37.0 } }, 25.0, 1, -60.0, 7.0 },
          { { "gain", 70.0f } }, { { "channel", 0.0f }, { "channel", 2.0f, {}, -43.0 }, { "bright", 0.0f, { { "channel", 0.0f } } }, { "voice", 0.0f, {}, -60.0, 3000.0 }, { "voice", 2.0f }, { "fat", 1.0f }, { "c45", 1.0f }, { "saturation", 1.0f } } },
        { "BomSilva", bomSilvaCircuit,
          { "amp1_bom_silva", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "gain", 100.0f }, { "lead_treble", 100.0f }, { "lead_middle", 100.0f }, { "lead_bass", 100.0f }, { "lead_volume", 100.0f }, { "master", 100.0f }, { "presence", 100.0f } },
            { { 440.0, -58.0 }, { 1318.5, -45.0 }, { 2637.0, -23.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "gain", 70.0f } }, { { "lead", 0.0f }, { "bright", 1.0f, { { "lead", 0.0f } } }, { "lead_bright", 1.0f }, { "shift", 1.0f, {}, -52.0 } } },
        { "Lesma147", lesma147Circuit,                          // aliasing: see its circuit. With two microphones both sides differ
          { "amp1_lesma_147", { { "stereo", 0.0f } }, { { "volume", 100.0f }, { "stereo", 0.0f } }, {}, 25.0, 1, -60.0, 5.0 },
          {}, { { "fast", 1.0f }, { "stereo", 1.0f } } },
        { "OrlandoJC120", orlandoJC120Circuit,
          { "amp1_orlando_jc_120", { { "effect", 1.0f } }, { { "normal_volume", 100.0f }, { "normal_treble", 100.0f }, { "normal_middle", 100.0f }, { "normal_bass", 100.0f }, { "volume", 100.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "bass", 100.0f }, { "distortion", 100.0f }, { "reverb", 100.0f }, { "speed", 100.0f }, { "depth", 100.0f }, { "effect", 1.0f } },
            { { 440.0, -77.0 }, { 1318.5, -58.0 }, { 2637.0, -49.0 } }, 25.0, 1, -31.0, 2.0 },      // the coupling capacitors of the second speaker differ a little
          { { "effect", 1.0f }, { "volume", 60.0f }, { "distortion", 50.0f }, { "reverb", 0.0f } }, { { "effect_channel", 0.0f }, { "bright", 1.0f }, { "normal_bright", 1.0f, { { "effect_channel", 0.0f } } }, { "low", 1.0f }, { "effect", 2.0f } } },
        { "SolBeta", solBetaCircuit,
          { "amp1_sol_beta", {}, { { "a_drive", 100.0f }, { "a_bass", 100.0f }, { "a_middle", 100.0f }, { "a_treble", 100.0f }, { "a_reverb", 100.0f }, { "a_level", 100.0f }, { "b_drive", 100.0f }, { "b_bass", 100.0f }, { "b_middle", 100.0f }, { "b_treble", 100.0f }, { "b_reverb", 100.0f }, { "b_level", 100.0f }, { "master", 100.0f }, { "input", 1.0f } },
            { { 440.0, -54.0 }, { 1318.5, -55.0 }, { 2637.0, -50.0 } }, 25.0, 1, -60.0, 14.0 },
          { { "a_drive", 70.0f } }, { { "input", 1.0f }, { "input", 2.0f } } },
        { "Marechal1959", marechal1959Circuit,
          { "amp1_marechal_1959", {}, { { "loudness1", 100.0f }, { "loudness2", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "input", 4.0f } },
            { { 440.0, -51.0 }, { 1318.5, -37.0 }, { 2637.0, -29.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "loudness1", 70.0f }, { "loudness2", 50.0f }, { "input", 4.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -27.0 } } },   // with the cable the first grid sees another resistance, so a real amp thumps too
        { "Marechal1987", marechal1987Circuit,
          { "amp1_marechal_1987", {}, { { "volume1", 100.0f }, { "volume2", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "input", 4.0f } },
            { { 440.0, -55.0 }, { 1318.5, -37.0 }, { 2637.0, -29.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "volume1", 70.0f }, { "volume2", 50.0f }, { "input", 4.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -27.0 } } },   // that cable as in Marechal1959
        { "Marechal1992", marechal1992Circuit,
          { "amp1_marechal_1992", {}, { { "loudness1", 100.0f }, { "loudness2", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "input", 4.0f } },
            { { 440.0, -56.0 }, { 1318.5, -52.0 }, { 2637.0, -37.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "loudness1", 70.0f }, { "loudness2", 50.0f }, { "input", 4.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -27.0 } } },   // that cable as in Marechal1959
        { "Marechal45", marechal45Circuit,
          { "amp1_marechal_45", {}, { { "loudness1", 100.0f }, { "loudness2", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "input", 4.0f } },
            { { 440.0, -85.0 }, { 1318.5, -60.0 }, { 2637.0, -33.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "loudness1", 70.0f }, { "loudness2", 50.0f }, { "input", 4.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -27.0 } } },   // that cable as in Marechal1959
        { "Marechal100", marechal100Circuit,
          { "amp1_marechal_100", {}, { { "loudness1", 100.0f }, { "loudness2", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "input", 4.0f } },
            { { 440.0, -85.0 }, { 1318.5, -60.0 }, { 2637.0, -33.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "loudness1", 70.0f }, { "loudness2", 50.0f }, { "input", 4.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -27.0 } } },   // that cable as in Marechal1959
        { "LenhaSupergrupo", lenhaSupergrupoCircuit,
          { "amp1_lenha_supergrupo", {}, { { "gain_one", 100.0f }, { "gain_two", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "input", 4.0f } },
            { { 440.0, -72.0 }, { 1318.5, -54.0 }, { 2637.0, -45.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "gain_one", 60.0f }, { "gain_two", 50.0f }, { "input", 4.0f } }, { { "input", 0.0f, {}, -18.0 }, { "input", 1.0f, {}, -18.0 }, { "input", 3.0f, {}, -50.0 }, { "input", 4.0f, {}, -18.0 } } },
        { "MarechalTres", marechalTresCircuit,
          { "amp1_marechal_tres", {}, { { "gain", 100.0f }, { "loudness1", 100.0f }, { "loudness2", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "presence", 100.0f }, { "master", 100.0f }, { "boost", 1.0f }, { "jump", 1.0f } },
            { { 440.0, -45.0 }, { 1318.5, -35.0 }, { 2637.0, -25.0 } }, 25.0, 1, -60.0, 9.0 },
          { { "gain", 60.0f }, { "loudness1", 60.0f }, { "loudness2", 40.0f }, { "master", 40.0f } }, { { "boost", 0.0f }, { "jump", 1.0f, {}, -27.0 } } },
        { "FendaBaixista", fendaBaixistaCircuit,
          { "amp1_fenda_baixista", {}, { { "bright", 100.0f }, { "normal", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "presence", 100.0f }, { "input", 4.0f } },
            { { 440.0, -72.0 }, { 1318.5, -56.0 }, { 2637.0, -39.0 } }, 15.0, 1, -60.0, 4.0 },
          { { "bright", 70.0f }, { "normal", 50.0f }, { "input", 4.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -27.0 } } },
        { "FendaTweed", fendaTweedCircuit,
          { "amp1_fenda_tweed", {}, { { "instrument", 100.0f }, { "microphone", 100.0f }, { "tone", 100.0f }, { "input", 4.0f } },
            { { 440.0, -73.0 }, { 1318.5, -55.0 }, { 2637.0, -43.0 } }, 15.0, 1, -60.0, 4.0 },
          { { "instrument", 70.0f }, { "microphone", 50.0f }, { "input", 4.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -27.0 } } },
        { "FendaCampea", fendaCampeaCircuit,
          { "amp1_fenda_campea", {}, { { "volume", 100.0f } },
            { { 440.0, -73.0 }, { 1318.5, -55.0 }, { 2637.0, -43.0 } }, 15.0, 1, -60.0, 4.0 },
          { { "volume", 70.0f } }, { { "input", 1.0f } } },
        { "FendaLuxo", fendaLuxoCircuit,
          { "amp1_fenda_luxo", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "reverb", 100.0f } },
            { { 440.0, -75.0 }, { 1318.5, -55.0 }, { 2637.0, -36.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 70.0f }, { "normal_volume", 70.0f }, { "reverb", 0.0f } }, { { "input", 0.0f }, { "input", 1.0f }, { "input", 3.0f } } },
        { "FendaPalco", fendaPalcoCircuit,
          { "amp1_fenda_palco", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "bass", 100.0f }, { "bright", 1.0f } },
            { { 440.0, -98.0 }, { 1318.5, -78.0 }, { 2637.0, -60.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 70.0f }, { "normal_volume", 70.0f } }, { { "bright", 1.0f }, { "input", 0.0f }, { "input", 1.0f }, { "input", 3.0f }, { "normal_bright", 1.0f, { { "input", 0.0f } } } } },
        { "FendaGemea", fendaGemeaCircuit,
          { "amp1_fenda_gemea", {}, { { "bright", 100.0f }, { "normal", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "presence", 100.0f }, { "input", 4.0f } },
            { { 440.0, -72.0 }, { 1318.5, -56.0 }, { 2637.0, -37.0 } }, 15.0, 1, -60.0, 4.0 },
          { { "bright", 70.0f }, { "normal", 50.0f }, { "input", 4.0f } }, { { "input", 1.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -27.0 } } },
        { "FendaBaixista100", fendaBaixista100Circuit,
          { "amp1_fenda_baixista100", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "bass", 100.0f }, { "bright", 1.0f }, { "master", 100.0f } },
            { { 440.0, -115.0 }, { 1318.5, -83.0 }, { 2637.0, -53.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 90.0f }, { "bass_volume", 90.0f }, { "master", 100.0f } }, { { "bright", 1.0f }, { "input", 0.0f }, { "input", 1.0f }, { "input", 3.0f }, { "deep", 1.0f, { { "input", 0.0f } } } } },
        { "Prateado1484", prateado1484Circuit,
          { "amp1_prateado_1484", {}, { { "volume2", 100.0f }, { "bass2", 100.0f }, { "treble2", 100.0f } },
            { { 440.0, -81.0 }, { 1318.5, -60.0 }, { 2637.0, -50.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume1", 70.0f }, { "volume2", 70.0f }, { "reverb", 0.0f } }, { { "input", 0.0f } } },
        { "Supremo6424", supremo6424Circuit,
          { "amp1_supremo_6424", {}, { { "volume2", 100.0f }, { "tone2", 100.0f } },
            { { 440.0, -90.0 }, { 1318.5, -70.0 }, { 2637.0, -50.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume1", 70.0f }, { "volume2", 70.0f } }, { { "input", 0.0f }, { "input", 1.0f }, { "input", 2.0f } } },
        { "Sol200S", sol200SCircuit,
          { "amp1_sol_200s", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "bass", 100.0f }, { "high_boost", 1.0f } },
            { { 440.0, -70.0 }, { 1318.5, -46.0 }, { 2637.0, -32.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 80.0f } }, { { "low_boost", 0.0f }, { "high_boost", 1.0f } } },
        { "Galego800", galego800Circuit,
          { "amp1_galego_800", {}, { { "volume", 100.0f }, { "treble", 100.0f }, { "high_mid", 100.0f }, { "low_mid", 100.0f }, { "bass", 100.0f }, { "boost", 100.0f }, { "high_master", 100.0f }, { "low_master", 100.0f } },
            { { 440.0, -46.0 }, { 1318.5, -29.0 }, { 2637.0, -27.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 80.0f }, { "boost", 80.0f } }, { { "pad", 1.0f }, { "low_cut", 1.0f }, { "contour", 1.0f }, { "high_boost", 1.0f }, { "biamp", 1.0f } } },
        { "Rendeiro100", rendeiro100Circuit,
          { "amp1_rendeiro_100", {}, { { "channel", 2.0f }, { "gain1", 100.0f }, { "master1", 100.0f }, { "gain2", 100.0f }, { "master2", 100.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "bass", 100.0f }, { "presence", 100.0f }, { "reverb", 0.0f } },
            { { 440.0, -46.0 }, { 1318.5, -35.0 }, { 2637.0, -27.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "gain2", 90.0f }, { "gain1", 90.0f }, { "reverb", 0.0f } }, { { "channel", 0.0f }, { "channel", 2.0f }, { "boost", 1.0f } } },
        { "PolitomMini", politomMiniCircuit,
          { "amp1_politom_mini", {}, { { "volume", 100.0f }, { "distortion", 100.0f }, { "drive", 100.0f }, { "bass", 100.0f }, { "middle", 100.0f }, { "treble", 100.0f }, { "voice", 2.0f }, { "reverb", 0.0f } },
            { { 440.0, -46.0 }, { 1318.5, -35.0 }, { 2637.0, -27.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "volume", 80.0f }, { "drive", 80.0f }, { "reverb", 0.0f } }, { { "distortion", 50.0f }, { "voice", 0.0f }, { "voice", 2.0f }, { "input", 1.0f } } },
        { "Fenda85", fenda85Circuit,
          { "amp1_fenda_85", {}, { { "gain", 100.0f }, { "boost", 1.0f }, { "limiter", 0.0f }, { "presence", 100.0f }, { "drive_volume", 100.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "bass", 100.0f }, { "reverb", 0.0f } },
            { { 440.0, -110.0 }, { 1318.5, -54.0 }, { 2637.0, -41.0 } }, 25.0, 1, -60.0, 6.0 },
          { { "gain", 60.0f }, { "drive_volume", 30.0f }, { "reverb", 0.0f } }, { { "overdrive", 0.0f }, { "boost", 1.0f }, { "input", 1.0f } } },
        { "CarvaoLegado", carvaoLegadoCircuit,
          { "amp1_carvao_legado", {}, { { "drive", 90.0f }, { "volume", 60.0f }, { "presence", 100.0f }, { "reverb", 0.0f } },
            { { 440.0, -46.0 }, { 1318.5, -35.0 }, { 2637.0, -26.0 } }, 25.0, 1, -60.0, 8.0 },
          { { "drive", 90.0f }, { "clean_volume", 80.0f }, { "reverb", 0.0f } }, { { "lead", 0.0f }, { "clean_presence", 1.0f, { { "lead", 0.0f } } } } },
        { "BancoDuplo", bancoDuploCircuit,
          { "amp1_banco_duplo", {}, { { "orange_gain", 100.0f }, { "orange_treble", 100.0f }, { "orange_mid", 100.0f }, { "orange_bass", 100.0f }, { "orange_presence", 100.0f }, { "orange_master", 100.0f },
                                      { "red_gain", 100.0f }, { "red_treble", 100.0f }, { "red_mid", 100.0f }, { "red_bass", 100.0f }, { "red_presence", 100.0f }, { "red_master", 100.0f } },
            { { 440.0, -34.5 }, { 1318.5, -28.5 }, { 2637.0, -29.0 } }, 25.0, 1, -60.0, 5.0 },
          { { "red_gain", 70.0f } }, { { "red", 0.0f }, { "clean", 1.0f, { { "red", 0.0f } } }, { "style", 2.0f }, { "style", 1.0f, { { "red", 0.0f } } }, { "rectifier", 1.0f } } },
        { "Altivo103", altivo103Circuit,
          { "amp1_altivo_103", {}, { { "normal", 100.0f }, { "brill", 100.0f }, { "bass", 100.0f }, { "treble", 100.0f }, { "middle", 100.0f }, { "presence", 100.0f }, { "master", 100.0f }, { "input", 4.0f } },
            { { 440.0, -62.0 }, { 1318.5, -31.0 }, { 2637.0, -26.5 } }, 25.0, 1, -60.0, 4.0 },
          { { "normal", 80.0f }, { "brill", 80.0f }, { "master", 100.0f } }, { { "input", 0.0f, {}, -47.0 }, { "input", 1.0f, {}, -46.0 }, { "input", 2.0f, {}, -47.0 }, { "input", 3.0f, {}, -42.0 } } },
        { "Laranja120", laranja120Circuit,
          { "amp1_laranja_120", {}, { { "bass", 100.0f }, { "treble", 100.0f }, { "drive", 100.0f }, { "gain", 100.0f } },
            { { 440.0, -72.0 }, { 1318.5, -39.0 }, { 2637.0, -23.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "gain", 70.0f } }, { { "input", 0.0f }, { "fac", 0.0f }, { "fac", 5.0f }, { "fac", 3.0f } } },
        { "AmparoB15", amparoB15Circuit,
          { "amp1_amparo_b15", {}, { { "volume1", 100.0f }, { "treble1", 100.0f }, { "bass1", 100.0f } },
            { { 440.0, -110.0 }, { 1318.5, -98.0 }, { 2637.0, -74.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "volume1", 70.0f }, { "volume2", 70.0f } }, { { "input", 0.0f }, { "input", 2.0f }, { "input", 0.0f, { { "input", 2.0f } } } } },
        { "AmparoSVT", amparoSVTCircuit,
          { "amp1_amparo_svt", {}, { { "volume1", 100.0f }, { "treble1", 100.0f }, { "middle", 100.0f }, { "bass1", 100.0f }, { "volume2", 100.0f }, { "treble2", 100.0f }, { "bass2", 100.0f }, { "ultra_high1", 1.0f }, { "ultra_high2", 1.0f }, { "input", 4.0f } },
            { { 440.0, -77.0 }, { 1318.5, -52.0 }, { 2637.0, -37.0 } }, 25.0, 1, -60.0, 4.0 },
          { { "volume1", 50.0f }, { "volume2", 50.0f } }, { { "input", 0.0f }, { "input", 2.0f }, { "input", 3.0f }, { "input", 4.0f, {}, -50.0 }, { "ultra_high1", 1.0f }, { "ultra_low1", 0.0f }, { "ultra_low1", 2.0f }, { "frequency", 0.0f }, { "frequency", 2.0f },
                                                                    { "ultra_high2", 1.0f, { { "input", 3.0f } } }, { "ultra_low2", 1.0f, { { "input", 3.0f } } } } } };
    return tests;
}

/** Every knob must do what its name says. SPICE cannot tell, because it is told the position of the wiper. */
void directions (const AmpTest& t)
{
    struct Direction { const char *what, *id; double hertz, against; Settings around {}; };     // turned up, the first pitch gains on the second, or by itself
    static const std::map<juce::String, std::vector<Direction>> all {
        { "Marechal2203", { { "more", "gain", 300, 0 }, { "more", "master", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 }, { "more treble", "presence", 3000, 300 } } },
        { "LenhaSupergrupo", { { "more", "gain_one", 300, 0 }, { "more", "gain_two", 300, 0, { { "input", 0.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "presence", 3000, 300 } } },
        { "Marechal1959", { { "more", "loudness1", 300, 0 }, { "more", "loudness2", 300, 0, { { "input", 2.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "presence", 3000, 300 } } },
        { "Marechal100", { { "more", "loudness1", 300, 0 }, { "more", "loudness2", 300, 0, { { "input", 2.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "presence", 3000, 300 } } },
        { "Marechal45", { { "more", "loudness1", 300, 0 }, { "more", "loudness2", 300, 0, { { "input", 2.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "presence", 3000, 300 } } },
        { "Marechal1992", { { "more", "loudness1", 300, 0 }, { "more", "loudness2", 300, 0, { { "input", 2.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "presence", 3000, 300 } } },
        { "Marechal1987", { { "more", "volume1", 300, 0 }, { "more", "volume2", 300, 0, { { "input", 2.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more", "presence", 3000, 0 } } },
        { "MarechalTres", { { "more", "gain", 300, 0 }, { "more", "loudness1", 300, 0 }, { "more", "loudness2", 300, 0, { { "jump", 1.0f }, { "loudness1", 0.0f } } }, { "more", "master", 300, 0 }, { "more bass", "bass", 100, 700 },
                        { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 }, { "more treble", "presence", 3000, 300 } } },
        { "FendaBaixista", { { "more", "bright", 300, 0 }, { "more", "normal", 300, 0, { { "input", 2.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "presence", 3000, 300 } } },
        { "FendaGemea", { { "more", "bright", 300, 0 }, { "more", "normal", 300, 0, { { "input", 2.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "presence", 3000, 300 } } },
        { "FendaTweed",    { { "more", "instrument", 300, 0 }, { "more", "microphone", 300, 0, { { "input", 2.0f } } }, { "more treble", "tone", 3000, 300 } } },
        { "FendaCampea",   { { "more", "volume", 300, 0 } } },
        { "Marechal2205", { { "more", "gain", 300, 0 }, { "more", "boost_volume", 300, 0 }, { "more bass", "boost_bass", 100, 700 }, { "more middle", "boost_middle", 700, 100 }, { "more treble", "boost_treble", 3000, 300 },
                        { "more", "master", 300, 0 }, { "more treble", "presence", 3000, 300 },
                        { "more", "volume", 300, 0, { { "boost", 0.0f } } }, { "more bass", "bass", 100, 700, { { "boost", 0.0f } } }, { "more treble", "treble", 3000, 300, { { "boost", 0.0f } } } } },
        { "Marechal4140", { { "more", "volume2", 300, 0 }, { "more bass", "bass2", 100, 700 }, { "more middle", "middle2", 700, 100 }, { "more treble", "treble2", 3000, 300 }, { "more", "master", 300, 0 },
                        { "more", "volume1", 300, 0, { { "input", 0.0f } } }, { "more bass", "bass1", 100, 700, { { "input", 0.0f } } }, { "more middle", "middle1", 700, 100, { { "input", 0.0f } } }, { "more treble", "treble1", 3000, 300, { { "input", 0.0f } } } } },
        { "MarechalJubileu", { { "more", "gain", 300, 0 }, { "more", "lead_master", 300, 0 }, { "more", "master", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 3000 }, { "more treble", "treble", 3000, 300 }, { "more treble", "presence", 3000, 300 } } },
        { "MarechalMajor",  { { "more", "volume1", 300, 0 }, { "more", "volume2", 300, 0, { { "input", 2.0f } } }, { "more bass", "bass", 200, 800, { { "input", 2.0f } } }, { "more middle", "middle", 700, 3000 }, { "more treble", "treble", 3000, 300 }, { "more treble", "presence", 3000, 300 } } },            // its tone controls sit inside the feedback, which evens out most of what they do
        { "FendaDupla",    { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 } } },
        { "FendaVibrante",  { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more treble", "treble", 3000, 300 } } },
        { "FendaLuxo",      { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more treble", "treble", 3000, 300 }, { "more", "normal_volume", 300, 0, { { "input", 0.0f } } },
                        { "more bass", "normal_bass", 100, 700, { { "input", 0.0f } } }, { "more treble", "normal_treble", 3000, 300, { { "input", 0.0f } } } } },
        { "FendaPalco",     { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 }, { "more", "normal_volume", 300, 0, { { "input", 0.0f } } },
                        { "more bass", "normal_bass", 100, 700, { { "input", 0.0f } } }, { "more treble", "normal_treble", 3000, 300, { { "input", 0.0f } } } } },
        { "FendaBaixista100", { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 }, { "more", "master", 300, 0 },
                        { "more", "bass_volume", 300, 0, { { "input", 0.0f } } }, { "more bass", "bass_bass", 100, 700, { { "input", 0.0f } } }, { "more treble", "bass_treble", 3000, 300, { { "input", 0.0f } } } } },
        { "Prateado1484", { { "more", "volume2", 300, 0 }, { "more bass", "bass2", 100, 700 }, { "more treble", "treble2", 3000, 300 }, { "more", "volume1", 300, 0, { { "input", 0.0f } } },
                        { "more bass", "bass1", 100, 700, { { "input", 0.0f } } }, { "more treble", "treble1", 3000, 300, { { "input", 0.0f } } } } },
        { "Supremo6424", { { "more", "volume2", 300, 0 }, { "more treble", "tone2", 3000, 300 }, { "more", "volume1", 300, 0, { { "input", 1.0f } } }, { "more treble", "tone1", 3000, 300, { { "input", 1.0f } } } } },
        { "Sol200S", { { "more", "volume", 300, 0 }, { "more treble", "treble", 3000, 300 }, { "more bass", "bass", 80, 800 } } },
        { "Galego800", { { "more", "volume", 300, 0 }, { "more bass", "bass", 60, 800 }, { "more low mids", "low_mid", 250, 3000 }, { "more high mids", "high_mid", 1000, 60 }, { "more treble", "treble", 5000, 300 }, { "more", "boost", 300, 0 },
                        { "more", "low_master", 300, 0 }, { "more treble", "high_master", 3000, 100, { { "biamp", 1.0f } } }, { "more middle", "frequency", 700, 100, { { "biamp", 1.0f } } } } },
        { "Rendeiro100", { { "more", "gain2", 300, 0 }, { "more", "master2", 300, 0 }, { "more bass", "bass", 60, 700 }, { "more middle", "middle", 600, 60 }, { "more treble", "treble", 3000, 300 }, { "more treble", "presence", 8000, 300 },
                         { "more", "gain1", 300, 0, { { "channel", 0.0f } } }, { "more", "master1", 300, 0, { { "channel", 0.0f } } } } },
        { "PolitomMini", { { "more", "volume", 300, 0 }, { "more bass", "bass", 60, 1500 }, { "more middle", "middle", 800, 60 }, { "more treble", "treble", 4000, 200 },
                          { "more", "distortion", 300, 0 }, { "more", "drive", 300, 0, { { "distortion", 40.0f } } } } },
        { "Fenda85", { { "more", "volume", 300, 0, { { "overdrive", 0.0f } } }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 4000 }, { "more treble", "treble", 4000, 300 },
                       { "more", "gain", 300, 0 }, { "more", "drive_volume", 300, 0 }, { "more treble", "presence", 4000, 300 } } },
        { "CarvaoLegado", { { "more", "drive", 300, 0 }, { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 }, { "more treble", "presence", 3000, 300 },
                        { "more", "clean_volume", 300, 0, { { "lead", 0.0f } } }, { "more bass", "clean_bass", 100, 700, { { "lead", 0.0f } } }, { "more middle", "clean_middle", 700, 100, { { "lead", 0.0f } } }, { "more treble", "clean_treble", 3000, 300, { { "lead", 0.0f } } } } },
        { "FendaRei",       { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 } } },
        { "FendaPrincipe",  { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more treble", "treble", 3000, 300 } } },
        { "Voz30",     { { "more", "volume", 300, 0 }, { "more", "normal", 300, 0, { { "channel", 0.0f } } }, { "more bass", "bass", 100, 700 }, { "more treble", "treble", 3000, 300 }, { "less treble", "cut", 300, 3000 } } },
        { "SemIgual30",   { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more treble", "treble", 3000, 300 }, { "less treble", "cut", 300, 3000 }, { "more", "master", 300, 0 },
                        { "more", "volume2", 300, 0, { { "first", 0.0f } } }, { "more bass", "tone", 100, 3000, { { "first", 0.0f } } } } },
        { "Altivo103",      { { "more", "normal", 300, 0, { { "input", 0.0f } } }, { "more", "brill", 300, 0, { { "input", 2.0f } } }, { "more", "master", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 },
                        { "more treble", "treble", 3000, 300 }, { "more treble", "presence", 3000, 300 } } },
        { "AmparoB15",      { { "more", "volume1", 300, 0 }, { "more bass", "bass1", 100, 700 }, { "more treble", "treble1", 3000, 300 }, { "more", "volume2", 300, 0, { { "input", 2.0f } } },
                        { "more bass", "bass2", 100, 700, { { "input", 2.0f } } }, { "more treble", "treble2", 3000, 300, { { "input", 2.0f } } } } },
        { "AmparoSVT",      { { "more", "volume1", 300, 0 }, { "more bass", "bass1", 60, 700 }, { "more middle", "middle", 800, 100 }, { "more treble", "treble1", 3000, 300 }, { "more", "volume2", 300, 0, { { "input", 3.0f } } },
                        { "more bass", "bass2", 60, 700, { { "input", 3.0f } } }, { "more treble", "treble2", 3000, 300, { { "input", 3.0f } } } } },
        { "Laranja120",     { { "more", "gain", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more treble", "treble", 3000, 300 }, { "more treble", "drive", 3000, 300 }, { "less bass", "fac", 700, 100 } } },
        { "BancoDuplo",     { { "more", "red_gain", 300, 0 }, { "more", "red_master", 300, 0 }, { "more bass", "red_bass", 100, 700 }, { "more middle", "red_mid", 700, 100 }, { "more treble", "red_treble", 3000, 300 },
                        { "more treble", "red_presence", 3000, 300 }, { "more", "orange_gain", 300, 0, { { "red", 0.0f } } }, { "more", "orange_master", 300, 0, { { "red", 0.0f } } },
                        { "more bass", "orange_bass", 100, 700, { { "red", 0.0f } } }, { "more middle", "orange_mid", 700, 100, { { "red", 0.0f } } }, { "more treble", "orange_treble", 3000, 300, { { "red", 0.0f } } },
                        { "more treble", "orange_presence", 3000, 300, { { "red", 0.0f } } } } },
        { "Solnado100",     { { "more", "overdrive", 300, 0 }, { "more", "overdrive_master", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 },
                        { "more treble", "treble", 3000, 300 }, { "more treble", "presence", 3000, 300 }, { "more", "normal", 300, 0, { { "lead", 0.0f } } },
                        { "more", "normal_master", 300, 0, { { "lead", 0.0f } } } } },
        { "Ervilha5150",    { { "more", "lead", 300, 0 }, { "more", "lead_post", 300, 0 }, { "more bass", "low", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "high", 3000, 300 },
                        { "more treble", "presence", 3000, 300 }, { "more bass", "resonance", 100, 700 }, { "more", "rhythm", 300, 0, { { "lead_channel", 0.0f } } },
                        { "more", "rhythm_post", 300, 0, { { "lead_channel", 0.0f } } } } },
        { "Helena5150",    { { "more", "gain1", 300, 0, { { "channel", 0.0f } } }, { "more", "volume1", 300, 0, { { "channel", 0.0f } } }, { "more bass", "low1", 100, 700, { { "channel", 0.0f } } },
                        { "more middle", "middle1", 700, 100, { { "channel", 0.0f } } }, { "more treble", "high1", 3000, 300, { { "channel", 0.0f } } },
                        { "more treble", "presence1", 3000, 300, { { "channel", 0.0f } } }, { "more", "gain2", 300, 0, { { "channel", 1.0f } } },
                        { "more", "volume2", 300, 0, { { "channel", 1.0f } } }, { "more bass", "low2", 100, 700, { { "channel", 1.0f } } },
                        { "more middle", "middle2", 700, 100, { { "channel", 1.0f } } }, { "more treble", "high2", 3000, 300, { { "channel", 1.0f } } },
                        { "more treble", "presence2", 3000, 300, { { "channel", 1.0f } } }, { "more", "gain3", 300, 0, { { "channel", 2.0f } } },
                        { "more", "volume3", 300, 0, { { "channel", 2.0f } } }, { "more bass", "low3", 100, 700, { { "channel", 2.0f } } },
                        { "more middle", "middle3", 700, 100, { { "channel", 2.0f } } }, { "more treble", "high3", 3000, 300, { { "channel", 2.0f } } },
                        { "more treble", "presence3", 3000, 300, { { "channel", 2.0f } } } } },
        { "MarechalJVM",   { { "more", "gain1", 300, 0, { { "channel", 0.0f }, { "mode1", 1.0f } } },
                             { "more", "volume1", 300, 0, { { "channel", 0.0f }, { "mode1", 1.0f } } },
                             { "more bass", "bass1", 100, 700, { { "channel", 0.0f }, { "mode1", 1.0f } } },
                             { "more middle", "middle1", 700, 100, { { "channel", 0.0f }, { "mode1", 1.0f } } },
                             { "more treble", "treble1", 3000, 300, { { "channel", 0.0f }, { "mode1", 1.0f } } },
                             { "more", "gain2", 300, 0, { { "channel", 1.0f } } },
                             { "more", "volume2", 300, 0, { { "channel", 1.0f } } },
                             { "more bass", "bass2", 100, 700, { { "channel", 1.0f } } },
                             { "more middle", "middle2", 700, 100, { { "channel", 1.0f } } },
                             { "more treble", "treble2", 3000, 300, { { "channel", 1.0f } } },
                             { "more", "gain3", 300, 0, { { "channel", 2.0f } } },
                             { "more", "volume3", 300, 0, { { "channel", 2.0f } } },
                             { "more bass", "bass3", 100, 700, { { "channel", 2.0f } } },
                             { "more middle", "middle3", 700, 100, { { "channel", 2.0f } } },
                             { "more treble", "treble3", 3000, 300, { { "channel", 2.0f } } },
                             { "more", "gain4", 300, 0, { { "channel", 3.0f } } },
                             { "more", "volume4", 300, 0, { { "channel", 3.0f } } },
                             { "more bass", "bass4", 100, 700, { { "channel", 3.0f } } },
                             { "more middle", "middle4", 700, 100, { { "channel", 3.0f } } },
                             { "more treble", "treble4", 3000, 300, { { "channel", 3.0f } } },
                             { "more", "master1", 300, 0 },
                             { "more", "master2", 300, 0, { { "second", 1.0f } } },
                             { "more treble", "presence", 4000, 500 },
                             { "more bass", "resonance", 100, 700 } } },
        { "GasoleoVH4",    { { "more", "gain1", 300, 0, { { "channel", 0.0f } } }, { "more", "volume1", 300, 0, { { "channel", 0.0f } } }, { "more bass", "bass1", 100, 700, { { "channel", 0.0f } } },
                        { "more middle", "middle1", 700, 100, { { "channel", 0.0f } } }, { "more treble", "treble1", 3000, 300, { { "channel", 0.0f } } }, { "more", "gain2", 300, 0, { { "channel", 1.0f } } },
                        { "more", "volume2", 300, 0, { { "channel", 1.0f } } }, { "more bass", "bass2", 100, 700, { { "channel", 1.0f } } }, { "more middle", "middle2", 700, 100, { { "channel", 1.0f } } },
                        { "more treble", "treble2", 3000, 300, { { "channel", 1.0f } } }, { "more", "gain3", 300, 0, { { "channel", 2.0f } } }, { "more", "volume3", 300, 0, { { "channel", 2.0f } } },
                        { "more bass", "bass3", 100, 700, { { "channel", 2.0f } } }, { "more middle", "middle3", 700, 100, { { "channel", 2.0f } } }, { "more treble", "treble3", 3000, 300, { { "channel", 2.0f } } },
                        { "more", "gain4", 300, 0, { { "channel", 3.0f } } }, { "more", "volume4", 300, 0, { { "channel", 3.0f } } }, { "more bass", "bass4", 100, 700, { { "channel", 3.0f } } },
                        { "more middle", "middle4", 700, 100, { { "channel", 3.0f } } }, { "more treble", "treble4", 3000, 300, { { "channel", 3.0f } } }, { "more", "master", 300, 0 },
                        { "more treble", "presence", 3000, 300 }, { "more bass", "deep", 100, 700 } } },
        { "Banco2C",    { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700, { { "lead", 0.0f } } }, { "more", "middle", 300, 0, { { "lead", 0.0f } } }, { "more treble", "treble", 3000, 300, { { "lead", 0.0f } } }, { "more", "master", 300, 0 },
                        { "more", "lead_drive", 300, 0 }, { "more", "lead_master", 300, 0 }, { "more treble", "presence", 3000, 300 }, { "more at 80 Hz", "eq80", 80, 750, { { "lead", 0.0f } } },
                        { "more at 240 Hz", "eq240", 240, 2200, { { "lead", 0.0f } } }, { "more at 750 Hz", "eq750", 750, 80, { { "lead", 0.0f } } }, { "more at 2200 Hz", "eq2200", 2200, 240, { { "lead", 0.0f } } }, { "more at 6600 Hz", "eq6600", 6600, 240, { { "lead", 0.0f } } } } },
        { "IdaMP1", { { "more", "od1", 300, 0, { { "voicing", 1.0f } } }, { "more", "od2", 300, 0, { { "voicing", 1.0f } } }, { "more", "master", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "mid", 600, 100 },
                      { "more treble", "treble", 2400, 300 }, { "more treble", "presence", 5000, 300 }, { "more", "output", 300, 0 }, { "more treble", "power_presence", 3000, 300 } } },
        { "Angulo530", { { "more", "clean_gain", 300, 0, { { "sound", 0.0f } } }, { "more bass", "clean_bass", 100, 700, { { "sound", 0.0f } } }, { "more", "clean_middle", 500, 0, { { "sound", 0.0f }, { "clean_treble", 20.0f } } }, { "more treble", "clean_treble", 3000, 300, { { "sound", 0.0f } } },
                         { "more", "clean_volume", 300, 0, { { "sound", 0.0f } } }, { "more", "lead_gain", 300, 0, { { "sound", 2.0f } } }, { "more bass", "lead_bass", 100, 700, { { "sound", 2.0f } } }, { "more", "lead_middle", 500, 0, { { "sound", 2.0f } } },
                         { "more treble", "lead_treble", 3000, 300, { { "sound", 2.0f } } }, { "more treble", "post_treble", 3000, 300, { { "sound", 2.0f } } }, { "more", "lead_volume", 300, 0, { { "sound", 2.0f } } }, { "more", "output", 300, 0 },
                         { "more treble", "power_presence", 3000, 300, { { "sound", 0.0f } } } } },
        { "BancoIII",      { { "more", "volume", 300, 0, { { "lead", 0.0f }, { "equalizer", 0.0f } } },
                             { "more", "master", 300, 0, { { "lead", 0.0f }, { "equalizer", 0.0f } } },
                             { "more bass", "bass", 100, 700, { { "lead", 0.0f }, { "equalizer", 0.0f } } },
                             { "more", "middle", 300, 0, { { "lead", 0.0f }, { "equalizer", 0.0f } } },
                             { "more treble", "treble", 3000, 300, { { "lead", 0.0f }, { "equalizer", 0.0f } } },
                             { "more treble", "presence", 4000, 500, { { "lead", 0.0f }, { "equalizer", 0.0f } } },
                             { "more", "lead_drive", 300, 0, { { "lead", 1.0f }, { "equalizer", 0.0f } } },
                             { "more", "lead_master", 300, 0, { { "lead", 1.0f }, { "equalizer", 0.0f } } },
                             { "more", "eq80", 80, 0, { { "lead", 0.0f }, { "equalizer", 1.0f } } },
                             { "more", "eq240", 240, 0, { { "lead", 0.0f }, { "equalizer", 1.0f } } },
                             { "more", "eq750", 750, 0, { { "lead", 0.0f }, { "equalizer", 1.0f } } },
                             { "more", "eq2200", 2200, 0, { { "lead", 0.0f }, { "equalizer", 1.0f } } },
                             { "more", "eq6600", 6600, 0, { { "lead", 0.0f }, { "equalizer", 1.0f } } } } },
        { "BancoIV",       { { "more", "gain1", 300, 0, { { "mode", 0.0f }, { "equalizer", 0.0f } } },
                             { "more", "master1", 300, 0, { { "mode", 0.0f }, { "equalizer", 0.0f } } },
                             { "more bass", "bass", 100, 700, { { "mode", 0.0f }, { "equalizer", 0.0f } } },
                             { "more", "middle", 300, 0, { { "mode", 0.0f }, { "equalizer", 0.0f } } },
                             { "more treble", "treble1", 3000, 300, { { "mode", 0.0f }, { "equalizer", 0.0f } } },
                             { "more treble", "presence1", 4000, 500, { { "mode", 0.0f }, { "equalizer", 0.0f } } },
                             { "more", "gain2", 300, 0, { { "mode", 1.0f }, { "equalizer", 0.0f } } },
                             { "more", "master2", 300, 0, { { "mode", 1.0f }, { "equalizer", 0.0f }, { "gain2", 20.0f } } },
                             { "more bass", "bass", 100, 700, { { "mode", 1.0f }, { "equalizer", 0.0f }, { "gain2", 20.0f } } },
                             { "more", "middle", 300, 0, { { "mode", 1.0f }, { "equalizer", 0.0f }, { "gain2", 20.0f } } },
                             { "more treble", "treble2", 3000, 300, { { "mode", 1.0f }, { "equalizer", 0.0f }, { "gain2", 20.0f } } },
                             { "more treble", "presence2", 4000, 500, { { "shift2", 1.0f }, { "mode", 1.0f }, { "equalizer", 0.0f }, { "gain2", 20.0f } } },
                             { "more", "lead_gain", 300, 0, { { "mode", 2.0f }, { "equalizer", 0.0f } } },
                             { "more", "master3", 300, 0, { { "mode", 2.0f }, { "equalizer", 0.0f }, { "lead_gain", 10.0f }, { "lead_drive", 10.0f } } },
                             { "more bass", "lead_bass", 100, 700, { { "mode", 2.0f }, { "equalizer", 0.0f }, { "lead_gain", 10.0f }, { "lead_drive", 10.0f } } },
                             { "more", "lead_middle", 300, 0, { { "mode", 2.0f }, { "equalizer", 0.0f }, { "lead_gain", 10.0f }, { "lead_drive", 10.0f } } },
                             { "more treble", "lead_treble", 3000, 300, { { "mode", 2.0f }, { "equalizer", 0.0f }, { "lead_gain", 10.0f }, { "lead_drive", 10.0f } } },
                             { "more treble", "presence3", 4000, 500, { { "mode", 2.0f }, { "equalizer", 0.0f }, { "lead_gain", 10.0f }, { "lead_drive", 10.0f } } },
                             { "more", "lead_drive", 300, 0, { { "mode", 2.0f }, { "equalizer", 0.0f } } },
                             { "more", "level", 300, 0, { { "mode", 0.0f }, { "equalizer", 0.0f } } },
                             { "more", "eq80", 80, 0, { { "mode", 0.0f }, { "equalizer", 1.0f } } },
                             { "more", "eq240", 240, 0, { { "mode", 0.0f }, { "equalizer", 1.0f } } },
                             { "more", "eq750", 750, 0, { { "mode", 0.0f }, { "equalizer", 1.0f } } },
                             { "more", "eq2200", 2200, 0, { { "mode", 0.0f }, { "equalizer", 1.0f } } },
                             { "more", "eq6600", 6600, 0, { { "mode", 0.0f }, { "equalizer", 1.0f } } } } },
        { "BancoV",        { { "more", "gain1", 300, 0, { { "channel", 0.0f } } },
                             { "more", "master1", 300, 0, { { "channel", 0.0f } } },
                             { "more bass", "bass1", 100, 700, { { "channel", 0.0f } } },
                             { "more middle", "middle1", 700, 100, { { "channel", 0.0f } } },
                             { "more treble", "treble1", 3000, 300, { { "channel", 0.0f } } },
                             { "more treble", "presence1", 4000, 500, { { "channel", 0.0f } } },
                             { "more", "gain2", 300, 0, { { "channel", 1.0f } } },
                             { "more", "master2", 300, 0, { { "channel", 1.0f }, { "gain2", 20.0f } } },
                             { "more bass", "bass2", 100, 700, { { "channel", 1.0f }, { "gain2", 20.0f } } },
                             { "more", "middle2", 300, 0, { { "channel", 1.0f }, { "gain2", 5.0f } } },
                             { "more treble", "treble2", 3000, 300, { { "channel", 1.0f }, { "gain2", 20.0f } } },
                             { "more treble", "presence2", 4000, 500, { { "channel", 1.0f }, { "gain2", 20.0f } } },
                             { "more", "gain3", 300, 0, { { "channel", 2.0f }, { "eq3", 0.0f } } },
                             { "more", "master3", 300, 0, { { "channel", 2.0f }, { "eq3", 0.0f }, { "gain3", 0.0f } } },
                             { "more bass", "bass3", 100, 700, { { "channel", 2.0f }, { "eq3", 0.0f }, { "gain3", 0.0f } } },
                             { "more", "middle3", 300, 0, { { "channel", 2.0f }, { "eq3", 0.0f }, { "gain3", 0.0f } } },
                             { "more", "treble3", 700, 0, { { "channel", 2.0f }, { "eq3", 0.0f }, { "gain3", 0.0f } } },
                             { "more treble", "presence3", 4000, 500, { { "channel", 2.0f }, { "eq3", 0.0f }, { "gain3", 0.0f } } },
                             { "more", "eq80", 80, 0, { { "channel", 0.0f }, { "eq1", 1.0f }, { "curve1", 0.0f } } },
                             { "more", "eq240", 240, 0, { { "channel", 0.0f }, { "eq1", 1.0f }, { "curve1", 0.0f } } },
                             { "more", "eq750", 750, 0, { { "channel", 0.0f }, { "eq1", 1.0f }, { "curve1", 0.0f } } },
                             { "more", "eq2200", 2200, 0, { { "channel", 0.0f }, { "eq1", 1.0f }, { "curve1", 0.0f } } },
                             { "more", "eq6600", 6600, 0, { { "channel", 0.0f }, { "eq1", 1.0f }, { "curve1", 0.0f } } } } },
        { "BancoQuadruplo", { { "more", "volume1", 300, 0, { { "mode", 0.0f } } }, { "more bass", "bass1", 100, 700, { { "mode", 0.0f } } }, { "more", "middle1", 300, 0, { { "mode", 0.0f } } }, { "more treble", "treble1", 3000, 300, { { "mode", 0.0f } } }, { "more", "master1", 300, 0, { { "mode", 0.0f } } },
                        { "more", "lead_drive1", 300, 0, { { "mode", 2.0f } } }, { "more", "lead_master1", 300, 0, { { "mode", 2.0f } } }, { "more at 80 Hz", "eq80_1", 80, 750, { { "mode", 0.0f }, { "equalizer1", 0.0f } } }, { "more at 750 Hz", "eq750_1", 750, 80, { { "mode", 0.0f }, { "equalizer1", 0.0f } } }, { "more at 6600 Hz", "eq6600_1", 6600, 240, { { "mode", 0.0f }, { "equalizer1", 0.0f } } },
                        { "more", "volume2", 300, 0, { { "mode", 1.0f } } }, { "more bass", "bass2", 100, 700, { { "mode", 1.0f } } }, { "more treble", "treble2", 3000, 300, { { "mode", 1.0f } } }, { "more", "master2", 300, 0, { { "mode", 1.0f } } }, { "more", "lead_drive2", 300, 0, { { "mode", 3.0f } } }, { "more", "lead_master2", 300, 0, { { "mode", 3.0f } } },
                        { "more at 240 Hz", "eq240_2", 240, 2200, { { "mode", 1.0f } } }, { "more at 2200 Hz", "eq2200_2", 2200, 240, { { "mode", 1.0f } } }, { "more", "output", 300, 0, { { "mode", 0.0f } } }, { "more treble", "presence", 3000, 300, { { "mode", 0.0f } } } } },
        { "BancoEstrelado",  { { "more", "gain1", 300, 0, { { "second", 0.0f } } }, { "more", "master1", 300, 0, { { "second", 0.0f } } }, { "more bass", "bass1", 100, 700, { { "second", 0.0f } } },
                        { "more middle", "middle1", 700, 100, { { "second", 0.0f } } }, { "more treble", "treble1", 3000, 300, { { "second", 0.0f } } },
                        { "more treble", "presence1", 3000, 300, { { "second", 0.0f } } }, { "more", "gain2", 300, 0, { { "second", 1.0f } } },
                        { "more", "master2", 300, 0, { { "second", 1.0f } } }, { "more bass", "bass2", 100, 700, { { "second", 1.0f } } },
                        { "more middle", "middle2", 700, 100, { { "second", 1.0f } } }, { "more treble", "treble2", 3000, 300, { { "second", 1.0f } } },
                        { "more treble", "presence2", 3000, 300, { { "second", 1.0f } } }, { "more", "drive", 300, 0, { { "second", 1.0f } } } } },
        { "Feiticeiro002",   { { "more", "volume", 300, 0 }, { "more", "level", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more", "middle", 300, 0 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "high", 3000, 300 }, { "more bass", "low", 100, 700 } } },
        { "FritoBE100",    { { "more", "gain", 300, 0 }, { "more", "master", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 },
                        { "more treble", "presence", 3000, 300 }, { "more", "clean_volume", 300, 0, { { "channel", 0.0f } } }, { "more bass", "clean_bass", 100, 700, { { "channel", 0.0f } } },
                        { "more treble", "clean_treble", 3000, 300, { { "channel", 0.0f } } } } },
        { "BomSilva",    { { "more", "volume", 300, 0, { { "lead", 0.0f } } }, { "more bass", "bass", 100, 700, { { "lead", 0.0f } } }, { "more treble", "treble", 3000, 300, { { "lead", 0.0f } } },
                        { "more", "gain", 300, 0 }, { "more", "lead_volume", 300, 0 }, { "more bass", "lead_bass", 100, 700 }, { "more middle", "lead_middle", 700, 100 },
                        { "more treble", "lead_treble", 3000, 300 }, { "more", "master", 300, 0 }, { "more treble", "presence", 3000, 300 } } },
        { "Lesma147",         { { "more", "volume", 300, 0 } } },
        { "SolBeta",     { { "more", "a_drive", 300, 0 }, { "more bass", "a_bass", 100, 700 }, { "more middle", "a_middle", 700, 100 }, { "more treble", "a_treble", 3000, 300 }, { "more", "a_level", 300, 0 }, { "more", "master", 300, 0 },
                        { "more", "b_drive", 300, 0, { { "input", 2.0f } } }, { "more bass", "b_bass", 100, 700, { { "input", 2.0f } } }, { "more middle", "b_middle", 700, 100, { { "input", 2.0f } } },
                        { "more treble", "b_treble", 3000, 300, { { "input", 2.0f } } }, { "more", "b_level", 300, 0, { { "input", 2.0f } } } } },
        { "OrlandoJC120",     { { "more", "volume", 300, 0 }, { "more bass", "bass", 100, 700 }, { "more middle", "middle", 700, 100 }, { "more treble", "treble", 3000, 300 }, { "more", "distortion", 300, 0 },
                        { "more", "normal_volume", 300, 0, { { "effect_channel", 0.0f } } }, { "more bass", "normal_bass", 100, 700, { { "effect_channel", 0.0f } } },
                        { "more middle", "normal_middle", 700, 100, { { "effect_channel", 0.0f } } }, { "more treble", "normal_treble", 3000, 300, { { "effect_channel", 0.0f } } } } } };

    constexpr auto rate = 48000.0;
    Settings dry;
    for (const auto* reverb : { "reverb", "reverb1", "reverb2", "reverb3", "reverb_return" })
        if (t.subject.loudest.contains (reverb))
            dry[reverb] = 0.0f;

    for (const auto& d : all.at (t.name))
    {
        const auto level = [&] (float position, double hz)
        {
            auto audio = sine (rate, 1, 0.4, hz, -60.0);
            Rig (t.subject.id, rate, 1, 256, with (with (dry, d.around), { { d.id, position } })).run (audio);
            return analyse (audio, rate, hz, 0.2).levelDb;
        };
        const auto tilt = [&] (float position) { return level (position, d.hertz) - (d.against > 0.0 ? level (position, d.against) : 0.0); };
        const juce::String knob (d.id);
        const auto steps = knob == "tone" && t.name == "SemIgual30" ? 5.0f : t.name == "Feiticeiro002" && (knob == "high" || knob == "low") ? 6.0f : knob == "fac" ? 5.0f : 0.0f;      // of a rotary switch
        const auto onlyEnds = (t.name == "Altivo103" && knob == "presence")                 // a pot 45 times larger than what it shorts
                              || (t.name == "MarechalMajor" && knob == "bass");             // its feedback evens out most of it
        const auto top = steps > 0.0f ? steps : onlyEnds ? 100.0f : 90.0f, bottom = steps > 0.0f || onlyEnds ? 0.0f : 10.0f;
        const auto change = tilt (top) - tilt (bottom);
        check (change > 2.0, juce::String (d.id) + " of " + t.name + " turned up gives " + d.what + ": " + juce::String (change, 1) + " dB");
    }
}

void ampChecks (const AmpTest& t, double rate)
{
    const auto& s = t.subject;

    robustness (s.id, rate, s.loudest);

    if (t.name == "Banco2C")          // with this and Volume both high it oscillates at about 20 Hz, like its drawing in SPICE. It must survive that
        robustness (s.id, rate, with (s.loudest, { { "lead_drive", 100.0f } }));

    if (t.name == "Lesma147")
        robustness (s.id, rate, with (s.loudest, { { "stereo", 1.0f }, { "fast", 1.0f } }));

    if (t.name == "OrlandoJC120")
        for (const auto effect : { 0.0f, 2.0f })
        {
            robustness (s.id, rate, with (s.loudest, { { "effect", effect } }));
            silence (s.id, rate, with (s.loudest, { { "effect", effect } }));
        }

    silence (s.id, rate, s.loudest);
    blockSizeIndependence (s.id, rate, s.typical, 1.0e-6);
    separateSides (s, rate);
    delay (s, rate);
    turningKnobs (s, rate);

    for (const auto& [hz, limit] : s.aliasing)
    {
        const auto db = spectrum (s.id, rate, hz, -12.0, t.driven, 1, 4.0).restDb;      // before that the supply still moves
        std::cout << t.name << ": aliasing of " << hz << " Hz " << juce::String (db, 1) << " dB" << at (rate) << std::endl;
        check (db < limit, "aliasing of " + juce::String (hz) + " Hz: " + juce::String (db, 1) + " dB" + at (rate));
    }

    // A switch changes the sound, and is quiet itself.
    for (const auto& [id, value, around, clickLimit, hertz] : t.switches)
    {
        const auto dry = sine (rate, 1, 0.5, hertz, -30.0);
        const auto settings = with (s.typical, around);
        auto before = dry, after = dry;
        Rig (s.id, rate, 1, 128, settings).run (before);
        Rig (s.id, rate, 1, 128, with (settings, { { id, value } })).run (after);
        const auto difference = toDb (maxDifference (before, after) / before.getMagnitude (0, before.getNumSamples()));
        check (difference > -40.0, id + " of " + t.name + " does something: " + juce::String (difference, 1) + " dB" + at (rate));

        Rig rig (s.id, rate, 1, 64, settings);
        Buffer audio (1, (int) rate);
        audio.clear();
        const auto half = (int) rate / 2 / 64 * 64;
        rig.run (audio, 0, half);
        rig.apply ({ { id, value } });
        rig.run (audio, half);
        const auto click = toDb (audio.getMagnitude (0, audio.getNumSamples()));
        std::cout << t.name << ": click of " << id << " " << juce::String (click, 1) << " dB" << at (rate) << std::endl;
        check (click < clickLimit, "no click from " + id + " of " + t.name + ": " + juce::String (click, 1) + " dB" + at (rate));
    }

    if (t.name == "Marechal2203")
    {
        // The other input has no first tube, so it is much quieter.
        auto high = sine (rate, 1, 0.5, 220.0, -30.0), low = high;
        Rig (s.id, rate, 1, 128, { { "gain", 30.0f }, { "master", 20.0f } }).run (high);
        Rig (s.id, rate, 1, 128, { { "gain", 30.0f }, { "master", 20.0f }, { "low", 1.0f } }).run (low);
        const auto difference = analyse (high, rate, 220.0, 0.2).levelDb - analyse (low, rate, 220.0, 0.2).levelDb;
        check (difference > 15.0 && difference < 45.0, "the low input is quieter by " + juce::String (difference, 1) + " dB" + at (rate));
    }
}
}

std::vector<TestGroup> ampCircuitTests()
{
    std::vector<TestGroup> groups { { "Tubes", {}, tubes }, { "Springs", {}, springs }, { "Tremolos", {}, tremolos }, { "Two speakers", {}, twoSpeakers } };

    for (const auto& t : ampsToTest())
    {
        groups.push_back ({ t.name, { 44100.0, 48000.0, 96000.0, 192000.0 }, [&t] (double rate) { ampChecks (t, rate); } });
        groups.push_back ({ t.name + " circuit", {}, [&t] (double rate) { t.circuit (rate); directions (t); } });
        groups.push_back ({ t.name + " cost", {}, [&t] (double) { processingCost (t.subject.id, t.name, t.subject.typical, t.subject.costLimit); } });
    }

    return groups;
}
