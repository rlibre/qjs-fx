/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The 2D view of Surface, as MATLAB's plot: in a window of the plane, the
// curves y = f(x, t), sampled every few pixels and broken where f jumps or
// has no value, and the curves of the equations f(x, y, t) = 0, found on a
// fine grid where f changes sign (marching squares: the line crosses each
// side of a cell whose two ends differ in sign, where linear interpolation
// puts its 0). A grid at the ticks, the axes through 0, a legend.
import { niceTicks, tickText } from "./axes.js";

// The colors of the curves, in turn (MATLAB's).
const CURVE_COLORS = [
    [0, 0.447, 0.741], [0.85, 0.325, 0.098], [0.929, 0.694, 0.125], [0.494, 0.184, 0.556],
    [0.466, 0.674, 0.188], [0.301, 0.745, 0.933], [0.635, 0.078, 0.184],
];

// The curves: their width, the pixels between two samples of y = f(x), the
// side of a cell of the grid of the equations (pixels), larger while they
// move (found again each frame: a third of the values to compute).
const CURVE_WIDTH = 2;
const SAMPLE_STEP = 2;
const CELL = 4;
const ANIMATED_CELL = 7;

// The pixels between two ticks, about; the margin of the labels.
const TICK_SPACING = 90;

export class PlotView {
    /**
     * A view of nothing yet, around the origin.
     */
    constructor() {
        this.formulas = [];          // { evaluate, equation, text }
        this.view = { xmin: -5, xmax: 5, ymin: -3, ymax: 3 };
        this.fitAsked = true;        // fit the view to the formulas at the next draw
        this.dirty = true;           // the curves of the equations must be found again
        this.segments = [];          // by formula: the segments of its equation, Float32Array x1 y1 x2 y2...
    }

    /**
     * The formulas drawn from now, the view fitted to them.
     */
    setFormulas(formulas) {
        this.formulas = formulas;
        this.fitAsked = true;
        this.dirty = true;
    }

    /**
     * The view fitted to the formulas again.
     */
    reset() {
        this.fitAsked = true;
        this.dirty = true;
    }

    /**
     * The view moved by a drag of (dx, dy) pixels in 'rect'.
     */
    pan(dx, dy, rect) {
        const perPixelX = (this.view.xmax - this.view.xmin) / rect.width;
        const perPixelY = (this.view.ymax - this.view.ymin) / rect.height;
        this.view.xmin -= dx * perPixelX;
        this.view.xmax -= dx * perPixelX;
        this.view.ymin += dy * perPixelY;
        this.view.ymax += dy * perPixelY;
        this.dirty = true;
    }

    /**
     * The view zoomed by 'factor' around the pixel (px, py) of 'rect'.
     */
    zoomAt(px, py, factor, rect) {
        const x = this.toX(px, rect);
        const y = this.toY(py, rect);
        const view = this.view;
        view.xmin = x + (view.xmin - x) / factor;
        view.xmax = x + (view.xmax - x) / factor;
        view.ymin = y + (view.ymin - y) / factor;
        view.ymax = y + (view.ymax - y) / factor;
        this.dirty = true;
    }

    // ### Coordinates ###############################################################

    /**
     * The pixel of x in 'rect'.
     */
    toPixelX(x, rect) {
        return rect.x + (x - this.view.xmin) / (this.view.xmax - this.view.xmin) * rect.width;
    }

    /**
     * The pixel of y in 'rect' (up on the screen).
     */
    toPixelY(y, rect) {
        return rect.y + (this.view.ymax - y) / (this.view.ymax - this.view.ymin) * rect.height;
    }

    /**
     * The x of a pixel of 'rect'.
     */
    toX(px, rect) {
        return this.view.xmin + (px - rect.x) / rect.width * (this.view.xmax - this.view.xmin);
    }

    /**
     * The y of a pixel of 'rect'.
     */
    toY(py, rect) {
        return this.view.ymax - (py - rect.y) / rect.height * (this.view.ymax - this.view.ymin);
    }

    /**
     * The view fitted to the formulas in 'rect': x from -5 to 5; y around the
     * values of the curves (their middle 90 %), or, with only equations, as
     * wide as x (squares stay square).
     */
    fit(rect, t) {
        const view = { xmin: -5, xmax: 5, ymin: 0, ymax: 0 };
        const aspect = rect.height / rect.width;
        const values = [];

        // the values of the curves over x
        for (const formula of this.formulas) {
            if (formula.equation) {
                continue;
            }

            for (let i = 0; i <= 200; i++) {
                const y = formula.evaluate(-5 + i / 20, 0, t);
                if (Number.isFinite(y)) {
                    values.push(y);
                }
            }
        }

        // their middle 90 %, with a margin; else the same scale as x
        if (values.length > 0) {
            values.sort((a, b) => a - b);
            const low = values[Math.floor(values.length * 0.05)];
            const high = values[Math.floor(values.length * 0.95)];
            const margin = Math.max((high - low) * 0.15, 0.5);
            view.ymin = low - margin;
            view.ymax = high + margin;
        } else {
            view.ymin = -5 * aspect;
            view.ymax = 5 * aspect;
        }

        this.view = view;
        this.fitAsked = false;
    }

