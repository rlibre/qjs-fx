/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of g.triangles(positions, colors?, indices?) (app/graphics_module.cpp,
// 2026-12-08): what it takes (with and without colors, with 16 and 32-bit
// indices, without indices, a large mesh) and what it refuses, over several
// frames. What the frames show is checked apart, by a capture.
import { Tests } from "test/assert";

const t = new Tests("triangles");

const FRAMES = 10;

let frames = 0;

// a square of two triangles, by four vertices and six indices
const square = new Float32Array([10, 10, 70, 10, 70, 70, 10, 70]);
const squareColors = new Float32Array([1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 0.5]);
const shortIndices = new Uint16Array([0, 1, 2, 0, 2, 3]);
const longIndices = new Uint32Array([0, 1, 2, 0, 2, 3]);

// the same two triangles, three vertices each
const loose = new Float32Array([80, 10, 140, 10, 140, 70, 80, 10, 140, 70, 80, 70]);

/**
 * A grid of 'columns' x 'rows' vertices over (x, y, size), its indices
 * (two triangles a square).
 */
function grid(columns, rows, size) {
    const positions = new Float32Array(columns * rows * 2);
    for (let row = 0; row < rows; row++) {
        for (let column = 0; column < columns; column++) {
            const at = (row * columns + column) * 2;
            positions[at] = column * size / (columns - 1);
            positions[at + 1] = row * size / (rows - 1);
        }
    }

    const indices = new Uint32Array((columns - 1) * (rows - 1) * 6);
    let at = 0;
    for (let row = 0; row < rows - 1; row++) {
        for (let column = 0; column < columns - 1; column++) {
            const corner = row * columns + column;
            indices.set([corner, corner + 1, corner + columns + 1, corner, corner + columns + 1, corner + columns], at);
            at += 6;
        }
    }

    return { positions, indices };
}

const big = grid(200, 120, 100);

export function draw(g) {
    // each form taken
    g.triangles(square, squareColors, shortIndices);
    g.triangles(square, null, longIndices);
    g.triangles(square, squareColors, longIndices);
    g.triangles(loose);
    g.color(0.2, 0.6, 1, 0.5);
    g.blend("add");
    g.triangles(loose, null, null);
    g.triangles(big.positions, null, big.indices);
    g.blend("alpha");

    frames++;
    if (frames < FRAMES) {
        return;
    }

    // what is refused, once
    t.throws("positions not a Float32Array", () => g.triangles(/** @type {any} */ ([0, 0, 1, 1])), "TypeError");
    t.throws("an odd count of numbers", () => g.triangles(new Float32Array(5)), "RangeError");
    t.throws("vertices not by three, no indices", () => g.triangles(new Float32Array(8)), "RangeError");
    t.throws("too few colors", () => g.triangles(square, new Float32Array(12), shortIndices), "RangeError");
    t.throws("colors not a Float32Array", () => g.triangles(square, /** @type {any} */ (new Uint8Array(16)), shortIndices), "TypeError");
    t.throws("indices of another kind", () => g.triangles(square, null, /** @type {any} */ (new Int32Array(6))), "TypeError");
    t.throws("indices not by three", () => g.triangles(square, null, new Uint16Array(4)), "RangeError");
    t.throws("an index past the vertices", () => g.triangles(square, null, new Uint16Array([0, 1, 4])), "RangeError");
    t.check("frames drawn with triangles", true, `${frames}`);
    t.done();
}
