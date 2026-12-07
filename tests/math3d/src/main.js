/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

// Test of qjsfx/math3d: each function against the same computed in JS (the
// definitions of the matrices written here as formulas), the aliasing of
// 'out', the projections at known points, and the errors.
import {
    identity, multiply, invert, translate, rotateX, rotateY, rotateZ, scale, perspective, ortho, lookAt,
    transformPoint,
} from "qjsfx/math3d";
import { Tests } from "test/assert";

const t = new Tests("math3d");

/**
 * a x b in JS, column-major.
 */
function product(a, b) {
    const out = new Array(16).fill(0);
    for (let column = 0; column < 4; column++) {
        for (let row = 0; row < 4; row++) {
            for (let k = 0; k < 4; k++) {
                out[column * 4 + row] += a[k * 4 + row] * b[column * 4 + k];
            }
        }
    }
    return out;
}

/**
 * A matrix from its rows (easier to read), column-major.
 */
function fromRows(rows) {
    const out = new Array(16);
    for (let row = 0; row < 4; row++) {
        for (let column = 0; column < 4; column++) {
            out[column * 4 + row] = rows[row][column];
        }
    }
    return out;
}

const matrix = () => new Float32Array(16);
const point = () => new Float32Array(3);

export function load() {
    // identity
    t.equal("identity", Array.from(identity(matrix())), [1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1]);

    // a product against JS's, and with 'out' one of the inputs
    const a = translate(matrix(), rotateY(matrix(), identity(matrix()), 0.7), 1, 2, 3);
    const b = scale(matrix(), rotateX(matrix(), identity(matrix()), -0.3), 2, 0.5, 1.5);
    t.near("multiply", multiply(matrix(), a, b), product(a, b), 1e-5);
    const aliased = Float32Array.from(a);
    t.near("multiply into an input", multiply(aliased, aliased, b), product(a, b), 1e-5);

    // the elementary matrices against their formulas
    const c = Math.cos(0.5);
    const s = Math.sin(0.5);
    const start = identity(matrix());
    t.near("translate", translate(matrix(), start, 4, 5, 6),
           fromRows([[1, 0, 0, 4], [0, 1, 0, 5], [0, 0, 1, 6], [0, 0, 0, 1]]));
    t.near("rotateX", rotateX(matrix(), start, 0.5), fromRows([[1, 0, 0, 0], [0, c, -s, 0], [0, s, c, 0], [0, 0, 0, 1]]));
    t.near("rotateY", rotateY(matrix(), start, 0.5), fromRows([[c, 0, s, 0], [0, 1, 0, 0], [-s, 0, c, 0], [0, 0, 0, 1]]));
    t.near("rotateZ", rotateZ(matrix(), start, 0.5), fromRows([[c, -s, 0, 0], [s, c, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]));
    t.near("scale", scale(matrix(), start, 2, 3, 4), fromRows([[2, 0, 0, 0], [0, 3, 0, 0], [0, 0, 4, 0], [0, 0, 0, 1]]));

    // the inverse: a x inverse = identity; none for a flat matrix
    const inverse = invert(matrix(), a);
    t.near("a x invert(a)", multiply(matrix(), a, inverse), identity(matrix()), 1e-5);
    const flat = matrix();
    t.equal("invert of a flat matrix", invert(flat, matrix()), null);

    // a point straight ahead of the camera: the center of the screen;
    // depth 0 at near, 1 at far
    const view = lookAt(matrix(), [0, 5, 10], [0, 0, 0], [0, 1, 0]);
    const projection = perspective(matrix(), Math.PI / 3, 16 / 9, 0.1, 100);
    const both = multiply(matrix(), projection, view);
    const at = transformPoint(point(), both, [0, 0, 0]);
    t.near("target at the center", [at[0], at[1]], [0, 0], 1e-5);
    const eyeDirection = [0, -5, -10].map(v => v / Math.hypot(5, 10));
    const near = [0, 5 + eyeDirection[1] * 0.1, 10 + eyeDirection[2] * 0.1];
    const far = [0, 5 + eyeDirection[1] * 100, 10 + eyeDirection[2] * 100];
    t.near("depth 0 at near", transformPoint(point(), both, near)[2], 0, 1e-4);
    t.near("depth 1 at far", transformPoint(point(), both, far)[2], 1, 1e-4);

    // an infinite far plane: depth tends to 1
    const infinite = perspective(matrix(), Math.PI / 3, 1, 0.1, Infinity);
    t.near("Infinity: depth far away", transformPoint(point(), infinite, [0, 0, -1e6])[2], 1, 1e-4);

    // ortho: the box's corners at the corners of clip space
    const box = ortho(matrix(), -10, 10, -5, 5, 0, 20);
    t.near("ortho corner", transformPoint(point(), box, [10, 5, -20]), [1, 1, 1], 1e-6);
    t.near("ortho other corner", transformPoint(point(), box, [-10, -5, 0]), [-1, -1, 0], 1e-6);

    // vectors: a Float32Array or an array of numbers, the same result
    const fromArray = lookAt(matrix(), [1, 2, 3], [0, 0, 0], [0, 1, 0]);
    const fromTyped = lookAt(matrix(), new Float32Array([1, 2, 3]), new Float32Array(3), new Float32Array([0, 1, 0]));
    t.near("lookAt: arrays and Float32Arrays", fromArray, fromTyped, 0);

    // the errors
    t.throws("a matrix that is an array", () => multiply(matrix(), a, [1, 2, 3]), "TypeError", "Float32Array of 16");
    t.throws("a matrix too short", () => identity(new Float32Array(15)), "TypeError");
    t.throws("a Float64Array", () => identity(new Float64Array(16)), "TypeError");
    t.throws("a vector of 2", () => lookAt(matrix(), [0, 0], [0, 0, 0], [0, 1, 0]), "TypeError", "3 numbers");
    t.throws("transformPoint into 2 floats", () => transformPoint(new Float32Array(2), a, [0, 0, 0]), "TypeError");

    t.done();
}
