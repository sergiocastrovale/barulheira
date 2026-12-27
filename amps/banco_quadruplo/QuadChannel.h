#pragma once

#include "core/dsp/PowerAmp.h"

namespace barulheira::dsp
{
/** One of the two channels of a Mesa/Boogie Quad Preamp, from the guitar to the output of its equalizer, after Mesa's own
    drawings (docs/amps/banco_quadruplo.md).

    Two tubes with tone controls and Volume, then straight to a third one, or first through Lead Drive and two more tubes. Behind it
    Master, Lead Master and the equalizer with its transistors. Both channels are the same circuit with other values.
    It is cut in front of the grids, and in front of the transistors. Not in front of the first tube of the lead circuit: with Lead
    Drive up nothing stands between its grid and the plate before it, and calculated one after the other they would oscillate.
*/
class QuadChannel
{
public:
    using Pair = circuit::Pair;

    /** When the equalizer is on, as its switch on the front says. */
    enum Equalizer { inRhythm, off, inLead };

    /** Knobs from 0 to 1. The sliders of the equalizer do nothing at 0.5. */
    struct Controls
    {
        double volume, treble, bass, middle, master, leadDrive, leadMaster;
        std::array<double, 5> sliders;
        bool bright, trebleShift, bassShift, deep, leadBright;
        int equalizer;
    };

    /** What differs between the channels. Ohms and farads. */
    struct Parts
    {
        double trebleShift;                             // the capacitor that Treble Shift adds
        bool shiftsOnlyLead;                            // Treble Shift does nothing in the rhythm mode
        double driveBypass, driveToGround;              // at the first tube of the lead circuit, and at the grid behind it
        double boostCathode, boostBypass, boostToGround;
        double rhythmLoad, rhythmBright;                // from the rhythm path to ground, and a second capacitor past its 3.3 megohms
        double thirdGrid, thirdBypass;
        double thirdLoad, masterSeries;                 // behind the third tube, before Master
    };

    static const Parts first, second;

    explicit QuadChannel (const Parts&);

    /** Works out the resting voltages. Slow. */
    void prepare (double sampleRate, const Controls&, bool lead);
    void reset (const Controls&, bool lead);
    void setControls (const Controls&, bool lead);

    /** Volts from the guitar in, volts of the equalizer out. */
    Pair process (Pair);

    template <typename Function>
    void forAll (Function&& f)                          { f (input); f (middle); f (boost); f (third); f (equalizer); }

private:
    using Triode = circuit::Triode;
    using TriodeGrid = circuit::TriodeGrid;

    void draw();
    void drawLead();
    void drawEqualizer();
    void change (const Controls&, bool lead);
    void setLead (double share);
    void setTolerance (double);

    const Parts parts;
    const circuit::NextGrid intoThird;

    circuit::MultiSection<8, 4, 1, Triode, TriodeGrid> input;           // first tube, tone controls, Volume
    circuit::MultiSection<7, 4, 4, Triode, Triode, TriodeGrid> middle;  // second tube, Lead Drive, first tube of the lead circuit
    circuit::MultiSection<9, 5, 3, Triode, TriodeGrid> boost;           // the other one, and where the ways meet
    circuit::MultiSection<3, 2, 3, Triode> third;                       // Master, Lead Master
    circuit::MultiSection<10, 1, 1> equalizer;

    int trebleTop = 0, trebleBottom = 0, bassOhms = 0, middleOhms = 0, volumeTop = 0, volumeBottom = 0, brightSwitch = 0, trebleShift = 0, bassShift = 0;
    int leadInput = 0, rhythmLoad = 0, driveTop = 0, driveBottom = 0, leadBright = 0, leadOutput = 0, rhythmOutput = 0;
    int masterTop = 0, masterBottom = 0, leadMaster = 0, equalizerSwitch = 0;
    std::array<int, 5> sliderUp {}, sliderDown {};
    double leadMasterOhms = 0.0;

    /** The optocouplers need a moment: 0 is the rhythm mode, 1 the lead mode. */
    double share = 0.0, wantedShare = 0.0, shareStep = 0.0;
    int untilShare = 0;

    /** What the sections know of each other, one step late: the cathode and the plate of the tube behind a cut. */
    struct Tube { Pair cathode, plate; };
    struct Memory { Tube middle, boost, third; };
    Memory now {}, resting {};
};
}
