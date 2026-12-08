/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// What the two views of Surface share: the ticks of an axis (round values:
// 1, 2 or 5 times a power of ten, as a plot's), their text, and the
// colormaps.

/**
 * The ticks of an axis from 'min' to 'max', about 'count' of them: round
 * values within the range, in order.
 */
export function niceTicks(min, max, count) {
    // the step: the round value nearest the range over 'count'
    const range = max - min;
    if (!(range > 0) || !Number.isFinite(range)) {
        return [min];
    }

    const rough = range / count;
    const power = 10 ** Math.floor(Math.log10(rough));
    const scaled = rough / power;
    let step = 10 * power;
    if (scaled < 1.5) {
        step = power;
    } else if (scaled < 3.5) {
        step = 2 * power;
    } else if (scaled < 7.5) {
        step = 5 * power;
    }

    // the multiples of the step within the range
    const ticks = [];
    const first = Math.ceil(min / step - 1e-9) * step;
    for (let value = first; value <= max + step * 1e-9; value += step) {
        ticks.push(Math.abs(value) < step * 1e-9 ? 0 : value);
    }

    return ticks;
}

/**
 * The text of a tick: as few decimals as the ticks' step needs.
 */
export function tickText(value, step) {
    const decimals = Math.max(0, Math.min(6, -Math.floor(Math.log10(step) + 1e-9)));
    return value.toFixed(decimals);
}

// The colormaps: their name and colors, evenly spread from the lowest value
// to the highest.
export const COLORMAPS = [
    {
        name: "parula",
        colors: [[0.21, 0.17, 0.53], [0.08, 0.39, 0.87], [0.03, 0.6, 0.82], [0.24, 0.75, 0.6],
                 [0.73, 0.76, 0.22], [0.99, 0.74, 0.24], [0.98, 0.98, 0.06]],
    },
    {
        name: "jet",
        colors: [[0, 0, 0.55], [0, 0, 1], [0, 1, 1], [1, 1, 0], [1, 0, 0], [0.5, 0, 0]],
    },
    {
        name: "viridis",
        colors: [[0.27, 0, 0.33], [0.23, 0.32, 0.55], [0.13, 0.57, 0.55], [0.37, 0.79, 0.38], [0.99, 0.91, 0.14]],
    },
    {
        name: "magma",
        colors: [[0, 0, 0.02], [0.23, 0.06, 0.44], [0.55, 0.16, 0.51], [0.87, 0.29, 0.41], [0.99, 0.63, 0.38],
                 [0.99, 0.99, 0.75]],
    },
];

/**
 * The color of 'value' (0..1, clamped) in the colormap 'colors', into
 * 'out' (r, g, b at 'at'): blended between its two nearest colors.
 */
export function colorAt(colors, value, out, at) {
    const clamped = Math.min(1, Math.max(0, value));
    const scaled = clamped * (colors.length - 1);
    const index = Math.min(colors.length - 2, Math.floor(scaled));
    const part = scaled - index;
    const low = colors[index];
    const high = colors[index + 1];
    out[at] = low[0] + (high[0] - low[0]) * part;
    out[at + 1] = low[1] + (high[1] - low[1]) * part;
    out[at + 2] = low[2] + (high[2] - low[2]) * part;
}
