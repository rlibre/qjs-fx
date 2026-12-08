/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The 3D view of Surface: z = f(x, y, t) over a grid, as MATLAB's surf. All
// in 2D: the points are turned and tilted here (no perspective, as MATLAB's
// default), the squares of the grid sorted from the farthest to the nearest
// (the painter's algorithm: no depth buffer) and drawn in that order, each
// two triangles colored by height and its four edges (thin quads in black),
// in one g.triangles. Behind them, the box of the axes: its floor and its two
// far walls, with grid lines at the ticks; around them, the ticks' values,
// and a colorbar.
//
// The view: x and y from -range to range, z from its lowest to its highest
// value stretched to ZSCALE; the box turned by 'turn' around the vertical and
// tilted by 'tilt' (radians), its size times 'zoom'.
import { niceTicks, tickText, COLORMAPS, colorAt } from "./axes.js";

// The height of the box over its width (each of x and y spans 2).
const ZSCALE = 0.75;

// The edges of the squares: their width (pixels), their alpha.
const EDGE_WIDTH = 0.8;
const EDGE_ALPHA = 0.45;

// The colorbar: its width, its distance from the plot, its steps.
const COLORBAR_WIDTH = 16;
const COLORBAR_MARGIN = 70;
const COLORBAR_STEPS = 48;

// The vertices a square takes: two triangles, then four edges of two each.
const VERTICES_PER_SQUARE = 6 + 4 * 6;

// Where the square across each edge of a square is, in rows and columns: its
// edges go round it as its corners do (the previous row, the next column,
// the next row, the previous column).
const EDGE_ROW_STEPS = [-1, 0, 1, 0];
const EDGE_COLUMN_STEPS = [0, 1, 0, -1];

export class SurfaceView {
    /**
     * A view of nothing yet, seen from the front left, a little above.
     */
    constructor() {
        this.turn = -0.65;
        this.tilt = 0.5;
        this.zoom = 1;
        this.size = 40;              // squares along x and y
        this.range = 3;              // x and y from -range to range
        this.colormap = 0;           // index in COLORMAPS
        this.mesh = true;            // the edges of the squares
        this.colorbar = true;
        this.evaluate = null;        // (x, y, t) => z
        this.dirty = true;           // the geometry must be made again
        this.heights = new Float64Array(0);
        this.positions = new Float32Array(0);
        this.colors = new Float32Array(0);
        this.zmin = 0;
        this.zmax = 1;
    }

    /**
     * The function of the surface from now.
     */
    setFunction(evaluate) {
        this.evaluate = evaluate;
        this.dirty = true;
    }

    /**
     * The view turned by a drag of (dx, dy) pixels.
     */
    rotate(dx, dy) {
        this.turn -= dx * 0.008;
        this.tilt = Math.min(1.5, Math.max(0.02, this.tilt + dy * 0.008));
        this.dirty = true;
    }

    /**
     * The view zoomed by 'factor', kept within reason.
     */
    zoomBy(factor) {
        this.zoom = Math.min(4, Math.max(0.3, this.zoom * factor));
        this.dirty = true;
    }

    // ### Geometry ##################################################################

    /**
     * The heights of the grid at time 't' (NaN where f has no value), and
     * their lowest and highest values.
     */
    computeHeights(t) {
        const count = this.size + 1;
        if (this.heights.length !== count * count) {
            this.heights = new Float64Array(count * count);
        }

        let zmin = Infinity;
        let zmax = -Infinity;
        for (let row = 0; row < count; row++) {
            const y = -this.range + 2 * this.range * row / this.size;
            for (let column = 0; column < count; column++) {
                const x = -this.range + 2 * this.range * column / this.size;
                const z = this.evaluate(x, y, t);
                const isValue = Number.isFinite(z);
                this.heights[row * count + column] = isValue ? z : NaN;
                if (isValue) {
                    zmin = Math.min(zmin, z);
                    zmax = Math.max(zmax, z);
                }
            }
        }

        // a flat surface still gets a box of some height
        if (!(zmax > zmin)) {
            zmin = Number.isFinite(zmin) ? zmin - 1 : -1;
            zmax = zmin + 2;
        }

        this.zmin = zmin;
        this.zmax = zmax;
    }

