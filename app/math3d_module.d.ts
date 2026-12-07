/*          _          __
 *  __ _   (_)   ___  / _| __ __  qjsfx - 2D games and graphics in JavaScript
 * / _` |  | |  (_-< |  _| \ \ /  Author: Etienne Cochard + Opus 5.5
 * \__, | _/ |  /__/ |_|   /_\_\  Copyright (c) 2026 R-LIBRE INGENIERIE
 *    |_| |__/                    SPDX-License-Identifier: MIT (see LICENSE)
 */

/**
 * 4 x 4 matrices for the 3D (`g.camera()`, `g.model()` of `qjsfx/graphics`),
 * computed natively (about 10 times faster than in JS).
 *
 * A matrix is a Float32Array of 16, column-major (as WebGPU and glTF: the
 * element of row r and column c at index c * 4 + r). The world is
 * right-handed, y up.
 *
 * No function makes an array (making one costs more than the computation):
 * each writes into `out`, an array the program makes once and keeps, and
 * returns it. `out` may be one of the inputs.
 *
 * @example
 * import { identity, translate, rotateY, lookAt, perspective } from "qjsfx/math3d";
 *
 * const view = new Float32Array(16);
 * const projection = new Float32Array(16);
 * const placed = new Float32Array(16);
 *
 * export function draw(g) {
 *     lookAt(view, [0, 5, 10], [0, 0, 0], [0, 1, 0]);
 *     perspective(projection, Math.PI / 3, g.width / g.height, 0.1, 100);
 *     g.camera(view, projection);
 *
 *     identity(placed);
 *     translate(placed, placed, 2, 0, 0);
 *     rotateY(placed, placed, time);
 *     g.model(car, placed);
 * }
 *
 * @module qjsfx/math3d
 */
declare module "qjsfx/math3d" {
    /**
     * Three numbers: a point or a direction. A Float32Array of 3 or more (its
     * first three), or an array of 3 numbers.
     */
    type Vector = Float32Array | [number, number, number];

    /**
     * The identity into `out`.
     *
     * @throws TypeError if `out` is not a Float32Array of 16 (the same for
     *   every matrix of this module).
     */
    function identity(out: Float32Array): Float32Array;

    /**
     * `a` x `b` into `out`: `b` is applied first, then `a`.
     */
    function multiply(out: Float32Array, a: Float32Array, b: Float32Array): Float32Array;

    /**
     * The inverse of `a` into `out`; null (and `out` unchanged) when it has
     * none.
     */
    function invert(out: Float32Array, a: Float32Array): Float32Array | null;

    /**
     * `a` x a translation by (x, y, z) into `out`: what `a` places is moved
     * first.
     */
    function translate(out: Float32Array, a: Float32Array, x: number, y: number, z: number): Float32Array;

    /**
     * `a` x a rotation of `angle` radians about the x axis, into `out`.
     */
    function rotateX(out: Float32Array, a: Float32Array, angle: number): Float32Array;

    /**
     * `a` x a rotation of `angle` radians about the y axis (counter-clockwise
     * seen from above), into `out`.
     */
    function rotateY(out: Float32Array, a: Float32Array, angle: number): Float32Array;

    /**
     * `a` x a rotation of `angle` radians about the z axis, into `out`.
     */
    function rotateZ(out: Float32Array, a: Float32Array, angle: number): Float32Array;

    /**
     * `a` x a scaling by (x, y, z), into `out`. A negative factor mirrors:
     * `g.model()` then shows the back of the faces, which it does not draw.
     */
    function scale(out: Float32Array, a: Float32Array, x: number, y: number, z: number): Float32Array;

    /**
     * A perspective projection into `out`: `fovy` the vertical field of view
     * in radians, `aspect` width / height, `near` and `far` the distances of
     * what is shown (depth 0 at `near`, 1 at `far`, as WebGPU; `far` may be
     * Infinity).
     */
    function perspective(out: Float32Array, fovy: number, aspect: number, near: number, far: number): Float32Array;

    /**
     * A parallel projection into `out`: the box from (left, bottom, -near)
     * to (right, top, -far) of the camera's space fills the window (depth 0
     * to 1).
     */
    function ortho(out: Float32Array, left: number, right: number, bottom: number, top: number, near: number,
                   far: number): Float32Array;

    /**
     * A view into `out`: the camera at `eye`, looking at `target`, `up`
     * upwards (usually [0, 1, 0]).
     *
     * @throws TypeError if a vector is not 3 numbers.
     */
    function lookAt(out: Float32Array, eye: Vector, target: Vector, up: Vector): Float32Array;

    /**
     * `m` x `point` into `out` (a Float32Array of 3 or more), divided by the
     * resulting w: with a camera's projection x view, where a point of the
     * world lands on the screen (x and y -1..1, y up; depth 0..1).
     *
     * @throws TypeError if `out` is not a Float32Array of 3 or more.
     */
    function transformPoint(out: Float32Array, m: Float32Array, point: Vector): Float32Array;
}
