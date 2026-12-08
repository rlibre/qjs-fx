/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The well of Empilo, shared by the game and the demo's player: COLUMNS x
// TOTAL_ROWS cells, the first HIDDEN rows above what is shown (the pieces
// come in there). A cell is null (empty) or { color, flash } (flash: 1 just
// locked, down to 0). Rows are counted from the top.

export const COLUMNS = 12;
export const ROWS = 22;
export const HIDDEN = 3;
export const TOTAL_ROWS = HIDDEN + ROWS;

/**
 * A row of empty cells.
 */
export function emptyRow() {
    return new Array(COLUMNS).fill(null);
}

/**
 * An empty well.
 */
export function newWell() {
    return Array.from({ length: TOTAL_ROWS }, emptyRow);
}

/**
 * True if 'cells' (of a piece's box, [column, row]) with the box at column
 * 'x', row 'y' are all in the well and on empty cells.
 */
export function fits(well, cells, x, y) {
    for (const [cellX, cellY] of cells) {
        const column = x + cellX;
        const row = y + cellY;
        const inside = column >= 0 && column < COLUMNS && row >= 0 && row < TOTAL_ROWS;
        if (!inside) {
            return false;
        }

        if (well[row][column] !== null) {
            return false;
        }
    }

    return true;
}

/**
 * The lowest row the box of 'cells' falls to from row 'y', at column 'x'.
 */
export function landingRow(well, cells, x, y) {
    let row = y;
    while (fits(well, cells, x, row + 1)) {
        row++;
    }

    return row;
}

/**
 * The indexes of the full rows, from the top.
 */
export function fullRows(well) {
    const full = [];
    well.forEach((row, index) => {
        const isFull = row.every(cell => cell !== null);
        if (isFull) {
            full.push(index);
        }
    });

    return full;
}

/**
 * Where a piece comes in: its box centered, its top cell on the first row
 * shown.
 */
export function spawnPlace(piece) {
    const top = Math.min(...piece.rotations[0].map(([, y]) => y));
    const x = Math.floor((COLUMNS - piece.box) / 2);
    return { x, y: HIDDEN - top };
}