    /**
     * The projection of the box in 'rect': { project(X, Y, Z) => [x, y,
     * depth] } for X, Y in -1..1 and Z in -ZSCALE..ZSCALE (depth: larger is
     * farther).
     */
    projection(rect) {
        const cosTurn = Math.cos(this.turn);
        const sinTurn = Math.sin(this.turn);
        const cosTilt = Math.cos(this.tilt);
        const sinTilt = Math.sin(this.tilt);
        const scale = Math.min(rect.width, rect.height) * 0.36 * this.zoom;
        const centerX = rect.x + rect.width / 2;
        const centerY = rect.y + rect.height / 2;

        return (X, Y, Z) => {
            const turnedX = X * cosTurn - Y * sinTurn;
            const turnedY = X * sinTurn + Y * cosTurn;
            const up = Z * cosTilt - turnedY * sinTilt;

            // the viewer is on the side of +turnedY, above: a point is the
            // nearer the larger turnedY and Z are, so its depth is minus that
            const nearness = turnedY * cosTilt + Z * sinTilt;
            return [centerX + turnedX * scale, centerY - up * scale, -nearness];
        };
    }

    /**
     * The triangles of the surface in 'rect' at time 't': positions and
     * colors of the squares from the farthest to the nearest.
     */
    build(rect, t) {
        this.computeHeights(t);
        const count = this.size + 1;
        const project = this.projection(rect);
        const span = this.zmax - this.zmin;
        const colormap = COLORMAPS[this.colormap].colors;

        // each point: where it is on the screen, how far, its color
        const screenX = new Float32Array(count * count);
        const screenY = new Float32Array(count * count);
        const depths = new Float32Array(count * count);
        const pointColors = new Float32Array(count * count * 3);

        for (let i = 0; i < count * count; i++) {
            const column = i % count;
            const row = Math.floor(i / count);
            const level = (this.heights[i] - this.zmin) / span;
            const [x, y, depth] = project(column / this.size * 2 - 1, row / this.size * 2 - 1, (level * 2 - 1) * ZSCALE);
            screenX[i] = x;
            screenY[i] = y;
            depths[i] = depth;
            colorAt(colormap, level, pointColors, i * 3);
        }

        // the squares with four values (their number: row * size + column),
        // from the farthest to the nearest
        const squares = [];
        const distances = [];
        for (let row = 0; row < this.size; row++) {
            for (let column = 0; column < this.size; column++) {
                const corners = [row * count + column, row * count + column + 1,
                                 (row + 1) * count + column + 1, (row + 1) * count + column];
                const isWhole = corners.every(corner => !Number.isNaN(this.heights[corner]));
                if (isWhole) {
                    squares.push({ number: row * this.size + column, row, column, corners });
                    distances.push(corners.reduce((sum, corner) => sum + depths[corner], 0));
                }
            }
        }

        const order = squares.map((square, index) => index);
        order.sort((a, b) => distances[b] - distances[a]);

        // each square's place in that order (-1: not drawn)
        const ranks = new Int32Array(this.size * this.size).fill(-1);
        order.forEach((index, rank) => {
            ranks[squares[index].number] = rank;
        });

        // room for all the edges (only about half are drawn, see below)
        const roomCount = squares.length * (this.mesh ? VERTICES_PER_SQUARE : 6);
        if (this.positions.length < roomCount * 2) {
            this.positions = new Float32Array(roomCount * 2);
            this.colors = new Float32Array(roomCount * 4);
        }

        // their triangles, then their edges: an edge between two squares
        // only by the later one, which covers the earlier one's side of it
        const writer = { at: 0, positions: this.positions, colors: this.colors };
        order.forEach((index, rank) => {
            const square = squares[index];
            const corners = square.corners;
            putSquare(writer, corners, screenX, screenY, pointColors);
            if (!this.mesh) {
                return;
            }

            for (let edge = 0; edge < 4; edge++) {
                const across = this.rankAcross(ranks, square, edge);
                const isLater = across < rank;
                if (isLater) {
                    putEdge(writer, corners[edge], corners[(edge + 1) % 4], screenX, screenY);
                }
            }
        });

        this.vertexCount = writer.at;
        this.project = project;
        this.dirty = false;
    }

