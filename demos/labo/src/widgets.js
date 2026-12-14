/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Two components of the Labo, made on stdlib/ui's Component:
//   - Segmented: a row of choices, one of them selected (the waveforms, the
//     kinds of filter...), each a text or a small drawing;
//   - VuMeter: a level in segments (green, yellow, red), its peak held a
//     moment, its value in dB.
import { Component, setColor, drawText, textSize } from "stdlib/ui";
import { COLORS } from "./palette.js";

// ### Segmented #################################################################

// The height of a row of choices, the room between two (pixels).
const SEGMENT_HEIGHT = 24;
const SEGMENT_GAP = 4;

export class Segmented extends Component {
    /**
     * Component's options, items ({ text } or { draw(g, x, y, width,
     * height) }, the drawing in the current color), selected (an index),
     * itemWidth (pixels), color (the selected one's background), textColor
     * of the selected one, onSelect(index).
     */
    constructor(options = {}) {
        super(options);
        this.items = options.items ?? [];
        this.selectedIndex = options.selected ?? 0;
        this.itemWidth = options.itemWidth ?? 30;
        this.selectedColor = options.color ?? COLORS.accent;
        this.selectedTextColor = options.textColor ?? COLORS.dark;
        this.onSelectHandler = options.onSelect ?? null;
    }

    styleKinds() {
        return ["Component", "Segmented"];
    }

    get interactive() {
        return true;
    }

    get focusable() {
        return true;
    }

    get selected() {
        return this.selectedIndex;
    }

    set selected(index) {
        this.selectedIndex = index;
    }

    measure() {
        const count = this.items.length;
        return { width: count * this.itemWidth + (count - 1) * SEGMENT_GAP, height: SEGMENT_HEIGHT };
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const { x, y } = this.bounds;

        this.items.forEach((item, index) => {
            // its background: the color when selected
            const left = x + index * (this.itemWidth + SEGMENT_GAP);
            const isSelected = index === this.selectedIndex;
            setColor(g, isSelected ? this.selectedColor : COLORS.raised);
            g.rectangle(left, y, this.itemWidth, SEGMENT_HEIGHT, 5);

            // its text or its drawing, centered
            const color = isSelected ? this.selectedTextColor : COLORS.text;
            if (item.text !== undefined) {
                const size = textSize(style, item.text);
                drawText(g, { ...style, textColor: color }, item.text, left + (this.itemWidth - size.width) / 2, y,
                         SEGMENT_HEIGHT);
            } else {
                setColor(g, color);
                item.draw(g, left + 5, y + 5, this.itemWidth - 10, SEGMENT_HEIGHT - 10);
            }
        });
    }

    /**
     * Selects 'index', said to onSelect when it changed.
     */
    select(index) {
        const inRange = index >= 0 && index < this.items.length;
        if (inRange && index !== this.selectedIndex) {
            this.selectedIndex = index;
            this.onSelectHandler?.(index);
        }
    }

    onPress(x) {
        const index = Math.floor((x - this.bounds.x) / (this.itemWidth + SEGMENT_GAP));
        this.select(index);
    }

    onKey(key) {
        const moves = { left: -1, right: 1 };
        const isMove = key in moves;
        if (isMove) {
            this.select(this.selectedIndex + moves[key]);
        }

        return isMove;
    }
}

// ### VuMeter ###################################################################

// The segments, their size (pixels), the dB range they show, where yellow and
// red start (shares of the range).
const VU_SEGMENTS = 20;
const VU_SEGMENT_WIDTH = 7;
const VU_SEGMENT_GAP = 2;
const VU_HEIGHT = 12;
const VU_BOTTOM_DB = -40;
const VU_TOP_DB = 20;
const VU_YELLOW = 0.7;
const VU_RED = 0.88;

// How long the peak is held (seconds), then how fast it falls (dB a second).
const PEAK_HOLD = 1;
const PEAK_FALL = 20;

// The width of the name before the segments, of the value after them.
const VU_NAME_WIDTH = 22;
const VU_VALUE_WIDTH = 56;

export class VuMeter extends Component {
    /**
     * Component's options and name (written before it).
     */
    constructor(options = {}) {
        super(options);
        this.name = options.name ?? "";
        this.level = VU_BOTTOM_DB;     // dB
        this.peak = VU_BOTTOM_DB;      // dB, held then falling
        this.peakAge = 0;              // seconds since the peak was reached
    }

    styleKinds() {
        return ["Component", "VuMeter"];
    }

