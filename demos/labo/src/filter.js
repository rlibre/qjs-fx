/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The filter of the Labo: low-pass, high-pass or band-pass, of the first or
// the second order (a band-pass is always of the second), its cutoff (Hz)
// and its Q (second order). Two faces:
//   - the analog filter it stands for, whose response the Bode plot shows
//     (response(): H(s) with s = j f / cutoff);
//   - its digital twin that filters the samples (design(), run()): a biquad
//     made by the bilinear transform (the formulas of R. Bristow-Johnson's
//     "Audio EQ Cookbook" for the second order), the same response as long
//     as the frequencies stay well under half the sample rate.

// The kinds, in the order of the selector.
export const FILTER_TYPES = ["lowpass", "highpass", "bandpass"];

/**
 * The coefficients of the biquad of 'filter' at 'sampleRate':
 * { b0, b1, b2, a1, a2 } (a0 divided out).
 */
export function design(filter, sampleRate) {
    // the cutoff kept under the Nyquist frequency
    const cutoff = Math.min(filter.cutoff, sampleRate * 0.45);
    const isFirstOrder = filter.order === 1 && filter.type !== "bandpass";

    // first order: K = tan(pi fc / fs)
    if (isFirstOrder) {
        const k = Math.tan(Math.PI * cutoff / sampleRate);
        const a1 = (k - 1) / (k + 1);
        if (filter.type === "lowpass") {
            const b0 = k / (1 + k);
            return { b0, b1: b0, b2: 0, a1, a2: 0 };
        }

        const b0 = 1 / (1 + k);
        return { b0, b1: -b0, b2: 0, a1, a2: 0 };
    }

    // second order: the cookbook's w0, alpha
    const w0 = 2 * Math.PI * cutoff / sampleRate;
    const cosine = Math.cos(w0);
    const alpha = Math.sin(w0) / (2 * filter.q);
    const a0 = 1 + alpha;
    const a1 = -2 * cosine / a0;
    const a2 = (1 - alpha) / a0;

    switch (filter.type) {
        case "lowpass": {
            const b1 = (1 - cosine) / a0;
            return { b0: b1 / 2, b1, b2: b1 / 2, a1, a2 };
        }
        case "highpass": {
            const b1 = -(1 + cosine) / a0;
            return { b0: -b1 / 2, b1, b2: -b1 / 2, a1, a2 };
        }
        default: {
            // band-pass, peak gain 1 at the cutoff
            return { b0: alpha / a0, b1: 0, b2: -alpha / a0, a1, a2 };
        }
    }
}

/**
 * 'input' filtered into 'output' ('count' samples, both Float64Arrays) by
 * the biquad 'coefficients', from a rest state (direct form II transposed).
 */
export function run(coefficients, input, output, count) {
    const { b0, b1, b2, a1, a2 } = coefficients;
    let state1 = 0;
    let state2 = 0;

    for (let i = 0; i < count; i++) {
        const x = input[i];
        const y = b0 * x + state1;
        state1 = b1 * x - a1 * y + state2;
        state2 = b2 * x - a2 * y;
        output[i] = y;
    }
}

/**
 * The seconds the filter takes to settle (its output then no longer
 * depends on its rest state): a few time constants, longer for a high Q.
 */
export function settlingTime(filter) {
    const timeConstant = 1 / (2 * Math.PI * filter.cutoff);
    const isSecondOrder = filter.order === 2 || filter.type === "bandpass";
    const quality = isSecondOrder ? Math.max(1, filter.q) : 1;
    return 6 * timeConstant * quality;
}

/**
 * The response of the analog filter at 'frequency' (Hz): { gain (dB),
 * phase (degrees) }.
 */
export function response(filter, frequency) {
    // s = j w, normalized to the cutoff
    const w = frequency / filter.cutoff;
    const isFirstOrder = filter.order === 1 && filter.type !== "bandpass";

    // the numerator and the denominator, as complex numbers [re, im]
    let numerator;
    let denominator;
    if (isFirstOrder) {
        // 1 + s
        denominator = [1, w];
        numerator = filter.type === "lowpass" ? [1, 0] : [0, w];
    } else {
        // s^2 + s / Q + 1 = (1 - w^2) + j w / Q
        denominator = [1 - w * w, w / filter.q];
        const numerators = {
            lowpass: [1, 0],
            highpass: [-w * w, 0],
            bandpass: [0, w / filter.q],
        };
        numerator = numerators[filter.type];
    }

    // gain and phase of numerator / denominator
    const magnitude = Math.hypot(...numerator) / Math.hypot(...denominator);
    const angle = Math.atan2(numerator[1], numerator[0]) - Math.atan2(denominator[1], denominator[0]);
    const gain = 20 * Math.log10(Math.max(magnitude, 1e-12));

    // the phase within -180..180 degrees
    let phase = angle * 180 / Math.PI;
    phase -= 360 * Math.round(phase / 360);
    return { gain, phase };
}
