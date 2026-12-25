#!/usr/bin/env python3
"""Makes the drum kit of the app from the MuldjordKit by Lars Muldjord and the DrumGizmo team (CC-BY 4.0).

    curl -L -o kit.tar.gz https://codeload.github.com/sfzinstruments/DrumGizmo.MuldjordKit/tar.gz/refs/heads/master
    mkdir kit && tar -xzf kit.tar.gz -C kit
    scripts/make_kit.py kit

The original has one file for each of 16 microphones and each hit. This mixes them to stereo, keeps a few hits of
different strength for each drum, and writes one FLAC file per drum into studio/kit, all hits one after the other.
kit.txt tells where each hit starts, how long it is, and how loud it was. Needs ffmpeg, numpy and scipy.
"""
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
from scipy.signal import lfilter, sosfilt, butter

RATE = 44100
TARGET = Path(__file__).resolve().parent.parent / "studio" / "kit"

# Microphones that hear the whole kit: level in dB, and the side from -1 to 1. The overheads were recorded very quietly.
ROOM = {"OHL": (22, -0.8), "OHR": (22, 0.8), "AmbL": (-10, -1.0), "AmbR": (-10, 1.0)}

MASTER = -4                 # dB, so that a whole groove stays below full scale

# Name, folder, strengths, hits of each, longest in seconds, peak of the hardest hit in dB, and the microphones close to it
DRUMS = [
    ("kick",   "KdrumR",       5, 4, 0.75, -2.0,  {"KdrumR": (3, 0)}),
    ("snare",  "Snare",        7, 6, 0.49, -1.0,  {"Snare_top": (1, 0), "Snare_bottom": (-7, 0)}),
    ("hat",    "HihatClosed",  4, 5, 0.42, -13.0, {"Hihat": (-9, -0.35)}),
    ("open",   "HihatOpen",    4, 3, 1.08, -12.0, {"Hihat": (-9, -0.35)}),
    ("tom1",   "Tom1",         3, 3, 1.40, -3.0,  {"Tom1": (0, -0.45)}),
    ("tom2",   "Tom2",         3, 3, 1.40, -3.0,  {"Tom2": (0, -0.1)}),
    ("tom3",   "Tom3",         3, 3, 1.50, -3.0,  {"Tom3": (0, 0.25)}),
    ("tom4",   "Tom4",         3, 3, 1.55, -3.0,  {"Tom4": (0, 0.55)}),
    ("crash1", "CrashL",       3, 2, 4.50, -8.0,  {}),
    ("crash2", "CrashR",       3, 2, 4.50, -8.0,  {}),
    ("ride",   "RideR",        4, 2, 3.20, -14.0, {"RideR": (-8, 0.4)}),
    ("bell",   "RideRBell",    2, 3, 3.20, -12.0, {"RideR": (-8, 0.4)}),
    ("china",  "China",        3, 2, 3.20, -9.0,  {}),
]


def read(path):
    raw = subprocess.run(["ffmpeg", "-v", "error", "-i", str(path), "-f", "f32le", "-ac", "1", "-ar", str(RATE), "-"], capture_output=True, check=True).stdout
    return np.frombuffer(raw, dtype="<f4").astype(np.float64)


def peaking(x, hertz, decibels, q):
    """A bell filter."""
    a = 10 ** (decibels / 40)
    w = 2 * np.pi * hertz / RATE
    alpha = np.sin(w) / (2 * q)
    b = np.array([1 + alpha * a, -2 * np.cos(w), 1 - alpha * a])
    c = np.array([1 + alpha / a, -2 * np.cos(w), 1 - alpha / a])
    return lfilter(b / c[0], c / c[0], x, axis=0)


def highpass(x, hertz):
    return sosfilt(butter(2, hertz, "highpass", fs=RATE, output="sos"), x, axis=0)


def shape(name, x, close):
    """What an engineer does first: less mud, more attack."""
    if not close:
        return highpass(x, 35 if name.startswith(("kick", "tom")) else 90 if name == "snare" else 250)
    if name == "kick":
        return peaking(peaking(peaking(x, 62, 4, 1.0), 330, -8, 0.9), 3600, 6, 0.9)
    if name == "snare":
        return peaking(peaking(highpass(x, 80), 210, 2, 1.0), 4800, 4, 0.8)
    if name.startswith("tom"):
        return peaking(peaking(highpass(x, 50), 420, -7, 0.8), 3800, 4, 0.9)
    return highpass(x, 400)


