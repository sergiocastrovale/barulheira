#!/usr/bin/env python3
"""Corrects the calculated cabinets by recordings of real ones.

    scripts/fit_cabs.py <folder with one folder per set of recordings> [<another one> ...]

Compares every recording with what core/dsp/CabinetModel.cpp calculates for the same place of the microphone, and writes
the difference to core/CabRecordings.h. What the corrected cabinets have to sound like goes to tests/cab_targets.txt.
The recordings themselves are not part of this repository. Whose they are is told in docs/cabs/README.md.

It prints how far the cabinets are from recordings that were left out of the correction: those of one speaker, or of one
microphone or position if there is only one speaker. Needs numpy.
"""
import re
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parent.parent
LOWEST, PER_OCTAVE, POINTS = 60.0, 12, 100                      # as in CabinetModel.h, up to 18 kHz
HERTZ = LOWEST * 2.0 ** (np.arange(POINTS) / PER_OCTAVE)
HEARD = (HERTZ >= 80) & (HERTZ <= 10000)
TARGET_HERTZ = 80.0 * 2.0 ** (np.arange(22) / 3)
MICS = ["dynamic", "ribbon", "condenser"]
CONE, SMALL_CONE = 0.13, 0.1025                                 # metres, of a speaker with 12 and with 10 inches
# Dahman Music: the cone is halfway between the edge of the cap and the edge of the cone. We read timr's names the same way.
NAMED = {"Cap": 0.0, "Cap Edge": 0.28, "Cone": 0.64, "Mid": 0.64, "Mid Cone": 0.64, "Cone Edge": 1.0, "Edge": 1.0, "Edge Cone": 1.0}


INCHES = {0: 0.025, 1: 0.05, 2: 0.075, 3: 0.10, 4: 0.125}      # from the grille, to metres from the cone

# These read a file name. They return the speaker, or the microphone if there is only one speaker, then position and distance.


def outmoded(name):
    """V30 LL 4FB 4x12 SM57 0.75in 0.0in SA73: speaker, inches from the middle, inches from the grille. OA30 is at an angle."""
    m = re.search(r"(?: (LL|LR|UL|UR|L|R) .*)? (\d\.\d+)in (\d\.\d)in", name)
    return None if " OA" in name else (m[1] or "", float(m[2]) * 0.0254 / CONE, INCHES[int(float(m[3]))])


def classic_lead(name):
    """CL80 2x12 M160 1.5in 2.0in, the same with the microphone in front. OR57 is an SM57 with another handle."""
    m = re.match(r"CL80 2x12 (545SD|OR57|M160|LR100|ST170|BU87IC|013) (\d\.\d)in (\d\.\d)in\.wav", name)
    return (m[1], float(m[2]) * 0.0254 / CONE, INCHES[int(float(m[3]))]) if m else None


def super_reverb(name):
    """P10R UR 4x10 SM57 2.00in 0.0in: the upper right speaker, of 10 inches."""
    m = re.match(r"P10R UR 4x10 (\w+) (\d\.\d+)in (\d\.\d)in\.wav", name)
    return (m[1], float(m[2]) * 0.0254 / SMALL_CONE, INCHES[int(float(m[3]))]) if m else None


def akka5(name):
    """ann 70 oc818_dc. All microphones stood at one place, but nobody says where: see place_of()."""
    m = re.match(r"ann 70 (\w+)_dc\.wav", name)
    return (m[1], None, None) if m else None


def dahman(name):
    m = re.search(r" ([12]) - (.*)\.wav", name)
    return (m[1], NAMED[m[2]], 0.025) if m else None


def timr(name):
    m = re.match(r"(C414|C636) (.*) Close\.wav", name)
    return (m[1], NAMED[m[2]], 0.025) if m else None


