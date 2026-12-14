/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The drawings of the Labo, each in a Canvas (its origin at the top left of
// the canvas): the oscilloscope (its grid, its traces, its trigger mark, or
// the XY figure), the spectrum and the Bode plot (on a logarithmic
// frequency axis). A trace is a polyline drawn as thin quads in one
// g.triangles call (thousands of g.line calls would cost more), with a
// wider faint copy under it as a glow.
import { COLORS } from "./palette.js";
import { DIVISIONS_X } from "./simulation.js";
import { response } from "./filter.js";

// The divisions up the scope's screen.
const DIVISIONS_Y = 8;

// The width of a trace and of its glow (pixels), the glow's opacity.
const TRACE_WIDTH = 1.6;
const GLOW_WIDTH = 5;
const GLOW_ALPHA = 0.16;

// The frequency axis of the spectrum and of the Bode plot (Hz), its decades.
const LOW_FREQUENCY = 10;
const HIGH_FREQUENCY = 100000;
const DECADES = [10, 100, 1000, 10000, 100000];

// The dB range of the spectrum, of the gain of the Bode plot.
const SPECTRUM_TOP = 20;
const SPECTRUM_BOTTOM = -80;
const GAIN_TOP = 10;
const GAIN_BOTTOM = -60;

// The room of the labels of the plots (pixels): left, bottom, top.
const LABELS_LEFT = 34;
const LABELS_BOTTOM = 18;
const TITLE_HEIGHT = 20;

// The points of a frequency curve.
const CURVE_POINTS = 240;

// The first bin of the spectrum drawn: the bins before it hold what is left
// of the mean (the main lobe of the window around 0 Hz), not the signal.
const FIRST_BIN = 2;

// The room on the right of a plot without and with a scale there (pixels).
const MARGIN_RIGHT = 12;
const SCALE_RIGHT = 40;

// ### Strokes ###################################################################

// The vertices of the strokes, made once, grown when needed.
let strokeVertices = new Float32Array(6 * 2 * 4096);

/**
 * The polyline through 'count' points (xs, ys: arrays of pixels) as quads
 * 'width' wide, in the current color.
 */
function strokePolyline(g, xs, ys, count, width) {
    // room for 6 vertices a segment
    const needed = (count - 1) * 12;
    if (strokeVertices.length < needed) {
        strokeVertices = new Float32Array(needed * 2);
    }

    // each segment: a quad across it
    let at = 0;
    for (let i = 1; i < count; i++) {
        const x1 = xs[i - 1];
        const y1 = ys[i - 1];
        const x2 = xs[i];
        const y2 = ys[i];
        const length = Math.hypot(x2 - x1, y2 - y1) || 1;
        const acrossX = -(y2 - y1) / length * width / 2;
        const acrossY = (x2 - x1) / length * width / 2;
        // two triangles, written in place (no array made per segment)
        const v = strokeVertices;
        v[at] = x1 - acrossX;
        v[at + 1] = y1 - acrossY;
        v[at + 2] = x1 + acrossX;
        v[at + 3] = y1 + acrossY;
        v[at + 4] = x2 + acrossX;
        v[at + 5] = y2 + acrossY;
        v[at + 6] = x1 - acrossX;
        v[at + 7] = y1 - acrossY;
        v[at + 8] = x2 + acrossX;
        v[at + 9] = y2 + acrossY;
        v[at + 10] = x2 - acrossX;
        v[at + 11] = y2 - acrossY;
        at += 12;
    }

    if (at > 0) {
        g.triangles(strokeVertices.subarray(0, at));
    }
}

/**
 * A trace of 'color': its glow, then itself.
 */
function drawTrace(g, xs, ys, count, color) {
    const [red, green, blue] = color;
    g.color(red, green, blue, GLOW_ALPHA);
    strokePolyline(g, xs, ys, count, GLOW_WIDTH);
    g.color(red, green, blue, 1);
    strokePolyline(g, xs, ys, count, TRACE_WIDTH);
}

/**
 * 'text' at (x, y), in 'color' and 'font'; 'align': "left", "center",
 * "right" of x.
 */
function label(g, font, text, x, y, color, align = "left") {
    const width = font.width(text);
    const offsets = { left: 0, center: width / 2, right: width };
    const [red, green, blue] = color;
    g.font(font);
    g.color(red, green, blue, 1);
    g.print(text, Math.round(x - offsets[align]), Math.round(y));
}

// ### The oscilloscope ##########################################################

// The points of the traces, made once.
const traceXs = new Float64Array(8192);
const traceYs = new Float64Array(8192);

/**
 * The screen of the scope in a canvas of 'width' x 'height': its grid,
 * then the three traces of 'shown' (simulateScope()'s, over the buffers of
 * 'simulation') or the XY figure, the trigger mark, the scales.
 */
export function drawScope(g, width, height, font, simulation, shown, settings) {
    // the screen and its grid, the middle lines brighter
    setColor(g, COLORS.screenDeep);
    g.rectangle(0, 0, width, height, 6);
    for (let i = 1; i < DIVISIONS_X; i++) {
        const x = width * i / DIVISIONS_X;
        setColor(g, i === DIVISIONS_X / 2 ? COLORS.lineBright : COLORS.line);
        g.line(x, 0, x, height, 1);
    }

    for (let j = 1; j < DIVISIONS_Y; j++) {
        const y = height * j / DIVISIONS_Y;
        setColor(g, j === DIVISIONS_Y / 2 ? COLORS.lineBright : COLORS.line);
        g.line(0, y, width, y, 1);
    }

    // the traces, or the XY figure
    const scope = settings.scope;
    if (scope.xy) {
        drawXy(g, width, height, simulation, shown, scope);
    } else {
        const signals = [
            [simulation.first, scope.voltsPerDivision[0], COLORS.channel1],
            [simulation.second, scope.voltsPerDivision[1], COLORS.channel2],
            [simulation.filtered, scope.voltsPerDivision[0], COLORS.filtered],
        ];
        for (const [samples, voltsPerDivision, color] of signals) {
            drawSamples(g, width, height, samples, shown, voltsPerDivision, color);
        }

        drawTriggerMark(g, height, font, scope);
    }

    // the scales along the top
    const time = formatTime(scope.timePerDivision);
    label(g, font, `V1 ${formatVolts(scope.voltsPerDivision[0])}/div`, 10, 6, COLORS.channel1);
    label(g, font, `V2 ${formatVolts(scope.voltsPerDivision[1])}/div`, 110, 6, COLORS.channel2);
    label(g, font, `F ${formatVolts(scope.voltsPerDivision[0])}/div`, 210, 6, COLORS.filtered);
    const status = shown.triggered ? "déclenché" : "libre";
    label(g, font, `${time}/div · ${status}`, width - 10, 6, COLORS.dimText, "right");
}

/**
 * One signal across the screen: at most two points a pixel (the minimum
 * and the maximum of the samples of each column when there are more).
 */
function drawSamples(g, width, height, samples, shown, voltsPerDivision, color) {
    const middle = height / 2;
    const pixelsPerVolt = height / DIVISIONS_Y / voltsPerDivision;
    const columns = Math.floor(width);
    let count = 0;

    if (shown.count <= columns * 2) {
        // few samples: each one
        for (let i = 0; i < shown.count; i++) {
            traceXs[count] = width * i / (shown.count - 1);
            traceYs[count] = middle - samples[shown.start + i] * pixelsPerVolt;
            count++;
        }
    } else {
        // many: the low and the high of each column, in the order they come
        for (let column = 0; column < columns; column++) {
            const from = shown.start + Math.floor(shown.count * column / columns);
            const to = shown.start + Math.floor(shown.count * (column + 1) / columns);
            let low = Infinity;
            let high = -Infinity;
            for (let i = from; i < to; i++) {
                low = Math.min(low, samples[i]);
                high = Math.max(high, samples[i]);
            }

            const goesUp = samples[to - 1] >= samples[from];
            traceXs[count] = column;
            traceYs[count] = middle - (goesUp ? low : high) * pixelsPerVolt;
            traceXs[count + 1] = column + 0.5;
            traceYs[count + 1] = middle - (goesUp ? high : low) * pixelsPerVolt;
            count += 2;
        }
    }

    // kept within the screen (a trace far out would draw long quads)
    for (let i = 0; i < count; i++) {
        traceYs[i] = Math.min(height + 4, Math.max(-4, traceYs[i]));
    }

    drawTrace(g, traceXs, traceYs, count, color);
}

/**
 * The XY figure: the first channel across, the second up (Lissajous).
 */
function drawXy(g, width, height, simulation, shown, scope) {
    const pixelsPerVoltX = width / DIVISIONS_X / scope.voltsPerDivision[0];
    const pixelsPerVoltY = height / DIVISIONS_Y / scope.voltsPerDivision[1];
    const count = Math.min(shown.count, traceXs.length);
    for (let i = 0; i < count; i++) {
        traceXs[i] = width / 2 + simulation.first[shown.start + i] * pixelsPerVoltX;
        traceYs[i] = height / 2 - simulation.second[shown.start + i] * pixelsPerVoltY;
    }

    drawTrace(g, traceXs, traceYs, count, COLORS.channel1);
}

/**
 * The mark of the trigger: at its level on the left edge, at its moment
 * (a division in) at the top.
 */
function drawTriggerMark(g, height, font, scope) {
    const index = scope.triggerSource === "second" ? 1 : 0;
    const color = index === 0 ? COLORS.channel1 : COLORS.channel2;
    const pixelsPerVolt = height / DIVISIONS_Y / scope.voltsPerDivision[index];
    const y = height / 2 - scope.triggerLevel * pixelsPerVolt;
    setColor(g, color);
    g.triangles(new Float32Array([0, y - 5, 9, y, 0, y + 5]));
    label(g, font, "T", 12, y - 8, color);
}

// ### The frequency plots #######################################################

/**
 * The x of 'frequency' on a logarithmic axis 'width' wide from 'left'.
 */
function frequencyX(frequency, left, width) {
    const span = Math.log10(HIGH_FREQUENCY / LOW_FREQUENCY);
    return left + width * Math.log10(frequency / LOW_FREQUENCY) / span;
}

/**
 * The frame of a frequency plot: its title, its decades, its horizontal
 * lines and their labels ('values' from top to bottom, 'unit').
 * Returns its plotting area { left, top, width, height }.
 */
function drawFrequencyFrame(g, width, height, font, title, values, right = MARGIN_RIGHT) {
    // the panel, the title
    setColor(g, COLORS.screenDeep);
    g.rectangle(0, 0, width, height, 6);
    label(g, font, title, 10, 3, COLORS.text);

    // the area of the curves
    const area = { left: LABELS_LEFT, top: TITLE_HEIGHT + 4, width: width - LABELS_LEFT - right,
                   height: height - TITLE_HEIGHT - LABELS_BOTTOM - 8 };

    // the decades
    for (const decade of DECADES) {
        const x = frequencyX(decade, area.left, area.width);
        setColor(g, COLORS.line);
        g.line(x, area.top, x, area.top + area.height, 1);
        label(g, font, formatFrequency(decade), x, area.top + area.height + 3, COLORS.dimText, "center");
    }

    // the levels
    values.forEach((value, index) => {
        const y = area.top + area.height * index / (values.length - 1);
        setColor(g, COLORS.line);
        g.line(area.left, y, area.left + area.width, y, 1);
        label(g, font, String(value), area.left - 4, y - font.lineHeight / 2, COLORS.dimText, "right");
    });

    return area;
}

/**
 * The spectrum of the three signals (simulation.levels, bins of
 * 'binWidth' Hz) on a logarithmic axis, in dBV.
 */
export function drawSpectrum(g, width, height, font, simulation, binWidth) {
    const values = [20, 0, -20, -40, -60, -80];
    const area = drawFrequencyFrame(g, width, height, font, "Spectre (FFT 4096, Hann) — dBV", values,
                                    SCALE_RIGHT / 2);
    const colors = [COLORS.channel1, COLORS.channel2, COLORS.filtered];

    // each signal: its highest bin in each pixel column of the axis
    simulation.levels.forEach((levels, index) => {
        const columns = Math.floor(area.width);
        let count = 0;
        for (let column = 0; column < columns; column++) {
            // below the first bin drawn, nothing is measured: the curve
            // starts there
            const low = frequencyAt(column, area.width);
            const high = frequencyAt(column + 1, area.width);
            if (high < FIRST_BIN * binWidth) {
                continue;
            }

            const firstBin = Math.max(FIRST_BIN, Math.floor(low / binWidth));
            const lastBin = Math.min(levels.length - 1, Math.max(firstBin, Math.floor(high / binWidth)));
            let level = SPECTRUM_BOTTOM;
            for (let bin = firstBin; bin <= lastBin; bin++) {
                level = Math.max(level, levels[bin]);
            }

            const clamped = Math.min(SPECTRUM_TOP, Math.max(SPECTRUM_BOTTOM, level));
            traceXs[count] = area.left + column;
            traceYs[count] = area.top + area.height * (SPECTRUM_TOP - clamped) / (SPECTRUM_TOP - SPECTRUM_BOTTOM);
            count++;
        }

        drawTrace(g, traceXs, traceYs, count, colors[index]);
    });
}

// The curves of the Bode plot, kept from an image to the next.
const bode = {
    key: "",                   // the filter and the area they were computed for
    gainXs: new Float64Array(CURVE_POINTS),
    gainYs: new Float64Array(CURVE_POINTS),
    phaseXs: new Float64Array(CURVE_POINTS),
    phaseYs: new Float64Array(CURVE_POINTS),
};

/**
 * The gain and the phase of 'filter' along the axis of 'area', into 'bode'.
 */
function computeBode(filter, area) {
    const span = Math.log10(HIGH_FREQUENCY / LOW_FREQUENCY);
    for (let i = 0; i < CURVE_POINTS; i++) {
        const share = i / (CURVE_POINTS - 1);
        const frequency = LOW_FREQUENCY * 10 ** (span * share);
        const { gain, phase } = response(filter, frequency);
        const clamped = Math.min(GAIN_TOP, Math.max(GAIN_BOTTOM, gain));
        bode.gainXs[i] = area.left + area.width * share;
        bode.gainYs[i] = area.top + area.height * (GAIN_TOP - clamped) / (GAIN_TOP - GAIN_BOTTOM);
        bode.phaseXs[i] = bode.gainXs[i];
        bode.phaseYs[i] = area.top + area.height * (180 - phase) / 360;
    }
}

/**
 * The frequency at 'column' pixels along an axis 'width' wide.
 */
function frequencyAt(column, width) {
    const span = Math.log10(HIGH_FREQUENCY / LOW_FREQUENCY);
    return LOW_FREQUENCY * 10 ** (span * column / width);
}

/**
 * The response of the analog filter: its gain (dB, the left scale) and its
 * phase (degrees, from 180 at the top to -180 at the bottom), its cutoff.
 */
export function drawBode(g, width, height, font, filter) {
    const values = [10, -4, -18, -32, -46, -60];
    const area = drawFrequencyFrame(g, width, height, font, "Réponse du filtre (Bode) — gain et phase", values,
                                    SCALE_RIGHT);

    // the scale of the phase, on the right
    const phases = ["180°", "90°", "0°", "-90°", "-180°"];
    phases.forEach((text, index) => {
        const y = area.top + area.height * index / (phases.length - 1) - font.lineHeight / 2;
        label(g, font, text, area.left + area.width + 4, y, COLORS.accent);
    });

    // its curves, computed again only when the filter or the area changed
    const key = JSON.stringify([filter, area]);
    if (bode.key !== key) {
        computeBode(filter, area);
        bode.key = key;
    }

    drawTrace(g, bode.phaseXs, bode.phaseYs, CURVE_POINTS, COLORS.accent);
    drawTrace(g, bode.gainXs, bode.gainYs, CURVE_POINTS, COLORS.filtered);

    // the cutoff, dashed
    const x = frequencyX(filter.cutoff, area.left, area.width);
    setColor(g, COLORS.filtered);
    for (let y = area.top; y < area.top + area.height; y += 8) {
        g.line(x, y, x, Math.min(y + 4, area.top + area.height), 1);
    }

    label(g, font, "gain", area.left + 6, area.top + 2, COLORS.filtered);
    label(g, font, "phase", area.left + 46, area.top + 2, COLORS.accent);
}

// ### Formats ###################################################################

/**
 * g.color() from a color of the palette.
 */
function setColor(g, color) {
    g.color(color[0], color[1], color[2], color[3] ?? 1);
}

/**
 * A number with a French decimal comma and 'digits' decimals.
 */
export function decimal(value, digits) {
    return value.toFixed(digits).replace(".", ",");
}

/**
 * The decimals that show a value with three significant digits: 2 under
 * 10, 1 under 100, else 0.
 */
function threeDigits(value) {
    if (value >= 100) {
        return 0;
    }

    return value >= 10 ? 1 : 2;
}

/**
 * A frequency: "250 Hz", "1,59 kHz".
 */
export function formatFrequency(frequency) {
    // from 999.5 Hz on, in kHz (else 999.7 Hz would read "1000 Hz")
    if (frequency >= 999.5) {
        const kilo = frequency / 1000;
        return `${decimal(kilo, threeDigits(kilo))} kHz`;
    }

    return `${decimal(frequency, threeDigits(frequency))} Hz`;
}

/**
 * A duration: "200 µs", "5 ms", "1 s".
 */
export function formatTime(seconds) {
    if (seconds >= 1) {
        return `${decimal(seconds, 0)} s`;
    }

    if (seconds >= 1e-3) {
        return `${decimal(seconds * 1e3, 0)} ms`;
    }

    return `${decimal(seconds * 1e6, 0)} µs`;
}

/**
 * A voltage: "500 mV", "2 V", "1,41 V".
 */
export function formatVolts(volts) {
    if (Math.abs(volts) < 1 && volts !== 0) {
        return `${decimal(volts * 1000, 0)} mV`;
    }

    const digits = Number.isInteger(volts) ? 0 : 2;
    return `${decimal(volts, digits)} V`;
}
