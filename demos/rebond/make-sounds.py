#          _          __
#  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
# / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
# \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
#    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)

# Makes the sound effects of Rebond (run once from demos/rebond): short
# synthesized blips, 16-bit mono 44100 Hz, in src/sounds/. The brick's note
# is played at other pitches by the game (a pentatonic scale by row).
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

def write(name, samples):
    data = b''.join(struct.pack('<h', int(max(-1.0, min(1.0, s)) * 32767)) for s in samples)
    header = (b'RIFF' + struct.pack('<I', 36 + len(data)) + b'WAVE' + b'fmt ' +
              struct.pack('<IHHIIHH', 16, 1, 1, RATE, RATE * 2, 2, 16) + b'data' + struct.pack('<I', len(data)))
    with open(os.path.join("src", "sounds", name), "wb") as file:
        file.write(header + data)

write("paddle.wav", tone([660, 660], 0.08, level=0.5, decay=30))
write("wall.wav", tone([330, 330], 0.05, level=0.35, decay=40))
write("brick.wav", tone([523.25, 523.25], 0.25, level=0.45, decay=14))
write("hard.wav", tone([196, 196], 0.12, level=0.5, decay=25, harmonic=0.8))
write("bonus.wav", tone([523, 659, 784, 1047], 0.35, level=0.4, decay=4))
write("lose.wav", tone([440, 330, 220, 110], 0.7, level=0.5, decay=3))
write("level.wav", tone([523, 784, 1047, 1568], 0.6, level=0.4, decay=2))
print("sounds written in src/sounds")