    // ### Drawing ###################################################################

    /**
     * The view in 'rect' at time 't' ('animated': the curves of the
     * equations found again each frame), its labels in 'font'.
     */
    draw(g, rect, font, t, animated) {
        if (this.fitAsked) {
            this.fit(rect, t);
        }

        this.drawGrid(g, rect, font);

        // the curves, kept within the plot
        g.clip(rect.x, rect.y, rect.width, rect.height);
        const cell = animated ? ANIMATED_CELL : CELL;
        const resized = this.lastWidth !== rect.width || this.lastHeight !== rect.height;
        const finer = this.lastCell !== cell;
        if (this.dirty || animated || resized || finer) {
            this.findEquations(rect, t, cell);
            this.lastWidth = rect.width;
            this.lastHeight = rect.height;
            this.lastCell = cell;
        }

        this.formulas.forEach((formula, index) => {
            const [red, green, blue] = CURVE_COLORS[index % CURVE_COLORS.length];
            g.color(red, green, blue);
            if (formula.equation) {
                drawSegments(g, this.segments[index]);
            } else {
                this.drawCurve(g, rect, formula, t);
            }
        });

        g.clip();
        this.drawLegend(g, rect, font);
    }

    /**
     * The grid at the ticks, the axes through 0, the frame, the ticks'
     * values below and left of the plot.
     */
    drawGrid(g, rect, font) {
        const view = this.view;
        const ticksX = niceTicks(view.xmin, view.xmax, Math.max(2, rect.width / TICK_SPACING));
        const ticksY = niceTicks(view.ymin, view.ymax, Math.max(2, rect.height / TICK_SPACING));
        const stepX = ticksX.length > 1 ? ticksX[1] - ticksX[0] : 1;
        const stepY = ticksY.length > 1 ? ticksY[1] - ticksY[0] : 1;
        const right = rect.x + rect.width;
        const bottom = rect.y + rect.height;

        // the white plot, its grid
        g.color(1, 1, 1);
        g.rectangle(rect.x, rect.y, rect.width, rect.height);
        g.color(0.88, 0.88, 0.9);
        for (const tick of ticksX) {
            const px = this.toPixelX(tick, rect);
            g.line(px, rect.y, px, bottom, 1);
        }

        for (const tick of ticksY) {
            const py = this.toPixelY(tick, rect);
            g.line(rect.x, py, right, py, 1);
        }

        // the axes through 0, when in view
        g.color(0.55, 0.55, 0.6);
        const zeroX = this.toPixelX(0, rect);
        const zeroY = this.toPixelY(0, rect);
        if (zeroX > rect.x && zeroX < right) {
            g.line(zeroX, rect.y, zeroX, bottom, 1.5);
        }

        if (zeroY > rect.y && zeroY < bottom) {
            g.line(rect.x, zeroY, right, zeroY, 1.5);
        }

        // the frame, the values
        g.color(0.35, 0.35, 0.4);
        g.line(rect.x, rect.y, right, rect.y, 1);
        g.line(rect.x, bottom, right, bottom, 1);
        g.line(rect.x, rect.y, rect.x, bottom, 1);
        g.line(right, rect.y, right, bottom, 1);
        g.font(font);
        g.color(0.2, 0.2, 0.25);
        for (const tick of ticksX) {
            const text = tickText(tick, stepX);
            g.print(text, this.toPixelX(tick, rect) - font.width(text) / 2, bottom + 6);
        }

        for (const tick of ticksY) {
            const text = tickText(tick, stepY);
            g.print(text, rect.x - font.width(text) - 8, this.toPixelY(tick, rect) - font.lineHeight / 2);
        }
    }

    /**
     * A curve y = f(x, t): sampled every SAMPLE_STEP pixels, a line between
     * two samples unless one has no value or it jumps past the plot (a
     * pole: tan x, 1 / x).
     */
    drawCurve(g, rect, formula, t) {
        let previousX = NaN;
        let previousY = NaN;

        for (let px = rect.x; px <= rect.x + rect.width + SAMPLE_STEP; px += SAMPLE_STEP) {
            const y = formula.evaluate(this.toX(px, rect), 0, t);
            const py = Number.isFinite(y) ? this.toPixelY(y, rect) : NaN;
            const joins = Number.isFinite(previousY) && Number.isFinite(py) && Math.abs(py - previousY) < rect.height;
            if (joins) {
                g.line(previousX, previousY, px, py, CURVE_WIDTH);
            }

            previousX = px;
            previousY = py;
        }
    }