    /**
     * The place in the drawing order ('ranks') of the square across the edge
     * 'edge' of 'square' (EDGE_ROW_STEPS, EDGE_COLUMN_STEPS): -1 when there
     * is none.
     */
    rankAcross(ranks, square, edge) {
        const row = square.row + EDGE_ROW_STEPS[edge];
        const column = square.column + EDGE_COLUMN_STEPS[edge];
        const isInside = row >= 0 && row < this.size && column >= 0 && column < this.size;
        return isInside ? ranks[row * this.size + column] : -1;
    }

    // ### Drawing ###################################################################

    /**
     * The view in 'rect' at time 't' ('animated': made again each frame),
     * its labels in 'font'.
     */
    draw(g, rect, font, t, animated) {
        if (this.evaluate === null) {
            return;
        }

        // the plot beside the colorbar
        const plot = { ...rect, width: rect.width - (this.colorbar ? COLORBAR_MARGIN + COLORBAR_WIDTH : 0) };
        const resized = this.lastWidth !== plot.width || this.lastHeight !== plot.height;
        if (this.dirty || animated || resized) {
            this.build(plot, t);
            this.lastWidth = plot.width;
            this.lastHeight = plot.height;
        }

        // the box behind, the surface, the values around
        this.drawBox(g, font);
        g.color(1, 1, 1);
        g.triangles(this.positions.subarray(0, this.vertexCount * 2), this.colors.subarray(0, this.vertexCount * 4));
        this.drawLabels(g, font);
        if (this.colorbar) {
            this.drawColorbar(g, font, plot.x + plot.width + COLORBAR_MARGIN, rect.y + rect.height * 0.1, rect.height * 0.8);
        }
    }

    /**
     * Which of the walls are behind: { wallX (the X of the far wall across
     * x), wallY, frontX, frontY }.
     */
    farWalls() {
        const project = this.project;
        const wallX = project(1, 0, 0)[2] > project(-1, 0, 0)[2] ? 1 : -1;
        const wallY = project(0, 1, 0)[2] > project(0, -1, 0)[2] ? 1 : -1;
        return { wallX, wallY, frontX: -wallX, frontY: -wallY };
    }

    /**
     * The box of the axes behind the surface: the floor and the two far
     * walls, their edges, grid lines at the ticks.
     */
    drawBox(g, font) {
        const project = this.project;
        const { wallX, wallY } = this.farWalls();
        const low = -ZSCALE;
        const high = ZSCALE;

        // a line between two points of the box
        const line = (a, b) => {
            const p = project(a[0], a[1], a[2]);
            const q = project(b[0], b[1], b[2]);
            g.line(p[0], p[1], q[0], q[1], 1);
        };

        // the grid lines: x ticks across the floor and up the far y wall,
        // y ticks across the floor and up the far x wall, z ticks along the
        // two walls
        g.color(0.85, 0.85, 0.87);
        for (const tick of this.ticksXY()) {
            const at = tick / this.range;
            line([at, -1, low], [at, 1, low]);
            line([at, wallY, low], [at, wallY, high]);
            line([-1, at, low], [1, at, low]);
            line([wallX, at, low], [wallX, at, high]);
        }

        for (const tick of this.ticksZ()) {
            const at = this.levelOf(tick);
            line([-1, wallY, at], [1, wallY, at]);
            line([wallX, -1, at], [wallX, 1, at]);
        }

        // the edges of the floor and of the walls
        g.color(0.45, 0.45, 0.5);
        line([-1, -1, low], [1, -1, low]);
        line([1, -1, low], [1, 1, low]);
        line([1, 1, low], [-1, 1, low]);
        line([-1, 1, low], [-1, -1, low]);
        line([wallX, wallY, low], [wallX, wallY, high]);
        line([-wallX, wallY, low], [-wallX, wallY, high]);
        line([wallX, -wallY, low], [wallX, -wallY, high]);
        line([-1, wallY, high], [1, wallY, high]);
        line([wallX, -1, high], [wallX, 1, high]);
    }