def load(folder, name, drum, hit, close):
    out = None
    for microphones, near in ((ROOM, False), (close, True)):
        for microphone, (level, side) in microphones.items():
            x = shape(name, read(folder / drum / f"{hit}-{drum}-{microphone}.flac"), near)
            angle = (side + 1) * np.pi / 4
            y = np.outer(x * 10 ** (level / 20), (np.cos(angle) * np.sqrt(2), np.sin(angle) * np.sqrt(2)))
            if out is None:
                out = y
            else:
                n = max(len(out), len(y))
                out = np.pad(out, ((0, n - len(out)), (0, 0))) + np.pad(y, ((0, n - len(y)), (0, 0)))
    return out


def strength(x):
    """Loudness of the first tenth of a second."""
    loud = highpass(x, 60)[: RATE // 10]
    return float(np.sqrt(np.mean(loud ** 2)))


def trim(x, longest):
    """Until nothing is left, with a soft end. The files start with the hit."""
    x = x[: int(longest * RATE)].copy()
    blocks = np.abs(x[: len(x) // 441 * 441]).reshape(-1, 882).max(axis=1)
    x = x[: (np.nonzero(blocks > 10 ** (-62 / 20) * np.abs(x).max())[0][-1] + 1) * 441]
    fade = min(len(x) // 3, int(0.6 * RATE)) if longest > 1 else len(x) // 4
    x[-fade:] *= (0.5 + 0.5 * np.cos(np.linspace(0, np.pi, fade)))[:, None]
    return x


def main():
    samples = next(Path(sys.argv[1]).rglob("MuldjordKit/Samples"))
    TARGET.mkdir(parents=True, exist_ok=True)
    kept = {}

    for name, drum, layers, variants, longest, level, close in DRUMS:
        hits = sorted({int(p.name.split("-")[0]) for p in (samples / drum).glob("*-OHL.flac")})
        with ThreadPoolExecutor(12) as pool:
            loaded = list(pool.map(lambda hit: load(samples, name, drum, hit, close), hits))
        loaded = [trim(x, longest) for x in loaded if len(x) > RATE // 20]       # one of them is broken
        loaded.sort(key=strength)

        # Neighbours in strength make a layer. Its hits come from the middle of the group.
        groups = np.array_split(np.arange(len(loaded)), layers)
        chosen = []
        for number, group in enumerate(groups):
            middle = len(group) // 2 if number < layers - 1 else len(group) - 1 - (variants - 1) // 2
            first = int(np.clip(middle - variants // 2, 0, max(0, len(group) - variants)))
            chosen.append([loaded[i] for i in group[first: first + variants]])
        scale = 10 ** ((level + MASTER) / 20) / max(np.abs(x).max() for layer in chosen for x in layer)
        kept[name] = [[x * scale for x in layer] for layer in chosen]

    lines = ["# drum, strength from 1 up, first sample, samples, level in dB of what was made loud for the file. Written by scripts/make_kit.py"]

    for name, layers in kept.items():
        parts, at = [], 0
        for number, layer in enumerate(layers, 1):
            for x in layer:
                peak = np.abs(x).max()
                parts.append(x / peak * 0.98)
                lines.append(f"{name} {number} {at} {len(x)} {20 * np.log10(peak / 0.98):.2f}")
                at += len(x)
        whole = np.concatenate(parts)
        noise = (np.random.default_rng(1).random(whole.shape) - np.random.default_rng(2).random(whole.shape)) / 32768
        raw = np.clip(np.round((whole + noise) * 32767), -32768, 32767).astype("<i2").tobytes()
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "s16le", "-ar", str(RATE), "-ac", "2", "-i", "-", "-map_metadata", "-1", "-fflags", "+bitexact", "-compression_level", "12",
                        str(TARGET / f"{name}.flac")], input=raw, check=True)
        rms = [20 * np.log10(np.mean([strength(x) for x in layer])) for layer in layers]
        peaks = [20 * np.log10(np.mean([np.abs(x).max() for x in layer])) for layer in layers]
        print(f"{name:7} {at / RATE:5.1f} s  strength {' '.join(f'{v:6.1f}' for v in rms)}   peak {' '.join(f'{v:6.1f}' for v in peaks)}")

    (TARGET / "kit.txt").write_text("\n".join(lines) + "\n")


main()