    /**
     * The curves of the equations in 'rect' at time 't': for each, the
     * segments where its function is 0 (marching squares over cells of
     * 'cell' pixels).
     */
    findEquations(rect, t, cell) {
        const columns = Math.ceil(rect.width / cell);
        const rows = Math.ceil(rect.height / cell);
        const values = new Float64Array((columns + 1) * (rows + 1));

        this.segments = this.formulas.map(formula => {
            if (!formula.equation) {
                return null;
            }

            // its values at the corners of the cells
            for (let row = 0; row <= rows; row++) {
                const y = this.toY(rect.y + row * cell, rect);
                for (let column = 0; column <= columns; column++) {
                    values[row * (columns + 1) + column] = formula.evaluate(this.toX(rect.x + column * cell, rect), y, t);
                }
            }

            return marchingSquares(values, columns, rows, rect.x, rect.y, cell);
        });

        this.dirty = false;
    }

    /**
     * The legend at the top right, with more than one formula: each
     * formula's text by a line of its color.
     */
    drawLegend(g, rect, font) {
        if (this.formulas.length < 2) {
            return;
        }

        // its size: the widest text
        const widest = Math.max(...this.formulas.map(formula => font.width(formula.text)));
        const lineHeight = font.lineHeight + 4;
        const width = widest + 50;
        const height = this.formulas.length * lineHeight + 12;
        const x = rect.x + rect.width - width - 12;
        const y = rect.y + 12;

        // its box, then its lines
        g.color(1, 1, 1, 0.92);
        g.rectangle(x, y, width, height, 4);
        g.color(0.7, 0.7, 0.75);
        g.line(x, y, x + width, y, 1);
        g.line(x, y + height, x + width, y + height, 1);
        g.line(x, y, x, y + height, 1);
        g.line(x + width, y, x + width, y + height, 1);
        g.font(font);

        this.formulas.forEach((formula, index) => {
            const lineY = y + 6 + index * lineHeight;
            const [red, green, blue] = CURVE_COLORS[index % CURVE_COLORS.length];
            g.color(red, green, blue);
            g.line(x + 10, lineY + lineHeight / 2, x + 34, lineY + lineHeight / 2, CURVE_WIDTH);
            g.color(0.2, 0.2, 0.25);
            g.print(formula.text, x + 42, lineY);
        });
    }
}

// ### Equations ####################################################################

/**
 * The segments where 'values' (the corners of columns x rows cells of 'cell'
 * pixels, from (left, top)) cross 0: x1 y1 x2 y2 each. In a cell, the line
 * crosses each side whose ends differ in sign; two crossings make a
 * segment, four (a saddle) two segments, in their order round the cell.
 */
function marchingSquares(values, columns, rows, left, top, cell) {
    const segments = [];
    const width = columns + 1;
    const crossings = [];

    // where the side from 'a' to 'b' (values) crosses 0, from (ax, ay) to
    // (bx, by), if it does
    const cross = (a, b, ax, ay, bx, by) => {
        const differ = Number.isFinite(a) && Number.isFinite(b) && (a < 0) !== (b < 0);
        if (differ) {
            const part = a / (a - b);
            crossings.push(ax + (bx - ax) * part, ay + (by - ay) * part);
        }
    };

    for (let row = 0; row < rows; row++) {
        for (let column = 0; column < columns; column++) {
            // the four corners: top left, top right, bottom right, bottom left
            const topLeft = values[row * width + column];
            const topRight = values[row * width + column + 1];
            const bottomRight = values[(row + 1) * width + column + 1];
            const bottomLeft = values[(row + 1) * width + column];

            // most cells are all on one side of 0: nothing to look for there
            const negatives = (topLeft < 0) + (topRight < 0) + (bottomRight < 0) + (bottomLeft < 0);
            const isOneSide = negatives === 0 || negatives === 4;
            if (isOneSide) {
                continue;
            }

            // the crossings of its sides, in order round it
            const x = left + column * cell;
            const y = top + row * cell;
            crossings.length = 0;
            cross(topLeft, topRight, x, y, x + cell, y);
            cross(topRight, bottomRight, x + cell, y, x + cell, y + cell);
            cross(bottomRight, bottomLeft, x + cell, y + cell, x, y + cell);
            cross(bottomLeft, topLeft, x, y + cell, x, y);

            // two of them: a segment; four: two
            for (let i = 0; i + 3 < crossings.length; i += 4) {
                segments.push(crossings[i], crossings[i + 1], crossings[i + 2], crossings[i + 3]);
            }
        }
    }

    return new Float32Array(segments);
}

/**
 * The segments of an equation, in the current color.
 */
function drawSegments(g, segments) {
    for (let i = 0; i < segments.length; i += 4) {
        g.line(segments[i], segments[i + 1], segments[i + 2], segments[i + 3], CURVE_WIDTH);
    }
}
