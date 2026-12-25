#pragma once

#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <vector>

/** Not in the namespace of the plugin: the program is not compiled a second time for newer processors, see core/Fast.h. For the same
    reason nothing here is inline. */
namespace nuvens
{
/** A Mutable Instruments Clouds: its input and output stages, its converters, and the program that runs in it.

    The program is the maker's own, in firmware/. It works in blocks of 32 samples at 32 kHz and 16 bits, and so does it here.
    Everything around it follows the maker's drawing and the data sheet of the converter, a WM8731.
*/
class Module
{
public:
    enum Mode { granular, stretch, looping, spectral };
    enum Quality { stereo, mono, cassette, monoCassette };              // 1, 2, 4 and 8 seconds of memory

    /** Knobs 0...1. guitarLevel: with a box between the guitar and the module that makes it 12 dB louder, and softer again behind it. */
    struct Controls
    {
        double position, size, pitch, gain, density, texture, blend, spread, feedback, reverb;
        bool freeze;
        Mode mode;
        Quality quality;
        bool guitarLevel;
        double wander;                                  // how far a random voltage in the socket POS moves Position, to both sides
    };

    static constexpr double moduleRate = 32000.0;
    static constexpr int blockSize = 32;

    Module();
    ~Module();

    void prepare (double sampleRate, const Controls&);
    void reset (const Controls&);
    void setControls (const Controls&);

    /** Whatever is plugged into TRIG sends a pulse with the next sample. */
    void trigger();

    /** Volts. Without a right side both inputs get the left one, as in the module. */
    void process (double& left, double* right);

    /** Samples that the sound comes later, also where the knob Blend leaves it clean. */
    int getDelay() const;

    /** What the four lamps show, 0...1, one after the other. Of the input, or of the output while it is frozen. */
    float getMeter() const;

    /** Semitones for a position of the knob Pitch, which rests at the useful intervals. */
    static double semitones (double knob);

    /** What the knob In Gain does to the voltage at the input. */
    static double amplification (double knob);

    /** The program alone: left and right in turn, 16 bits. */
    void run (const std::array<short, 2 * blockSize>& in, std::array<short, 2 * blockSize>& out, bool isTriggered);

private:
    struct Program;

    void convertBlock();

    std::unique_ptr<Program> program;
    Controls controls {};
    double ratio = 1.5;                                 // samples of the DAW for one of the module
    double gain = 0.0;                                  // from volts to the numbers of the converter, on its way to the knob
    std::array<double, 2> restIn {}, restOut {};        // what the capacitors hold back
    int delay = 0;
    long long pulse = -1;                               // when a trigger came that the program has not seen yet
    std::atomic<float> meter { 0.0f };

    // The latest samples, before and after the program. Their lengths are powers of two.
    std::vector<std::array<double, 2>> heard, made;
    long long now = 0, converted = 0;                   // samples since the start: of the DAW, and of the module

    std::uint32_t noise = 1;                            // what makes the random voltage
    double voltage = 0.0;                               // between -1 and 1, a new one every few blocks
    int untilNext = 0;
};
}
