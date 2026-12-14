/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// What the Labo reads in the samples: their spectrum (an FFT of a power of
// two of them, Hann window, in dBV: the level of a sine of that peak
// amplitude would read 20 log10(amplitude)), their measures (peak to peak,
// mean, RMS, frequency by the crossings of their mean), and the moment a
// trigger fires.

// ### Spectrum ##################################################################

/**
 * What an FFT of 'size' (a power of two) needs, made once: the order of its
 * input (bit reversal), its twiddles, its window, its buffers.
 */
export function newSpectrum(size) {
    // the bit-reversed index of each sample
    const bits = Math.log2(size);
    const reversed = new Uint32Array(size);
    for (let i = 0; i < size; i++) {
        let index = 0;
        for (let bit = 0; bit < bits; bit++) {
            index = (index << 1) | ((i >> bit) & 1);
        }

        reversed[i] = index;
    }

    // the twiddles: cos and sin of -2 pi k / size
    const cosines = new Float64Array(size / 2);
    const sines = new Float64Array(size / 2);
    for (let k = 0; k < size / 2; k++) {
        cosines[k] = Math.cos(-2 * Math.PI * k / size);
        sines[k] = Math.sin(-2 * Math.PI * k / size);
    }

    // the Hann window
    const window = new Float64Array(size);
    for (let i = 0; i < size; i++) {
        window[i] = 0.5 - 0.5 * Math.cos(2 * Math.PI * i / (size - 1));
    }

    return {
        size, reversed, cosines, sines, window,
        real: new Float64Array(size),
        imaginary: new Float64Array(size),
    };
}

/**
 * The spectrum of the first 'spectrum.size' of 'samples' into 'levels' (a
 * Float64Array of size / 2): the level of each bin in dBV, the window's loss
 * made up (a sine reads its peak amplitude).
 */
export function computeSpectrum(spectrum, samples, levels) {
    const { size, reversed, cosines, sines, window, real, imaginary } = spectrum;

    // windowed, in bit-reversed order, the mean removed (the DC bin would
    // spread over the low frequencies through the window)
    let mean = 0;
    for (let i = 0; i < size; i++) {
        mean += samples[i];
    }

    mean /= size;
    for (let i = 0; i < size; i++) {
        real[reversed[i]] = (samples[i] - mean) * window[i];
        imaginary[reversed[i]] = 0;
    }

    // the butterflies, stage by stage
    for (let half = 1; half < size; half *= 2) {
        const stride = size / (2 * half);
        for (let start = 0; start < size; start += 2 * half) {
            for (let k = 0; k < half; k++) {
                const top = start + k;
                const bottom = top + half;
                const cosine = cosines[k * stride];
                const sine = sines[k * stride];
                const re = real[bottom] * cosine - imaginary[bottom] * sine;
                const im = real[bottom] * sine + imaginary[bottom] * cosine;
                real[bottom] = real[top] - re;
                imaginary[bottom] = imaginary[top] - im;
                real[top] += re;
                imaginary[top] += im;
            }
        }
    }

    // the levels: a sine of amplitude A gives a bin of A size / 4 under the
    // Hann window (whose mean is 1/2), so A = 4 |X| / size
    for (let bin = 0; bin < size / 2; bin++) {
        const amplitude = 4 * Math.hypot(real[bin], imaginary[bin]) / size;
        levels[bin] = 20 * Math.log10(Math.max(amplitude, 1e-9));
    }
}

// ### Measures ##################################################################

/**
 * The measures of 'count' samples at 'sampleRate': { peakToPeak, mean,
 * rms, frequency } (volts and Hz; frequency NaN when fewer than two
 * periods are seen).
 */
export function measure(samples, start, count, sampleRate) {
    // the extremes, the mean, the RMS
    let low = Infinity;
    let high = -Infinity;
    let sum = 0;
    let squares = 0;
    for (let i = start; i < start + count; i++) {
        const value = samples[i];
        low = Math.min(low, value);
        high = Math.max(high, value);
        sum += value;
        squares += value * value;
    }

    const mean = sum / count;
    const rms = Math.sqrt(squares / count);
    const peakToPeak = high - low;

    // the frequency: the rising crossings of the mean, with a hysteresis of
    // a tenth of the swing (noise does not count), each placed between two
    // samples by interpolation
    const band = peakToPeak * 0.1;
    let armed = false;
    let first = -1;
    let last = -1;
    let crossings = 0;
    for (let i = start + 1; i < start + count; i++) {
        if (samples[i] < mean - band) {
            armed = true;
        }

        const crosses = armed && samples[i - 1] < mean && samples[i] >= mean;
        if (crosses) {
            const where = i - 1 + (mean - samples[i - 1]) / (samples[i] - samples[i - 1]);
            first = first < 0 ? where : first;
            last = where;
            crossings++;
            armed = false;
        }
    }

    const periods = crossings - 1;
    const frequency = periods >= 1 && peakToPeak > 1e-6 ? periods * sampleRate / (last - first) : NaN;
    return { peakToPeak, mean, rms, frequency };
}

// ### Trigger ###################################################################

/**
 * The first sample from 'from' to 'to' where 'samples' crosses 'level' in
 * the direction 'rising' (true: up); -1 when none does.
 */
export function findTrigger(samples, from, to, level, rising) {
    for (let i = Math.max(1, from); i < to; i++) {
        const before = samples[i - 1];
        const now = samples[i];
        const crossesUp = before < level && now >= level;
        const crossesDown = before > level && now <= level;
        const crosses = rising ? crossesUp : crossesDown;
        if (crosses) {
            return i;
        }
    }

    return -1;
}
