/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// The pieces of Empilo: shapes of 3 to 5 cells (user, 2026-12-08: not the
// seven pieces of the classic game), two of 3 cells, six of 4, eight of 5.
// Each is drawn in a square box ('#' a cell) and turns in that box, a
// quarter turn at a time: its four rotations are made once, here.

// The shapes, their color. 'size' is their number of cells.
const SHAPES = [
    { name: "I3", color: [0.3, 0.92, 0.8], rows: ["...", "###", "..."] },
    { name: "V3", color: [0.45, 0.9, 0.45], rows: ["#.", "##"] },
    { name: "O4", color: [0.98, 0.82, 0.3], rows: ["##", "##"] },
    { name: "T4", color: [0.7, 0.45, 0.98], rows: ["...", "###", ".#."] },
    { name: "S4", color: [0.3, 0.7, 1], rows: ["...", ".##", "##."] },
    { name: "Z4", color: [0.98, 0.4, 0.45], rows: ["...", "##.", ".##"] },
    { name: "L4", color: [0.98, 0.6, 0.25], rows: ["..#", "###", "..."] },
    { name: "J4", color: [0.35, 0.5, 0.98], rows: ["#..", "###", "..."] },
    { name: "I5", color: [0.4, 0.95, 1], rows: [".....", ".....", "#####", ".....", "....."] },
    { name: "P5", color: [0.95, 0.45, 0.85], rows: ["##.", "##.", "#.."] },
    { name: "Q5", color: [0.8, 0.35, 0.65], rows: [".##", ".##", "..#"] },
    { name: "U5", color: [0.65, 0.88, 0.3], rows: ["#.#", "###", "..."] },
    { name: "T5", color: [0.62, 0.62, 1], rows: ["###", ".#.", ".#."] },
    { name: "L5", color: [1, 0.72, 0.42], rows: ["#...", "####", "....", "...."] },
    { name: "J5", color: [0.45, 0.68, 0.92], rows: ["...#", "####", "....", "...."] },
    { name: "X5", color: [1, 0.94, 0.55], rows: [".#.", "###", ".#."] },
];

/**
 * The cells of 'rows' ('#'), each [column, row] in the box.
 */
function cellsOf(rows) {
    const cells = [];
    rows.forEach((line, row) => {
        for (let column = 0; column < line.length; column++) {
            if (line[column] === "#") {
                cells.push([column, row]);
            }
        }
    });

    return cells;
}

/**
 * 'cells' turned a quarter clockwise in a box of 'box' cells a side: the
 * cell (x, y) goes to (box - 1 - y, x).
 */
function turned(cells, box) {
    return cells.map(([x, y]) => [box - 1 - y, x]);
}

/**
 * A shape ready for the game: its box, its four rotations (0: as written,
 * then each a quarter clockwise), its size.
 */
function pieceOf(shape) {
    const box = shape.rows.length;
    const rotations = [cellsOf(shape.rows)];
    for (let i = 1; i < 4; i++) {
        rotations.push(turned(rotations[i - 1], box));
    }

    return { name: shape.name, color: shape.color, box, rotations, size: rotations[0].length };
}

// The pieces, by index; the indexes of those of 5 cells (the bag holds more
// of them as the levels go).
export const PIECES = SHAPES.map(pieceOf);
export const SMALL_PIECES = PIECES.map((piece, index) => index).filter(index => PIECES[index].size < 5);
export const LARGE_PIECES = PIECES.map((piece, index) => index).filter(index => PIECES[index].size === 5);