# Cabinet, microphone, files, how to read their names, and how many positions to keep
SETS = [
    ("v30_4x12",       "dynamic",   "Celestion Vintage 30 - 2002 Mesa Boogie 4x12 - SM57/*.wav",       outmoded, 2),
    ("v30_2x12",       "dynamic",   "Celestion Vintage 30 - SM57 - 2003 Mesa Boogie 2x12/*.wav",       outmoded, 2),
    ("g12m_4x12",      "dynamic",   "Celestion Greenback - Marshall 1960TV 4x12 SM57/*.wav",           outmoded, 2),
    ("evh_4x12",       "dynamic",   "Celestion G12-EVH - EVH 5150III 4x12/*.wav",                      outmoded, 2),
    ("creamback_1x12", "dynamic",   "Celestion Creamback M65 - Mesa Badlander 50 1x12 IR/*SM57*.wav",  outmoded, 2),
    ("creamback_1x12", "ribbon",    "Celestion Creamback M65 - Mesa Badlander 50 1x12 IR/*M160*.wav",  outmoded, 2),
    ("creamback_1x12", "condenser", "Celestion Creamback M65 - Mesa Badlander 50 1x12 IR/*BU87*.wav",  outmoded, 2),
    ("p10r_4x10",      "dynamic",   "Fender '65 Super Reverb 4x10 Jensen P10R/*.wav",                  super_reverb, 3),
    ("p10r_4x10",      "ribbon",    "Fender '65 Super Reverb 4x10 Jensen P10R/*.wav",                  super_reverb, 3),
    ("p10r_4x10",      "condenser", "Fender '65 Super Reverb 4x10 Jensen P10R/*.wav",                  super_reverb, 3),
    ("oxford_2x12",    "dynamic",   "1971 Fender Twin Reverb Oxford 12T6-10/*SM57*.wav",               dahman,   4),
    ("oxford_2x12",    "ribbon",    "1971 Fender Twin Reverb Oxford 12T6-10/*R121*.wav",               dahman,   4),
    ("oxford_2x12",    "condenser", "1971 Fender Twin Reverb Oxford 12T6-10/*C414*.wav",               dahman,   4),
    ("jc120_2x12",     "condenser", "JC120 Cab Impulses/*.wav",                                        timr,     3),
    ("g12h_2x12",      "condenser", "Celestion G12H Anniversary/*.wav",                                akka5,    1),
    ("lead80_2x12",    "dynamic",   "Celestion Classic Lead 80 - Eminence 2x12 IR/*.wav",             classic_lead, 2),
    ("lead80_2x12",    "ribbon",    "Celestion Classic Lead 80 - Eminence 2x12 IR/*.wav",             classic_lead, 2),
    ("lead80_2x12",    "condenser", "Celestion Classic Lead 80 - Eminence 2x12 IR/*.wav",             classic_lead, 2),
]
TYPES = {"SM57": "dynamic", "M201": "dynamic", "D1000E": "dynamic", "R2MII": "ribbon", "BU87IC": "condenser", "MK012": "condenser",
         "545SD": "dynamic", "OR57": "dynamic", "M160": "ribbon", "LR100": "ribbon", "ST170": "ribbon", "013": "condenser",
         "oc818": "condenser", "mc834": "condenser", "cc8": "condenser", "md421": "dynamic", "m160": "ribbon"}
MAKERS = {outmoded: "OutmodedElectronics", classic_lead: "OutmodedElectronics", super_reverb: "OutmodedElectronics", dahman: "Dahman Music", timr: "timr", akka5: "akka5"}

# Cabinets with an open back need much the same broad correction, so what these have in common also serves those that nobody recorded.
OPEN = ["creamback_1x12", "p10r_4x10", "lead80_2x12", "g12h_2x12"]

# Recordings that correct nothing. They only show whether a correction also helps where it does not come from.
JUDGES = [
    ("g12h_2x12", "dynamic", "Matchless 2x12 Celestion G12H30/*.wav"),
    ("g12h_2x12", "dynamic", "Celestion G12H Anniversary/*md421*.wav"),
    ("g12h_2x12", "ribbon",  "Celestion G12H Anniversary/*m160*.wav"),
    ("blue_2x12", "ribbon",  "_Celestion Alnico Blue 1963 _ Vox AC30 Top Boost 1964/*.wav"),
    ("blue_2x12", "dynamic", "'64 Vox AC30 Blue Alnicos 2x12  - XR IR PACK/*.wav"),
    ("c15n_1x15", "dynamic", "Fender Tweed Pro 1956 - 57 (FREE complete XR IR Pack)/*.wav"),
]


# The model, as in CabinetModel.cpp -----------------------------------------------------------------------------------

def curve(text, beyond=0.0):
    """Straight lines between the points. Above the last one it falls by so many decibels per octave."""
    p = np.array(re.findall(r"\{ ([\d.]+), (-?[\d.]+) \}", text), float)
    return lambda f: np.interp(np.log(f), np.log(p[:, 0]), p[:, 1]) - beyond * np.log2(np.maximum(1.0, f / p[-1, 0]))