    /**
     * The ticks of x and y (the same range).
     */
    ticksXY() {
        return niceTicks(-this.range, this.range, 6);
    }

    /**
     * The ticks of z.
     */
    ticksZ() {
        return niceTicks(this.zmin, this.zmax, 5);
    }

    /**
     * The Z in the box of a value of z.
     */
    levelOf(z) {
        return ((z - this.zmin) / (this.zmax - this.zmin) * 2 - 1) * ZSCALE;
    }

    /**
     * The values of the ticks along the near edges of the floor (x and y)
     * and along a far vertical edge (z), and the names of the axes.
     */
    drawLabels(g, font) {
        const project = this.project;
        const { wallX, frontX, frontY } = this.farWalls();
        const low = -ZSCALE;
        const ticks = this.ticksXY();
        const step = ticks.length > 1 ? ticks[1] - ticks[0] : 1;
        g.font(font);
        g.color(0.2, 0.2, 0.25);

        // a text centered on a point of the box, moved out by (dx, dy)
        const label = (text, point, dx, dy) => {
            const p = project(point[0], point[1], point[2]);
            g.print(text, p[0] - font.width(text) / 2 + dx, p[1] - font.lineHeight / 2 + dy);
        };

        // x along the near edge across y, y along the near edge across x
        for (const tick of ticks) {
            const at = tick / this.range;
            label(tickText(tick, step), [at, frontY * 1.12, low], 0, 6);
            label(tickText(tick, step), [frontX * 1.12, at, low], 0, 6);
        }

        label("x", [0, frontY * 1.3, low], 0, 18);
        label("y", [frontX * 1.3, 0, low], 0, 18);

        // z along the vertical edge on the near side of the far x wall
        const zTicks = this.ticksZ();
        const zStep = zTicks.length > 1 ? zTicks[1] - zTicks[0] : 1;
        for (const tick of zTicks) {
            label(tickText(tick, zStep), [wallX, frontY * 1.1, this.levelOf(tick)], -22, 0);
        }

        label("z", [wallX, frontY * 1.1, ZSCALE * 1.15], -22, 0);
    }

    /**
     * The colorbar at (x, y), 'height' high: the colormap from the lowest
     * value (at the bottom) to the highest, its ticks.
     */
    drawColorbar(g, font, x, y, height) {
        const colormap = COLORMAPS[this.colormap].colors;
        const positions = new Float32Array(COLORBAR_STEPS * 12);
        const colors = new Float32Array(COLORBAR_STEPS * 24);
        const rgb = [0, 0, 0];

        // a quad per step, its colors those of its bottom and top
        for (let i = 0; i < COLORBAR_STEPS; i++) {
            const top = y + height * (1 - (i + 1) / COLORBAR_STEPS);
            const bottom = y + height * (1 - i / COLORBAR_STEPS);
            const corners = [[x, bottom, i], [x + COLORBAR_WIDTH, bottom, i], [x + COLORBAR_WIDTH, top, i + 1],
                             [x, bottom, i], [x + COLORBAR_WIDTH, top, i + 1], [x, top, i + 1]];
            corners.forEach(([cornerX, cornerY, level], k) => {
                positions[i * 12 + k * 2] = cornerX;
                positions[i * 12 + k * 2 + 1] = cornerY;
                colorAt(colormap, level / COLORBAR_STEPS, rgb, 0);
                colors.set([rgb[0], rgb[1], rgb[2], 1], i * 24 + k * 4);
            });
        }

        g.color(1, 1, 1);
        g.triangles(positions, colors);

        // its frame and its values
        g.color(0.45, 0.45, 0.5);
        g.line(x, y, x + COLORBAR_WIDTH, y, 1);
        g.line(x, y + height, x + COLORBAR_WIDTH, y + height, 1);
        g.line(x, y, x, y + height, 1);
        g.line(x + COLORBAR_WIDTH, y, x + COLORBAR_WIDTH, y + height, 1);
        g.font(font);
        g.color(0.2, 0.2, 0.25);
        const ticks = this.ticksZ();
        const step = ticks.length > 1 ? ticks[1] - ticks[0] : 1;
        for (const tick of ticks) {
            const at = y + height * (1 - (tick - this.zmin) / (this.zmax - this.zmin));
            g.print(tickText(tick, step), x + COLORBAR_WIDTH + 6, at - font.lineHeight / 2);
        }
    }
}

