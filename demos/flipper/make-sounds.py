#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Makes the sound effects of Flipper (run once from demos/flipper): short
# synthesized sounds, 16-bit mono 44100 Hz, in src/sounds/.
import math, os, random, struct

RATE = 44100
random.seed(7)

def tone(frequencies, seconds, level=0.5, decay=8.0, harmonic=0.25, noise=0.0):
    # a sine (plus its octave) gliding through 'frequencies', some noise, an
    # exponential decay, 5 ms fades at both ends (no click)
    count = int(RATE * seconds)
    samples = []
    phase = 0.0
    for i in range(count):
        t = i / count
        index = min(len(frequencies) - 2, int(t * (len(frequencies) - 1)))
        part = t * (len(frequencies) - 1) - index
        frequency = frequencies[index] + (frequencies[index + 1] - frequencies[index]) * part
        phase += 2 * math.pi * frequency / RATE
        envelope = math.exp(-decay * i / RATE) * min(1.0, i / (RATE * 0.005))
        value = (math.sin(phase) + harmonic * math.sin(2 * phase)) / (1 + harmonic)
        value = value * (1 - noise) + random.uniform(-1, 1) * noise
        samples.append(level * envelope * value)
    fade = int(RATE * 0.005)
    for i in range(fade):
        samples[-1 - i] *= i / fade
    return samples

def write(name, samples):
    data = b''.join(struct.pack('<h', int(max(-1.0, min(1.0, s)) * 32767)) for s in samples)
    header = (b'RIFF' + struct.pack('<I', 36 + len(data)) + b'WAVE' + b'fmt ' +
              struct.pack('<IHHIIHH', 16, 1, 1, RATE, RATE * 2, 2, 16) + b'data' + struct.pack('<I', len(data)))
    with open(os.path.join("src", "sounds", name), "wb") as file:
        file.write(header + data)

write("flipper.wav", tone([180, 120], 0.07, level=0.45, decay=45, noise=0.35, harmonic=0.6))
write("bumper.wav", tone([880, 660], 0.12, level=0.45, decay=22, harmonic=0.5))
write("sling.wav", tone([520, 380], 0.09, level=0.4, decay=30, noise=0.15))
write("wall.wav", tone([240, 200], 0.04, level=0.25, decay=60, noise=0.4))
write("lane.wav", tone([1047, 1319], 0.18, level=0.35, decay=14))
write("multiplier.wav", tone([523, 784, 1047, 1568, 2093], 0.6, level=0.4, decay=3))
write("launch.wav", tone([90, 300], 0.25, level=0.5, decay=10, noise=0.45))
write("drain.wav", tone([392, 330, 262, 196, 131], 0.9, level=0.45, decay=2.5))
write("nudge.wav", tone([90, 60], 0.15, level=0.55, decay=18, noise=0.5, harmonic=0.8))
write("warning.wav", tone([880, 880], 0.12, level=0.35, decay=6, harmonic=0.9))
write("tilt.wav", tone([120, 118, 116, 114], 1.0, level=0.45, decay=1.5, harmonic=1.0, noise=0.1))
print("sounds written in src/sounds")
