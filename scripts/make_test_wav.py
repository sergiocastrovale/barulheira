"""Writes a 3 second stereo test file: plucked notes from low E on bass up to guitar range."""
import array
import math
import sys
import wave

RATE = 48000
NOTES = [(41.2, 0.0), (82.4, 0.5), (110.0, 1.0), (196.0, 1.5), (329.6, 2.0), (659.3, 2.5)]

samples = array.array("h")
for i in range(RATE * 3):
    t = i / RATE
    value = 0.0
    for hz, start in NOTES:
        if t >= start:
            age = t - start
            value += sum(math.sin(2 * math.pi * hz * k * age) / k * math.exp(-age * (2 + k)) for k in range(1, 6)) * 0.22
    left = max(-1.0, min(1.0, value))
    samples.extend((int(left * 32000), int(left * 24000)))

with wave.open(sys.argv[1], "wb") as f:
    f.setnchannels(2)
    f.setsampwidth(2)
    f.setframerate(RATE)
    f.writeframes(samples.tobytes())
