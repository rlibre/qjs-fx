#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Makes the sound effects of Usine (run once from demos/usine): short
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

write("jump.wav", tone([300, 620], 0.18, level=0.4, decay=10))
write("land.wav", tone([140, 90], 0.08, level=0.4, decay=40, noise=0.3))
write("bolt.wav", tone([1320, 1760], 0.15, level=0.35, decay=18))
write("over.wav", tone([660, 880, 1100], 0.2, level=0.35, decay=10))
write("hit.wav", tone([400, 200, 60], 0.6, level=0.55, decay=5, noise=0.55))
write("shield.wav", tone([440, 880, 440, 880, 1320], 0.5, level=0.35, decay=3))
write("smash.wav", tone([220, 80], 0.3, level=0.5, decay=9, noise=0.6))
write("drop.wav", tone([110, 70], 0.18, level=0.45, decay=20, noise=0.25, harmonic=0.8))
write("win.wav", tone([523, 659, 784, 1047, 1319], 0.8, level=0.4, decay=2))
print("sounds written in src/sounds")
