/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The player of the demo (the menu's background): for a piece, every
// rotation at every column, dropped straight down, and the well that gives
// marked by a sum of weighted measures: the heights of the columns, the rows
// cleared, the holes (empty cells under a full one), the bumpiness (the
// steps between neighboring columns). The weights are the usual ones of
// such players, found by hand; they play well enough to look good.
import { COLUMNS, fits, landingRow } from "./well.js";

const HEIGHT_WEIGHT = -0.51;
const LINES_WEIGHT = 0.76;
const HOLES_WEIGHT = -0.36;
const BUMPINESS_WEIGHT = -0.18;

/**
 * The mark of 'well' once 'cells' are set with their box at ('x', 'y'):
 * higher is better.
 */
function markOf(well, cells, x, y) {
    // which cells are filled, the piece set
    const filled = well.map(row => row.map(cell => cell !== null));
    for (const [cellX, cellY] of cells) {
        filled[y + cellY][x + cellX] = true;
    }

    // the full rows go
    const kept = filled.filter(row => !row.every(Boolean));
    const lines = filled.length - kept.length;

    // each column: its height from the bottom, its holes under its top
    const heights = [];
    let holes = 0;
    for (let column = 0; column < COLUMNS; column++) {
        const top = kept.findIndex(row => row[column]);
        const height = top < 0 ? 0 : kept.length - top;
        heights.push(height);

        for (let row = top + 1; top >= 0 && row < kept.length; row++) {
            if (!kept[row][column]) {
                holes++;
            }
        }
    }

    // the steps between neighbors
    let bumpiness = 0;
    for (let column = 0; column + 1 < COLUMNS; column++) {
        bumpiness += Math.abs(heights[column] - heights[column + 1]);
    }

    const totalHeight = heights.reduce((sum, height) => sum + height, 0);
    return HEIGHT_WEIGHT * totalHeight + LINES_WEIGHT * lines + HOLES_WEIGHT * holes + BUMPINESS_WEIGHT * bumpiness;
}

/**
 * Where to put 'piece' coming in at row 'y': { rotation, x }, the best
 * mark; null when it fits nowhere.
 */
export function bestPlacement(well, piece, y) {
    let best = null;

    for (let rotation = 0; rotation < 4; rotation++) {
        const cells = piece.rotations[rotation];

        for (let x = 1 - piece.box; x < COLUMNS; x++) {
            if (!fits(well, cells, x, y)) {
                continue;
            }

            const landed = landingRow(well, cells, x, y);
            const mark = markOf(well, cells, x, landed);
            const isBetter = best === null || mark > best.mark;
            if (isBetter) {
                best = { rotation, x, mark };
            }
        }
    }

    return best;
}
