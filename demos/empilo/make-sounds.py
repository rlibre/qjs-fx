#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Makes the sound effects of Empilo (run once from demos/empilo): short
# synthesized blips, 16-bit mono 44100 Hz, in src/sounds/. The clear's chord
# is played higher by the game the more rows go at once.
import math, os, struct

RATE = 44100

def tone(frequencies, seconds, level=0.5, decay=8.0, harmonic=0.25):
    # a sine (plus a little of its octave) gliding through 'frequencies',
    # an exponential decay, 5 ms of fade in (no click)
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
        value = math.sin(phase) + harmonic * math.sin(2 * phase)
        samples.append(level * envelope * value / (1 + harmonic))
    fade = int(RATE * 0.005)
    for i in range(fade):
        samples[-1 - i] *= i / fade
    return samples

def chord(notes, seconds, level=0.4, decay=4.0):
    # several tones at once, each its share of the level
    parts = [tone([note, note], seconds, level / len(notes), decay) for note in notes]
    return [sum(values) for values in zip(*parts)]

def write(name, samples):
    data = b''.join(struct.pack('<h', int(max(-1.0, min(1.0, s)) * 32767)) for s in samples)
    header = (b'RIFF' + struct.pack('<I', 36 + len(data)) + b'WAVE' + b'fmt ' +
              struct.pack('<IHHIIHH', 16, 1, 1, RATE, RATE * 2, 2, 16) + b'data' + struct.pack('<I', len(data)))
    with open(os.path.join("src", "sounds", name), "wb") as file:
        file.write(header + data)

write("move.wav", tone([1200, 1200], 0.03, level=0.3, decay=80))
write("rotate.wav", tone([620, 930], 0.07, level=0.35, decay=35))
write("drop.wav", tone([300, 90], 0.14, level=0.6, decay=18, harmonic=0.6))
write("lock.wav", tone([200, 200], 0.08, level=0.45, decay=35, harmonic=0.7))
write("hold.wav", tone([440, 660, 440], 0.12, level=0.35, decay=20))
write("clear.wav", chord([523.25, 659.25, 783.99, 1046.5], 0.45, level=0.6, decay=5))
write("level.wav", tone([523, 784, 1047, 1568], 0.6, level=0.4, decay=2))
write("over.wav", tone([392, 330, 262, 196, 131], 1.1, level=0.5, decay=2.2))
print("sounds written in src/sounds")
