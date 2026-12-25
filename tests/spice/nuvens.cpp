// Runs the program of the Mutable Instruments Clouds as its maker published it, for tests/TimePedalTests.cpp to compare with ours.
// nuvens.py gets it, compiles it with this file, and writes the results.
#include "clouds/dsp/granular_processor.h"
#include "clouds/resources.h"
#include "stmlib/utils/dsp.h"
#include "stmlib/utils/random.h"

#include <cstdio>
#include <cstdlib>

using namespace clouds;

static uint8_t large[118784], small_memory[65536 - 128];
static GranularProcessor processor;

/** Two plucked notes per second. Whole numbers only, so that the test can make the same. */
static int pluck (int n, int period)
{
    const int t = n % 16000, place = std::abs (4 * (t % period) - 2 * period) - period;
    return 12000 * place / period * (16000 - t) / 16000;
}

int main (int argc, char** argv)
{
    if (argc != 17)
        return 1;

    const auto number = [argv] (int i) { return (float) std::atof (argv[i]); };
    const int blocks = std::atoi (argv[13]), triggers = std::atoi (argv[14]), freeze = std::atoi (argv[15]), thaw = std::atoi (argv[16]);

    processor.Init (large, sizeof (large), small_memory, sizeof (small_memory));
    processor.set_playback_mode ((PlaybackMode) std::atoi (argv[2]));
    processor.set_quality (std::atoi (argv[3]));
    processor.Prepare();

    auto* file = std::fopen (argv[1], "wb");

    for (int block = 0; block < blocks; ++block)
    {
        ShortFrame in[32], out[32];
        for (int i = 0; i < 32; ++i)
        {
            in[i].l = (short) pluck (32 * block + i, 291);
            in[i].r = (short) pluck (32 * block + i + 5000, 194);
        }

        // As cv_scaler.cc turns knobs into numbers.
        auto& p = *processor.mutable_parameters();
        p.position = number (4);
        p.size = number (5);
        p.pitch = stmlib::Interpolate (lut_quantized_pitch, number (6), 1024.0f);
        p.density = number (7);
        p.texture = number (8);
        p.dry_wet = number (9) * 1.05f - 0.025f;
        CONSTRAIN (p.dry_wet, 0.0f, 1.0f);
        p.stereo_spread = number (10);
        p.feedback = number (11);
        p.reverb = number (12);
        p.freeze = block >= freeze && block < thaw;
        p.trigger = p.gate = triggers > 0 && block % triggers == triggers - 1;

        processor.Process (in, out, 32);
        processor.Prepare();
        std::fwrite (out, sizeof (out), 1, file);
    }

    std::fclose (file);
    return 0;
}
