"""The reference for the pedal Nuvens: the program of the Mutable Instruments Clouds, from its maker's own pages.

    python3 nuvens.py <empty folder>

Gets the version of April 2019, which is the one that was sold. A cleanup of 2023 took a line out of window.h that the mode Stretch cannot
do without. One line is changed, like in ours: a shift by 32 gives 0 on the processor of the module, and anything at all on others.
"""
import pathlib
import subprocess
import sys
import wave

HERE = pathlib.Path(__file__).parent
SOURCES = {"eurorack": ("https://github.com/pichenettes/eurorack.git", "2a468734bdd53bea0f25165bf34d92a4c571db13"),
           "stmlib": ("https://github.com/pichenettes/stmlib.git", "fd5a4203acf7741f8e13bd4c067ac465bfd1bf25")}
CODE = ["stmlib/dsp/atan.cc", "stmlib/dsp/units.cc", "stmlib/utils/random.cc", "clouds/resources.cc"] + [f"clouds/dsp/{name}.cc" for name in (
    "correlator", "mu_law", "granular_processor", "pvoc/frame_transformation", "pvoc/stft", "pvoc/phase_vocoder")]

# Mode, quality, then position, size, pitch, density, texture, blend, spread, feedback, reverb. Blocks of a millisecond: how many, from one
# trigger to the next, when it freezes, when it goes on.
CASES = {
    "grains":   (0, 0, 0.20, 0.60, 0.70, 0.80, 0.85, 0.80, 0.50, 0.40, 0.40, 2000, 250, 1100, 1600),
    "clock":    (0, 1, 0.35, 0.30, 0.25, 0.20, 0.40, 1.00, 0.90, 0.00, 0.20, 2000, 0, 3000, 3000),
    "stretch":  (1, 2, 0.50, 0.50, 0.30, 0.30, 0.55, 1.00, 0.00, 0.30, 0.20, 2000, 300, 1100, 1700),
    "loop":     (2, 3, 0.10, 0.40, 0.75, 0.20, 0.35, 0.70, 0.00, 0.60, 0.30, 2000, 200, 1100, 1700),
    "spectral": (3, 0, 0.30, 0.55, 0.60, 0.70, 0.60, 1.00, 0.00, 0.40, 0.20, 2000, 400, 1300, 1700),
}


def main(folder):
    for name, (address, version) in SOURCES.items():
        if not (folder / name).exists():
            subprocess.run(["git", "clone", "-q", "--filter=blob:none", address, folder / name], check=True)
            subprocess.run(["git", "-C", folder / name, "checkout", "-q", version], check=True)

    correlator = folder / "eurorack/clouds/dsp/correlator.cc"
    line = "destination_bits |= destination[i + 1] >> (32 - offset_bits);"
    code = correlator.read_text()
    if "if (offset_bits" not in code:
        assert code.count(line) == 1
        correlator.write_text(code.replace(line, "if (offset_bits > 0) " + line))

    where = [folder / ("eurorack" if file.startswith("clouds") else "") / file for file in CODE]
    program = folder / "nuvens"
    subprocess.run(["g++", "-std=c++17", "-O2", "-w", "-DTEST", f"-I{folder / 'eurorack'}", f"-I{folder}", HERE / "nuvens.cpp", *where, "-o", program], check=True)

    for name, case in CASES.items():
        raw = folder / f"{name}.raw"
        subprocess.run([program, raw, *map(str, case)], check=True)
        with wave.open(str(HERE / f"nuvens_{name}.wav"), "wb") as out:
            out.setnchannels(2)
            out.setsampwidth(2)
            out.setframerate(32000)
            out.writeframes(raw.read_bytes())


main(pathlib.Path(sys.argv[1]).resolve())