def read_model():
    code, registry = ((ROOT / "core" / f).read_text() for f in ("dsp/CabinetModel.cpp", "CabRegistry.cpp"))
    mics = {m: curve(re.search(r"const Curve %s \{(.*?)\};" % m, code, re.S)[1]) for m in MICS}
    curves = {n: curve(t, 24.0) for n, t in re.findall(r"const dsp::Curve (\w+) \{ \{(.*?)\} \};", registry, re.S)}
    places = {"inFour": [(0.33, 0.0), (0.0, 0.33), (0.33, 0.33)], "inFourSmall": [(0.28, 0.0), (0.0, 0.28), (0.28, 0.28)], "inTwo": [(0.33, 0.0)], "none": []}
    number, cabs = r"([\d.]+)", {}

    for name, text in re.findall(r'\{ "(\w+)", "[^"]*".*?shared \(\{ (.*?) \}\) \}', registry, re.S):
        m = re.match(rf"(\w+), {number}, {number}, \{{ {number}, {number} \}}, \{{ {number}, {number} \}}, (\w+)(?:, OpenBack \{{ {number}, {number} \}})?", text)
        n = [float(x) for x in m.groups()[1:7]]
        cabs[name] = dict(speaker=curves[m[1]], radius=n[0], break_up=n[1], measured=n[2:4], in_box=n[4:6], neighbours=places[m[8]],
                          open_back=(float(m[9]), float(m[10])) if m[9] else None)
    return mics, cabs


def high_pass(resonance, f):
    x = (f / resonance[0]) ** 2
    return x / np.sqrt((1 - x) ** 2 + x / resonance[1] ** 2)


def close_up(cab, mic, position, distance, f):
    k, moving = 2 * np.pi * f / 343.0, cab["radius"] / np.sqrt(1 + (f / cab["break_up"]) ** 2)
    front = 1.0 if mic == "ribbon" else 0.5
    off = position * cab["radius"]

    def wave(d, cosine):
        return np.exp(-1j * k * d) / d * ((1 - front) + front * cosine * (1 + 1 / (1j * k * d)))

    total, area = 0, 0
    for r in cab["radius"] * (np.arange(14) + 0.5) / 14:
        weight = r * np.exp(-0.5 * (r / moving) ** 4)
        for angle in np.pi * (np.arange(16) + 0.5) / 16:
            d = np.sqrt((r * np.cos(angle) - off) ** 2 + (r * np.sin(angle)) ** 2 + distance ** 2)
            total, area = total + weight * wave(d, distance / d), area + weight
    total = total / area

    for across, up in cab["neighbours"]:
        d = np.sqrt((across - off) ** 2 + up ** 2 + distance ** 2)
        total = total + wave(d, distance / d) / (1 + (0.5 * k * moving) ** 2)

    if cab["open_back"]:
        edge, around = cab["open_back"]
        to_mic = np.hypot(edge, distance)
        total = total - wave(around + to_mic, distance / to_mic) * (1 + len(cab["neighbours"])) / (1 + (f / 500.0) ** 2)
    return np.abs(total)


def calculated(cab, mic, response, position, distance):
    f = HERTZ
    return cab["speaker"](f) + response(f) + 20 * np.log10(high_pass(cab["in_box"], f) / high_pass(cab["measured"], f) * close_up(cab, mic, position, distance, f))


# The recordings ------------------------------------------------------------------------------------------------------

