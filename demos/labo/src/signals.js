/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The two generators of the Labo: a waveform (sine, square, triangle,
// sawtooth, noise), its frequency (Hz), amplitude and offset (volts), its
// duty cycle (the share of a period the square is high, or the triangle
// rises); the first one modulated by the second if asked (AM: its amplitude,
// FM: its frequency, by the second's waveform from -1 to 1 times 'depth').
// generate() computes their samples from a time on, at a sample rate.

// The waveforms, in the order of the selectors.
export const WAVEFORMS = ["sine", "square", "triangle", "sawtooth", "noise"];

// The modulations of the first generator by the second.
export const MODULATIONS = ["none", "am", "fm"];

/**
 * A generator with its settings of start.
 */
export function newGenerator(frequency, amplitude) {
    return { waveform: "sine", frequency, amplitude, offset: 0, duty: 0.5 };
}

/**
 * The value from -1 to 1 of 'waveform' at 'phase' (cycles: only its
 * fraction counts), with 'duty' (0 to 1) for the square and the triangle.
 */
export function waveAt(waveform, phase, duty) {
    const cycle = phase - Math.floor(phase);

    switch (waveform) {
        case "sine": {
            return Math.sin(2 * Math.PI * cycle);
        }
        case "square": {
            return cycle < duty ? 1 : -1;
        }
        case "triangle": {
            // up during 'duty' of the period, down during the rest
            const rising = cycle < duty;
            return rising ? -1 + 2 * cycle / duty : 1 - 2 * (cycle - duty) / (1 - duty);
        }
        case "sawtooth": {
            return -1 + 2 * cycle;
        }
        default: {
            // noise: a new value at each sample
            return Math.random() * 2 - 1;
        }
    }
}

/**
 * The samples of both generators from the time 'start' (seconds), 'count' of
 * them at 'sampleRate', into 'first' and 'second' (Float64Arrays at least
 * 'count' long), in volts. 'modulation': { mode, depth } of the first by
 * the second.
 */
export function generate(generators, modulation, start, sampleRate, count, first, second) {
    const [one, two] = generators;
    const step = 1 / sampleRate;
    const isAm = modulation.mode === "am";
    const isFm = modulation.mode === "fm";

    // the first one's phase: integrated under FM (its frequency moves),
    // from where it would be at 'start' without modulation
    let phase = one.frequency * start;

    for (let i = 0; i < count; i++) {
        const time = start + i * step;

        // the second, and its waveform alone (the modulating signal)
        const modulating = waveAt(two.waveform, two.frequency * time, two.duty);
        second[i] = two.offset + two.amplitude * modulating;

        // the first: its frequency moved under FM, its amplitude under AM
        const frequency = isFm ? one.frequency * (1 + modulation.depth * modulating) : one.frequency;
        const gain = isAm ? 1 + modulation.depth * modulating : 1;
        first[i] = one.offset + one.amplitude * gain * waveAt(one.waveform, phase, one.duty);
        phase += frequency * step;
    }
}