    measure() {
        const segments = VU_SEGMENTS * (VU_SEGMENT_WIDTH + VU_SEGMENT_GAP);
        return { width: VU_NAME_WIDTH + segments + VU_VALUE_WIDTH, height: VU_HEIGHT + 4 };
    }

    /**
     * The level of now, in dB; 'dt' the seconds since the last one (the peak
     * held, then falling).
     */
    update(level, dt) {
        this.level = level;
        this.peakAge += dt;

        // a new peak, or the old one held, then falling
        if (level >= this.peak) {
            this.peak = level;
            this.peakAge = 0;
        } else if (this.peakAge > PEAK_HOLD) {
            this.peak = Math.max(level, this.peak - PEAK_FALL * dt);
        }
    }

    drawContent(g) {
        const style = this.resolvedStyle();
        const { x, y, height } = this.bounds;
        const top = y + (height - VU_HEIGHT) / 2;
        const lit = (this.level - VU_BOTTOM_DB) / (VU_TOP_DB - VU_BOTTOM_DB);
        const peakShare = (this.peak - VU_BOTTOM_DB) / (VU_TOP_DB - VU_BOTTOM_DB);
        const peakSegment = Math.min(VU_SEGMENTS - 1, Math.floor(peakShare * VU_SEGMENTS));

        // the name
        drawText(g, { ...style, textColor: COLORS.dimText }, this.name, x, y, height);

        // the segments: lit up to the level, the peak's lit too; green,
        // yellow, red along the scale
        for (let i = 0; i < VU_SEGMENTS; i++) {
            const share = i / VU_SEGMENTS;
            const color = segmentColor(share);
            const isLit = share < lit || i === peakSegment;
            g.color(color[0], color[1], color[2], isLit ? 1 : 0.16);
            g.rectangle(x + VU_NAME_WIDTH + i * (VU_SEGMENT_WIDTH + VU_SEGMENT_GAP), top, VU_SEGMENT_WIDTH,
                        VU_HEIGHT, 2);
        }

        // the value
        const text = `${this.level.toFixed(1).replace(".", ",")} dBV`;
        const size = textSize(style, text);
        drawText(g, style, text, x + this.bounds.width - size.width, y, height);
    }
}

/**
 * The color of a segment at 'share' of the scale.
 */
function segmentColor(share) {
    if (share >= VU_RED) {
        return COLORS.filtered;
    }

    return share >= VU_YELLOW ? COLORS.channel1 : COLORS.channel2;
}

// ### The drawings of the waveforms #############################################

/**
 * A drawing of the waveform 'kind' in (x, y, width, height), in the current
 * color: for a Segmented.
 */
export function waveformDrawing(kind) {
    const shapes = {
        sine: (g, x, y, width, height) => {
            let previousX = x;
            let previousY = y + height / 2;
            for (let i = 1; i <= 16; i++) {
                const nextX = x + width * i / 16;
                const nextY = y + height / 2 - Math.sin(2 * Math.PI * i / 16) * height / 2;
                g.line(previousX, previousY, nextX, nextY, 1.6);
                previousX = nextX;
                previousY = nextY;
            }
        },
        square: (g, x, y, width, height) => {
            polyline(g, [x, y + height, x, y, x + width / 2, y, x + width / 2, y + height, x + width, y + height,
                         x + width, y]);
        },
        triangle: (g, x, y, width, height) => {
            polyline(g, [x, y + height, x + width / 2, y, x + width, y + height]);
        },
        sawtooth: (g, x, y, width, height) => {
            polyline(g, [x, y + height, x + width, y, x + width, y + height]);
        },
        noise: (g, x, y, width, height) => {
            const values = [0.5, 0.1, 0.8, 0.3, 0.95, 0.2, 0.6, 0.05, 0.7, 0.4];
            const points = values.flatMap((value, i) => [x + width * i / (values.length - 1), y + height * value]);
            polyline(g, points);
        },
    };
    return { draw: shapes[kind] };
}

/**
 * The lines through 'points' (x, y, x, y...).
 */
function polyline(g, points) {
    for (let i = 2; i < points.length; i += 2) {
        g.line(points[i - 2], points[i - 1], points[i], points[i + 1], 1.6);
    }
}

/**
 * A drawing of an edge of the trigger: rising or falling.
 */
export function edgeDrawing(rising) {
    return {
        draw: (g, x, y, width, height) => {
            const low = y + height;
            const middle = x + width / 2;
            const start = rising ? low : y;
            const end = rising ? y : low;
            polyline(g, [x, start, middle, start, middle, end, x + width, end]);
        },
    };
}