def read_wav(path):
    data, at, sound = path.read_bytes(), 12, None
    while at + 8 <= len(data):
        size = int.from_bytes(data[at + 4:at + 8], "little")
        body = data[at + 8:at + 8 + size]
        if data[at:at + 4] == b"fmt ":
            channels, rate, bits = body[2], int.from_bytes(body[4:8], "little"), body[14]
        elif data[at:at + 4] == b"data":
            sound = body
        at += 8 + size + (size & 1)
    if bits != 24 or channels != 1:
        raise SystemExit(f"{path} is not mono with 24 bits")
    b = np.frombuffer(sound[:len(sound) // 3 * 3], np.uint8).reshape(-1, 3).astype(np.int32)
    x = b[:, 0] | b[:, 1] << 8 | b[:, 2] << 16
    return np.where(x >= 1 << 23, x - (1 << 24), x) / 2.0 ** 23, rate


def bands(sound, rate, hertz, octaves):
    """Mean power around each frequency, in dB, of the first quarter of a second."""
    size = 1 << 17
    power = np.concatenate([[0], np.cumsum(np.abs(np.fft.rfft(sound[:rate // 4], size)) ** 2)])
    low = np.ceil(hertz * 2 ** (-octaves / 2) * size / rate).astype(int)
    high = np.maximum(np.floor(hertz * 2 ** (octaves / 2) * size / rate).astype(int) + 1, low + 1)
    return 10 * np.log10((power[high] - power[low]) / (high - low) + 1e-30)


def centred(levels):
    return levels - levels[..., HEARD].mean(-1, keepdims=True)


def shares(positions, kept):
    """How much of each kept position is in each position: straight lines between them, and level beyond the ends."""
    return np.array([np.interp(positions, kept, row) for row in np.eye(len(kept))]).T


def fit(recordings, kept):
    """The rows for the kept positions that come closest to all recordings. Every speaker counts the same."""
    a = shares([r["position"] for r in recordings], kept)
    y = np.array([r["difference"] for r in recordings])
    speakers = [r["speaker"] for r in recordings]
    weight = np.array([1 / np.sqrt(speakers.count(s)) for s in speakers])[:, None]
    calm = 0.02 * np.diff(np.eye(len(kept)), axis=0)            # decides where recordings do not
    return np.linalg.lstsq(np.vstack([a * weight, calm]), np.vstack([y * weight, np.zeros((len(calm), POINTS))]), rcond=None)[0]


def rms(difference):
    return np.sqrt(np.mean(centred(difference)[..., HEARD] ** 2))


def place_of(levels, calculate):
    """The position and distance where the calculated cabinet comes closest to recordings that do not tell theirs."""
    places = [(p, d) for p in np.arange(11) / 10 for d in (0.025, 0.05, 0.10)]
    return min(places, key=lambda place: np.mean([rms(x - calculate(*place)) for x in levels]))


def smooth(levels):
    """Over a third of an octave. The finest details of a recording belong to its place, which we only estimate here."""
    window = np.array([0.5, 1.0, 1.0, 1.0, 0.5]) / 4.0
    return np.array([np.convolve(np.pad(row, 2, mode="edge"), window, "valid") for row in levels])


def broad(levels):
    """Over about an octave: what cabinets share, without the details of each."""
    window = np.hanning(2 * PER_OCTAVE + 3)
    return centred(np.convolve(np.pad(levels, PER_OCTAVE + 1, mode="edge"), window / window.sum(), "valid"))


def common(differences):
    """The mean of what the recordings add to each cabinet, whatever the number of its recordings."""
    return broad(np.mean([np.mean([d.mean(0) for d in cab.values()], 0) for cab in differences], 0))


def find(folders, files):
    """A set that is in several folders counts once."""
    found = {}
    for folder in folders:
        for path in folder.glob(files):
            found.setdefault(path.name, path)
    return [found[name] for name in sorted(found)]


def judge(folders, responses, cabs, rows):
    for name, mic, files in JUDGES:
        for path in find(folders, files):
            sound, rate = read_wav(path)
            levels, both = centred(bands(sound, rate, HERTZ, 1 / PER_OCTAVE)), []
            own = rows.get(name, rows["open_back"])
            (_, correction), = own.get(mic) or next(iter(own.values()))
            for added in (0.0, correction):
                calculate = lambda p, d: calculated(cabs[name], mic, responses[mic], p, d) + added
                both.append(rms(levels - calculate(*place_of([levels], calculate))))
            print(f"{name:15}{mic:10}{path.name}: calculated {both[0]:.1f} dB off, corrected {both[1]:.1f}")


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__)

    folders = [Path(folder) for folder in sys.argv[1:]]
    responses, cabs = read_model()
    rows, targets, makers, differences = {}, [], {}, {}

    for name, mic, files, read_name, count in SETS:
        recordings = []
        for path in find(folders, files):
            place = read_name(path.name)
            if place and TYPES.get(place[0], mic) == mic:
                sound, rate = read_wav(path)
                recordings.append(dict(speaker=place[0], position=place[1], distance=place[2], levels=centred(bands(sound, rate, HERTZ, 1 / PER_OCTAVE)),
                                       thirds=bands(sound, rate, TARGET_HERTZ, 1 / 3)))
        if not recordings:
            raise SystemExit(f"no recordings in {files}")

        calculate = lambda position, distance: calculated(cabs[name], mic, responses[mic], position, distance)
        guessed = recordings[0]["position"] is None
        if guessed:
            position, distance = place_of([r["levels"] for r in recordings], calculate)
            for r in recordings:
                r.update(position=position, distance=distance)
        for r in recordings:
            r["difference"] = centred(r["levels"] - calculate(r["position"], r["distance"]))

        corrected = (lambda some, kept: smooth(fit(some, kept))) if guessed else fit
        positions = sorted({r["position"] for r in recordings})
        kept = positions if count == len(positions) else np.linspace(positions[0], positions[-1], count)
        rows.setdefault(name, {})[mic] = list(zip(kept, corrected(recordings, kept)))
        makers[name] = MAKERS[read_name]
        differences.setdefault(name, {})[mic] = np.array([r["difference"] for r in recordings])

        # Honest numbers: correct without one speaker or microphone, or without one position, and compare with what was left out.
        by = "speaker" if len({r["speaker"] for r in recordings}) > 1 else "position"
        what = "microphone" if by == "speaker" and read_name in (timr, akka5, classic_lead, super_reverb) else by
        errors = []
        for left_out in {r[by] for r in recordings}:
            fitted = corrected([r for r in recordings if r[by] != left_out], kept)
            errors += [rms(r["difference"] - (shares([r["position"]], kept) @ fitted)[0]) for r in recordings if r[by] == left_out]
        apart = [rms(a["levels"] - b["levels"]) for i, a in enumerate(recordings) for b in recordings[i + 1:] if a["position"] == b["position"] and a["speaker"] != b["speaker"]]
        print(f"{name:15}{mic:10}{len(recordings):4} recordings, {100 * positions[0]:3.0f} to {100 * positions[-1]:2.0f} %   calculated {np.mean([rms(r['difference']) for r in recordings]):.1f} dB off, "
              f"corrected {np.mean(errors):.1f} (one {what} left out)" + (f", two {what}s apart {np.median(apart):.1f}" if apart else ""))

        # Targets for the test, where as many speakers or microphones as possible were recorded
        heard = {p: len({r["speaker"] for r in recordings if r["position"] == p}) for p in positions}
        best = [p for p in positions if heard[p] == max(heard.values())]

        for position in sorted({best[0], best[len(best) // 2], best[-1]}):
            here = [r for r in recordings if r["position"] == position]
            mean = np.mean([np.mean([r["thirds"] for r in here if r["speaker"] == s], 0) for s in sorted({r["speaker"] for r in here})], 0)
            targets.append(f"{name} {MICS.index(mic)} {position:.3f} {np.median([r['distance'] for r in here]):.3f} " + " ".join(f"{x:.1f}" for x in mean - mean.mean()))

    # What open cabinets have in common, first from the other three for each of them, then from all
    for name in OPEN:
        for mic, own in differences[name].items():
            others = common([differences[n] for n in OPEN if n != name])
            print(f"{name:15}{mic:10}calculated {np.mean([rms(d) for d in own]):.1f} dB off, corrected by the other open cabinets {np.mean([rms(d - others) for d in own]):.1f}")

    rows["open_back"] = {"dynamic": [(0.5, common([differences[n] for n in OPEN]))]}
    makers["open_back"] = " and ".join(sorted({makers[n] for n in OPEN}))
    judge(folders, responses, cabs, rows)

    text = ["// Generated by scripts/fit_cabs.py. Do not edit.", "#pragma once", "", '#include "dsp/CabinetModel.h"', "",
            "/** What recordings of real cabinets add to the calculated ones. See docs/cabs/README.md. */", "namespace barulheira::recordings", "{"]
    for name, mics in rows.items():
        text += [f"/** From recordings by {makers[name]}, used with permission. */", f"inline const dsp::CabinetModel::Recordings {name} {{ {{"]
        for mic in MICS:
            text.append(f"    {{   // {mic}" if mic in mics else f"    {{}},")
            for position, levels in mics.get(mic, []):
                numbers = [f"{x:.1f}f".replace("-0.0f", "0.0f") for x in levels]
                lines = [", ".join(numbers[i:i + 24]) for i in range(0, POINTS, 24)]
                text.append(f"        {{ {position:.3f}, {{ " + ",\n            ".join(lines) + " } },")
            if mic in mics:
                text.append("    },")
        text += ["} };", ""]
    (ROOT / "core" / "CabRecordings.h").write_text("\n".join(text[:-1] + ["}", ""]))
    (ROOT / "tests" / "cab_targets.txt").write_text("\n".join(targets) + "\n")


if __name__ == "__main__":
    main()
