"""Shared by the scripts that create the SPICE references for the circuit tests.

Each script holds a traced schematic, runs it in ngspice and stores the voltages in
tests/spice/<pedal>_<case>.wav (32-bit float, 192 kHz, 1.0 = 1 volt, channel 1 = input,
channel 2 = output).

    python3 tests/spice/<pedal>.py [--ngspice PATH] [--models full]

--models full uses complete transistor and diode models instead of the ones the plugin uses,
and only prints how much that changes.
"""

import argparse
import math
import struct
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
RATE = 192000

# An operational amplifier: input pair with limited current (slew rate), one dominant pole, output
# held away from the supply by diodes. Pins: plus, minus, out, positive supply, negative supply.
OPAMP = """.subckt {name} p m o vp vn
Bg 0 x I={amps:.6e}*tanh(V(p,m)*{gm:.6e}/{amps:.6e})
Cx x 0 100p
Rx x 0 {leak:.4e}
Dh x h DCL
Vh vp h {room}
Dl l x DCL
Vl l vn {below}
Eo y 0 x 0 1
Ro y o 100
.model DCL D(IS=8e-16)
.ends"""


def opamp(name, bandwidth, slew, room, below=None):
    """bandwidth in Hz, slew in volts per second, room in volts between supply and the clamping diode, below: the same at the lower end."""
    gm = 2 * math.pi * bandwidth * 100e-12
    return OPAMP.format(name=name, amps=slew * 100e-12, gm=gm, leak=2e5 / gm, room=room, below=room if below is None else below)


PLUCK = "{a}*(1-exp(-V(clk)*900))*exp(-V(clk)*{d})*(sin({w}*V(clk))+0.6*sin(2*{w}*V(clk))+0.35*sin(3*{w}*V(clk))+0.2*sin(5*{w}*V(clk)))"


def pluck(hz, volts, decay):
    return "Vclk clk 0 PWL(0 0 10 10)\nBin in 0 V=" + PLUCK.format(a=volts, d=decay, w=2 * math.pi * hz)


def audio_taper(turn, half=0.15):
    """Resistance share of a logarithmic pot, and what it has reached at half a turn. The same curve as dsp::audioTaper()."""
    base = (1 / half - 1) ** 2
    return (base ** turn - 1) / (base - 1)


def s_taper(turn, half=0.15):
    """The same curve as dsp::sTaper()."""
    return 0.5 * audio_taper(2 * turn, half) if turn < 0.5 else 1 - 0.5 * audio_taper(2 - 2 * turn, half)


def ohms(value):
    return f"{max(value, 1.0):.4f}"


def simulate(ngspice, netlist, seconds, method, oversample=8, tolerances="abstol=1e-13 vntol=1e-8", settle=""):
    """netlist needs the nodes "in" and "out". With capacitors of 100 uF and more, rounding alone exceeds the usual tolerances.
    settle: a command that finds the resting point in another way, for circuits with comparators and memory."""
    step = 1 / (RATE * oversample)
    with tempfile.TemporaryDirectory() as folder:
        table = Path(folder) / "out.txt"
        deck = Path(folder) / "deck.cir"
        deck.write_text(f"""{netlist}
.options reltol=1e-5 {tolerances} method={method}
.tran {step!r} {seconds!r} 0 {step!r}
.control
{settle}
run
linearize v(in) v(out)
wrdata {table} v(in) v(out)
.endc
.end
""")
        log = subprocess.run([ngspice, "-b", str(deck)], capture_output=True, text=True)
        # After giving up, ngspice still writes a table, with zeros at the end.
        if not table.exists() or "abort" in log.stdout + log.stderr:
            raise SystemExit(log.stdout[-2000:] + log.stderr[-2000:])
        rows = [[float(v) for v in line.split()] for line in table.read_text().splitlines()]
    return [(r[1], r[3]) for r in rows[::oversample]]


def write_wav(path, frames):
    data = b"".join(struct.pack("<ff", *f) for f in frames)
    fmt = struct.pack("<HHIIHH", 3, 2, RATE, RATE * 8, 8, 32)
    path.write_bytes(b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVEfmt " + struct.pack("<I", 16) + fmt + b"data" + struct.pack("<I", len(data)) + data)


def error_db(a, b):
    signal = sum(y * y for _, y in a)
    return 10 * math.log10(sum((p[1] - q[1]) ** 2 for p, q in zip(a, b)) / signal + 1e-30)


def create(pedal, cases, build, simple, full, method="trap", **options):
    """cases: name -> (seconds, settings). build (models, **settings) returns the netlist."""
    parser = argparse.ArgumentParser()
    parser.add_argument("--ngspice", default="ngspice")
    parser.add_argument("--models", choices=("simple", "full"), default="simple")
    args = parser.parse_args()

    with ThreadPoolExecutor(2 * len(cases)) as pool:
        start = lambda models: {n: pool.submit(simulate, args.ngspice, build(models, **s), t, method, **options) for n, (t, s) in cases.items()}
        jobs, complete = start(simple), start(full) if args.models == "full" else {}

    for name, job in jobs.items():
        frames = job.result()
        note = f", complete device models change it by {error_db(frames, complete[name].result()):.1f} dB" if complete else ""
        print(f"{name:8} {len(frames)} frames, output peak {max(abs(y) for _, y in frames):.3f} V{note}")
        if not complete:
            write_wav(HERE / f"{pedal}_{name}.wav", frames)