// ### Writing the triangles ########################################################

/**
 * The two triangles of a square (its corners' numbers in order round it)
 * into the writer, each corner of its color.
 */
function putSquare(writer, corners, screenX, screenY, pointColors) {
    // corners 0 1 2, then 0 2 3
    putCorner(writer, corners[0], screenX, screenY, pointColors);
    putCorner(writer, corners[1], screenX, screenY, pointColors);
    putCorner(writer, corners[2], screenX, screenY, pointColors);
    putCorner(writer, corners[0], screenX, screenY, pointColors);
    putCorner(writer, corners[2], screenX, screenY, pointColors);
    putCorner(writer, corners[3], screenX, screenY, pointColors);
}

/**
 * The point 'corner' of the grid into the writer, of its color.
 */
function putCorner(writer, corner, screenX, screenY, pointColors) {
    const color = corner * 3;
    putVertex(writer, screenX[corner], screenY[corner], pointColors[color], pointColors[color + 1],
              pointColors[color + 2], 1);
}

/**
 * An edge between the points 'from' and 'to': a thin quad (two triangles)
 * along it, EDGE_WIDTH wide, black.
 */
function putEdge(writer, from, to, screenX, screenY) {
    // half the width across the edge
    const dx = screenX[to] - screenX[from];
    const dy = screenY[to] - screenY[from];
    const length = Math.hypot(dx, dy) || 1;
    const acrossX = -dy / length * EDGE_WIDTH / 2;
    const acrossY = dx / length * EDGE_WIDTH / 2;

    // its four corners: each end moved to either side
    const x1 = screenX[from];
    const y1 = screenY[from];
    const x2 = screenX[to];
    const y2 = screenY[to];
    const fromLeftX = x1 - acrossX;
    const fromLeftY = y1 - acrossY;
    const fromRightX = x1 + acrossX;
    const fromRightY = y1 + acrossY;
    const toLeftX = x2 - acrossX;
    const toLeftY = y2 - acrossY;
    const toRightX = x2 + acrossX;
    const toRightY = y2 + acrossY;

    // two triangles (no arrays made: this runs for every edge, each frame)
    putVertex(writer, fromLeftX, fromLeftY, 0, 0, 0, EDGE_ALPHA);
    putVertex(writer, fromRightX, fromRightY, 0, 0, 0, EDGE_ALPHA);
    putVertex(writer, toRightX, toRightY, 0, 0, 0, EDGE_ALPHA);
    putVertex(writer, fromLeftX, fromLeftY, 0, 0, 0, EDGE_ALPHA);
    putVertex(writer, toRightX, toRightY, 0, 0, 0, EDGE_ALPHA);
    putVertex(writer, toLeftX, toLeftY, 0, 0, 0, EDGE_ALPHA);
}

/**
 * One vertex into the writer's arrays.
 */
function putVertex(writer, x, y, red, green, blue, alpha) {
    const positions = writer.positions;
    const colors = writer.colors;
    const position = writer.at * 2;
    const color = writer.at * 4;
    positions[position] = x;
    positions[position + 1] = y;
    colors[color] = red;
    colors[color + 1] = green;
    colors[color + 2] = blue;
    colors[color + 3] = alpha;
    writer.at++;
}
